#pragma once
#include "../../pch.h"
#include <vector>

class AFortGameMode;
class AFortPlayerControllerAthena;
class UFortPlaylistAthena;
struct FFortSafeZonePhaseInfo;

enum class ERonTournamentState : uint8_t
{
    Closed,
    QueueOpen,
    Starting,
    InMatch,
};

struct FRonTournamentScore
{
    int16_t PlayerId = -1;
    int Points = 0;
    int Kills = 0;
    int Wins = 0;
    int BestPlacement = 0;
    int LastPlacementRound = 0;
    int LastWinRound = 0;
};

class TournamentManager
{
public:
    static inline ERonTournamentState State = ERonTournamentState::QueueOpen;
    static inline bool bManualStartRequested = false;
    static inline bool bAutoStartTriggered = false;
    static inline int CurrentRound = 1;
    static inline std::vector<FRonTournamentScore> Scores;

    static void OpenQueue();
    static void CloseQueue();
    static void ResetTournament();
    static void NextRound();
    static void RequestStart();
    static void Tick(AFortGameMode* GameMode);
    static void OnMatchStarted();

    static int GetQueuedPlayerCount();
    static int GetRequiredPlayerCount();
    static const char* GetStateName();

    static void ApplyPlaylistRules(const UFortPlaylistAthena* Playlist);
    static bool TryApplyCustomZone(int PhaseIndex, FFortSafeZonePhaseInfo& PhaseInfo);
    static bool GetCustomZoneCenter(int PhaseIndex, FVector& OutCenter);

    static void RecordElimination(AFortPlayerControllerAthena* Victim, AFortPlayerControllerAthena* Killer, int Placement);
    static void RecordWin(AFortPlayerControllerAthena* Winner);
    static void ExportScores();
    static void SendStatus(AFortPlayerControllerAthena* PlayerController);
};
