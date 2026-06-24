#include "pch.h"
#include "../Public/TournamentManager.h"
#include "../Public/Configuration.h"
#include "../Public/GUI.h"
#include "../../FortniteGame/Public/BattleRoyaleGamePhaseLogic.h"
#include "../../FortniteGame/Public/FortGameMode.h"
#include "../../FortniteGame/Public/FortKismetLibrary.h"
#include "../../FortniteGame/Public/FortPlayerControllerAthena.h"
#include "../../FortniteGame/Public/FortPlaylistAthena.h"
#include "../../FortniteGame/Public/FortSafeZoneIndicator.h"
#include <fstream>

static int ClampPlayerCount(int Value)
{
    return std::clamp(Value, 1, FConfiguration::TournamentMaxPlayers);
}

static int GetPlacementPoints(int Placement)
{
    if (Placement <= 0)
        return 0;
    if (Placement <= 5)
        return FConfiguration::TournamentTop5Points;
    if (Placement <= 15)
        return FConfiguration::TournamentTop15Points;
    if (Placement <= 25)
        return FConfiguration::TournamentTop25Points;

    return 0;
}

static FRonTournamentScore* FindOrCreateScore(AFortPlayerControllerAthena* PlayerController)
{
    if (!PlayerController || !PlayerController->PlayerState)
        return nullptr;

    auto PlayerId = PlayerController->PlayerState->WorldPlayerId;

    for (auto& Score : TournamentManager::Scores)
        if (Score.PlayerId == PlayerId)
            return &Score;

    auto& NewScore = TournamentManager::Scores.emplace_back();
    NewScore.PlayerId = PlayerId;
    return &NewScore;
}

void TournamentManager::OpenQueue()
{
    FConfiguration::bTournamentQueueOpen = true;
    FConfiguration::bLateGame = true;
    bManualStartRequested = false;
    bAutoStartTriggered = false;
    State = ERonTournamentState::QueueOpen;
}

void TournamentManager::CloseQueue()
{
    FConfiguration::bTournamentQueueOpen = false;
    if (State != ERonTournamentState::InMatch)
        State = ERonTournamentState::Closed;
}

void TournamentManager::ResetTournament()
{
    Scores.clear();
    CurrentRound = 1;
    FConfiguration::TournamentRound = CurrentRound;
    OpenQueue();
}

void TournamentManager::NextRound()
{
    CurrentRound++;
    FConfiguration::TournamentRound = CurrentRound;
    OpenQueue();
}

void TournamentManager::RequestStart()
{
    bManualStartRequested = true;
    FConfiguration::bTournamentQueueOpen = false;
    State = ERonTournamentState::Starting;
}

int TournamentManager::GetQueuedPlayerCount()
{
    int Count = 0;
    TArray<AFortPlayerControllerAthena*> PlayerList;
    Utils::GetAll<AFortPlayerControllerAthena>(PlayerList);

    for (auto& PlayerController : PlayerList)
    {
        if (!PlayerController || !PlayerController->PlayerState)
            continue;

        auto PlayerState = PlayerController->PlayerState;
        if (!PlayerState->bIsSpectator && !PlayerState->bIsABot)
            Count++;
    }

        PlayerList.Free();
    return Count;
}

int TournamentManager::GetRequiredPlayerCount()
{
    if (!FConfiguration::bTournamentMode)
        return 1;

    if (bManualStartRequested || bAutoStartTriggered)
        return ClampPlayerCount(FConfiguration::TournamentMinPlayers);

    if (!FConfiguration::bTournamentQueueOpen || FConfiguration::bTournamentManualStartOnly || !FConfiguration::bTournamentAutoHost)
        return FConfiguration::TournamentMaxPlayers + 1;

    return ClampPlayerCount(FConfiguration::TournamentAutoStartPlayers);
}

const char* TournamentManager::GetStateName()
{
    switch (State)
    {
    case ERonTournamentState::Closed:
        return "Closed";
    case ERonTournamentState::QueueOpen:
        return "Queue Open";
    case ERonTournamentState::Starting:
        return "Starting";
    case ERonTournamentState::InMatch:
        return "In Match";
    default:
        return "Unknown";
    }
}

void TournamentManager::Tick(AFortGameMode* GameMode)
{
    if (!FConfiguration::bTournamentMode || !GameMode)
        return;

    if (!GameMode->GameState)
        return;

    if (GUI::gsStatus == StartedMatch)
    {
        State = ERonTournamentState::InMatch;
        return;
    }

    if (FConfiguration::bTournamentQueueOpen && State == ERonTournamentState::Closed)
        State = ERonTournamentState::QueueOpen;

    if (GUI::gsStatus != Joinable)
        return;

    const int QueuedPlayers = GetQueuedPlayerCount();
    const int AutoStartPlayers = ClampPlayerCount(FConfiguration::TournamentAutoStartPlayers);

    if (!bManualStartRequested && !FConfiguration::bTournamentManualStartOnly && FConfiguration::bTournamentAutoHost && FConfiguration::bTournamentQueueOpen
        && QueuedPlayers >= AutoStartPlayers)
    {
        bAutoStartTriggered = true;
        FConfiguration::bTournamentQueueOpen = false;
        State = ERonTournamentState::Starting;
    }

    if (!bManualStartRequested && !bAutoStartTriggered)
        return;

    static auto InProgress = FName(L"InProgress");
    if (GameMode->MatchState != InProgress)
        return;

    if (UFortGameStateComponent_BattleRoyaleGamePhaseLogic::GetDefaultObj())
    {
        UFortGameStateComponent_BattleRoyaleGamePhaseLogic::bStartAircraft = true;
        return;
    }

    UKismetSystemLibrary::ExecuteConsoleCommand(UWorld::GetWorld(), FString(L"startaircraft"), nullptr);
}

void TournamentManager::OnMatchStarted()
{
    if (!FConfiguration::bTournamentMode)
        return;

    FConfiguration::bTournamentQueueOpen = false;
    State = ERonTournamentState::InMatch;
}

void TournamentManager::ApplyPlaylistRules(const UFortPlaylistAthena* Playlist)
{
    if (!FConfiguration::bTournamentMode || !Playlist)
        return;

    if (Playlist->HasMaxPlayers())
        Playlist->MaxPlayers = FConfiguration::TournamentMaxPlayers;
    if (Playlist->HasMaxSquadSize())
        Playlist->MaxSquadSize = 1;
    if (Playlist->HasbIsLargeTeamGame())
        Playlist->bIsLargeTeamGame = false;
    if (Playlist->HasbAllowJoinInProgress())
        Playlist->bAllowJoinInProgress = FConfiguration::bJoinInProgress;
    if (Playlist->HasbSkipAircraft())
        Playlist->bSkipAircraft = false;
    if (Playlist->HasbSkipWarmup())
        Playlist->bSkipWarmup = false;
}

bool TournamentManager::TryApplyCustomZone(int PhaseIndex, FFortSafeZonePhaseInfo& PhaseInfo)
{
    if (!FConfiguration::bTournamentMode || !FConfiguration::bTournamentUseCustomZones)
        return false;

    if (PhaseIndex < 0 || PhaseIndex >= FConfiguration::GetTournamentZoneCount())
        return false;

    auto& Zone = FConfiguration::TournamentZones[PhaseIndex];
    PhaseInfo.Center.X = Zone.X;
    PhaseInfo.Center.Y = Zone.Y;
    PhaseInfo.Center.Z = Zone.Z;

    if (Zone.Radius > 0.f)
        PhaseInfo.Radius = Zone.Radius;
    if (Zone.WaitTime >= 0.f)
        PhaseInfo.WaitTime = Zone.WaitTime;
    if (Zone.ShrinkTime >= 0.f)
        PhaseInfo.ShrinkTime = Zone.ShrinkTime;

    return true;
}

bool TournamentManager::GetCustomZoneCenter(int PhaseIndex, FVector& OutCenter)
{
    if (!FConfiguration::bTournamentMode || !FConfiguration::bTournamentUseCustomZones)
        return false;

    if (PhaseIndex < 0 || PhaseIndex >= FConfiguration::GetTournamentZoneCount())
        return false;

    auto& Zone = FConfiguration::TournamentZones[PhaseIndex];
    OutCenter.X = Zone.X;
    OutCenter.Y = Zone.Y;
    OutCenter.Z = Zone.Z;
    return true;
}

void TournamentManager::RecordElimination(AFortPlayerControllerAthena* Victim, AFortPlayerControllerAthena* Killer, int Placement)
{
    if (!FConfiguration::bTournamentMode)
        return;

    if (auto VictimScore = FindOrCreateScore(Victim))
    {
        if (VictimScore->LastPlacementRound != CurrentRound)
        {
            VictimScore->LastPlacementRound = CurrentRound;
            VictimScore->BestPlacement = VictimScore->BestPlacement == 0 || Placement < VictimScore->BestPlacement ? Placement : VictimScore->BestPlacement;
            VictimScore->Points += GetPlacementPoints(Placement);
        }
    }

    if (!Killer || Killer == Victim)
        return;

    if (auto KillerScore = FindOrCreateScore(Killer))
    {
        KillerScore->Kills++;
        KillerScore->Points += FConfiguration::TournamentElimPoints;
    }
}

void TournamentManager::RecordWin(AFortPlayerControllerAthena* Winner)
{
    if (!FConfiguration::bTournamentMode)
        return;

    auto WinnerScore = FindOrCreateScore(Winner);
    if (!WinnerScore || WinnerScore->LastWinRound == CurrentRound)
        return;

    WinnerScore->Wins++;
    WinnerScore->Points += FConfiguration::TournamentWinPoints;
    WinnerScore->BestPlacement = 1;
    WinnerScore->LastWinRound = CurrentRound;
    WinnerScore->LastPlacementRound = CurrentRound;
}

void TournamentManager::ExportScores()
{
    std::ofstream Output("RonTournamentScores.txt", std::ios::trunc);
    Output << "Ron tournament scores\n";
    Output << "Round: " << CurrentRound << "\n\n";
    Output << "PlayerId,Points,Kills,Wins,BestPlacement\n";

    for (auto& Score : Scores)
        Output << Score.PlayerId << "," << Score.Points << "," << Score.Kills << "," << Score.Wins << "," << Score.BestPlacement << "\n";
}

void TournamentManager::SendStatus(AFortPlayerControllerAthena* PlayerController)
{
    if (!PlayerController)
        return;

    std::wstring StateName;
    for (auto Char = GetStateName(); *Char; Char++)
        StateName.push_back((wchar_t)*Char);

    auto Message = std::wstring(L"Ron Tournament - Round ") + std::to_wstring(CurrentRound) + L", " + StateName + L", queued "
        + std::to_wstring(GetQueuedPlayerCount()) + L"/" + std::to_wstring(FConfiguration::TournamentAutoStartPlayers);

    PlayerController->ClientMessage(FString(Message.c_str()), FName(), 1.f);
}
