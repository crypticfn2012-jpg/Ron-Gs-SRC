#pragma once

struct FConfiguration
{
    enum class ESeasonPreset : int
    {
        Auto = 0,
        Season1 = 1,
        Season2,
        Season3,
        Season4,
        Season5,
        Season6,
        Season7,
        Season8,
        Season9,
        Season10,
        Season11,
        Season12,
        Season13,
        Season14,
    };

    struct FLootPoolEntry
    {
        const wchar_t* Path;
        uint32 Count;
        int Weight;
    };

    struct FSeasonLevelEntry
    {
        const wchar_t* Path;
        bool bServerOnly;
    };

    struct FBossSpawnEntry
    {
        const wchar_t* BossClassPath;
        float X;
        float Y;
        float Z;
        float Pitch;
        float Yaw;
        float Roll;
        bool bEnabled;
    };

    struct FCustomZone
    {
        float X;
        float Y;
        float Z;
        float Radius;
        float WaitTime;
        float ShrinkTime;
    };

    static constexpr const char* BrandName = "Ron";
    static constexpr const wchar_t* BrandNameW = L"Ron";


    static constexpr const wchar_t* TournamentPlaylist = L"/Game/Athena/Playlists/Playlist_TournamentSolo.Playlist_Tournament_Solo";
    static constexpr const wchar_t* DefaultSoloPlaylist = L"/Game/Athena/Playlists/Playlist_DefaultSolo.Playlist_DefaultSolo";
    static constexpr const wchar_t* ArenaSoloLateGamePlaylist = DefaultSoloPlaylist;
    static constexpr const wchar_t* Retrac1v1Playlist = L"/Buddy/Playlist/Playlist_Retrac_1v1.Playlist_Retrac_1v1";
    static constexpr const wchar_t* RetracTurtlePlaylist = L"/Buddy/Playlist/Playlist_Retrac_Turtle.Playlist_Retrac_Turtle";

    static inline const wchar_t* Playlist = ArenaSoloLateGamePlaylist;
    static inline auto SeasonPreset = ESeasonPreset::Auto;
    static inline auto bUseSeasonPreset = true;
    static inline auto MaxTickRate = 90;
    static inline auto bLateGame = true;
    static inline auto LateGameZone = 4; // starting zone
    static inline auto bLateGameLongZone = false; // zone doesnt close for a long time
    static inline auto bEnableCheats = true;
    static inline auto SiphonAmount = 200; // set to 0 to disable
    static inline auto bInfiniteMats = true;
    static inline auto bInfiniteAmmo = true;
    static inline auto bForceRespawns = false; // build your client with this too!
    static inline auto bJoinInProgress = false;
    static inline auto bAutoRestart = false;
    static inline auto bKeepInventory = true;
    static inline auto Port = 7777;
    static inline auto bEnableIris = true;
    static inline constexpr auto bGUI = true;
    static inline constexpr auto bCustomCrashReporter = true;
    static inline constexpr auto bUseStdoutLog = false;
    static inline constexpr auto WebhookURL = ""; // fill in if you want status to send to a webhook

    // Ron tournament host controls. These can be edited here or live in the Ron Host GUI tab.
    static inline auto bTournamentMode = true;
    static inline auto bTournamentAutoHost = true;
    static inline auto bTournamentQueueOpen = true;
    static inline auto bTournamentManualStartOnly = false;
    static inline auto TournamentMinPlayers = 1;
    static inline auto TournamentAutoStartPlayers = 16;
    static inline auto TournamentMaxPlayers = 100;
    static inline auto TournamentRound = 1;
    static inline auto TournamentElimPoints = 2;
    static inline auto TournamentWinPoints = 10;
    static inline auto TournamentTop5Points = 5;
    static inline auto TournamentTop15Points = 3;
    static inline auto TournamentTop25Points = 1;

    static inline auto bTournamentUseCustomLootPool = true;
    static inline auto bTournamentUseCustomZones = false;
    static inline auto bTournamentUseBosses = false;
    static inline auto TournamentZoneEditorIndex = 4;

    static inline auto LateGameWoodAmount = 500;
    static inline auto LateGameStoneAmount = 500;
    static inline auto LateGameMetalAmount = 500;
    static inline auto LateGameAssaultAmmoAmount = 250;
    static inline auto LateGameShotgunAmmoAmount = 50;
    static inline auto LateGameSubmachineAmmoAmount = 400;
    static inline auto LateGameRocketAmmoAmount = 6;
    static inline auto LateGameSniperAmmoAmount = 20;

    // 14.40-friendly solo late-game pool. Add/remove paths here for custom cups.
    static inline FLootPoolEntry TournamentShotguns[] = {
        { L"/Game/Athena/Items/Weapons/WID_Shotgun_Standard_Athena_SR_Ore_T03.WID_Shotgun_Standard_Athena_SR_Ore_T03", 1, 60 },
        { L"/Game/Athena/Items/Weapons/WID_Shotgun_Standard_Athena_VR_Ore_T03.WID_Shotgun_Standard_Athena_VR_Ore_T03", 1, 40 },
    };

    static inline FLootPoolEntry TournamentAssaultRifles[] = {
        { L"/Game/Athena/Items/Weapons/WID_Assault_AutoHigh_Athena_SR_Ore_T03.WID_Assault_AutoHigh_Athena_SR_Ore_T03", 1, 50 },
        { L"/Game/Athena/Items/Weapons/WID_Assault_AutoHigh_Athena_VR_Ore_T03.WID_Assault_AutoHigh_Athena_VR_Ore_T03", 1, 50 },
    };

    static inline FLootPoolEntry TournamentUtilities[] = {
        { L"/Game/Athena/Items/Weapons/WID_Sniper_BoltAction_Scope_Athena_SR_Ore_T03.WID_Sniper_BoltAction_Scope_Athena_SR_Ore_T03", 1, 35 },
        { L"/Game/Athena/Items/Weapons/WID_Pistol_Scavenger_Athena_VR_Ore_T03.WID_Pistol_Scavenger_Athena_VR_Ore_T03", 1, 45 },
        { L"/Game/Athena/Items/Consumables/ShockwaveGrenade/Athena_ShockGrenade.Athena_ShockGrenade", 3, 20 },
    };

    static inline FLootPoolEntry TournamentHeals[] = {
        { L"/Game/Athena/Items/Consumables/Shields/Athena_Shields.Athena_Shields", 3, 35 },
        { L"/Game/Athena/Items/Consumables/ShieldSmall/Athena_ShieldSmall.Athena_ShieldSmall", 6, 35 },
        { L"/Game/Athena/Items/Consumables/ChillBronco/Athena_ChillBronco.Athena_ChillBronco", 6, 20 },
        { L"/Game/Athena/Items/Consumables/PurpleStuff/Athena_PurpleStuff.Athena_PurpleStuff", 2, 10 },
    };

    static inline FCustomZone TournamentZones[] = {
        { 0.f, 0.f, 0.f, 20000.f, 0.f, 0.f },
        { 0.f, 0.f, 0.f, 12500.f, 0.f, 0.f },
        { 0.f, 0.f, 0.f, 8500.f, 0.f, 0.f },
        { 0.f, 0.f, 0.f, 5500.f, 0.f, 0.f },
        { 0.f, 0.f, 0.f, 3500.f, 45.f, 50.f },
        { 0.f, 0.f, 0.f, 2200.f, 30.f, 35.f },
        { 0.f, 0.f, 0.f, 1200.f, 0.f, 30.f },
        { 0.f, 0.f, 0.f, 650.f, 0.f, 40.f },
        { 0.f, 0.f, 0.f, 250.f, 0.f, 30.f },
    };

    static inline FSeasonLevelEntry SeasonLevelsSeason14[] = {
        { L"/Game/Athena/Maps/Athena_Streaming/Athena_Streaming", false },
    };

    static inline FBossSpawnEntry BossSpawnsSeason14[] = {
        { L"/Game/Athena/AI/Bosses/Meowscles/BP_Boss_Meowscles.BP_Boss_Meowscles_C", 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, false },
        { L"/Game/Athena/AI/Bosses/TheFoundation/BP_Boss_Foundation.BP_Boss_Foundation_C", 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, false },
        { L"/Game/Athena/AI/Bosses/DoctorSlone/BP_Boss_Slone.BP_Boss_Slone_C", 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, false },
    };

    static constexpr int GetTournamentShotgunCount()
    {
        return sizeof(TournamentShotguns) / sizeof(TournamentShotguns[0]);
    }

    static constexpr int GetTournamentAssaultRifleCount()
    {
        return sizeof(TournamentAssaultRifles) / sizeof(TournamentAssaultRifles[0]);
    }

    static constexpr int GetTournamentUtilityCount()
    {
        return sizeof(TournamentUtilities) / sizeof(TournamentUtilities[0]);
    }

    static constexpr int GetTournamentHealCount()
    {
        return sizeof(TournamentHeals) / sizeof(TournamentHeals[0]);
    }

    static constexpr int GetTournamentZoneCount()
    {
        return sizeof(TournamentZones) / sizeof(TournamentZones[0]);
    }

    static constexpr int GetSeason14LevelCount()
    {
        return sizeof(SeasonLevelsSeason14) / sizeof(SeasonLevelsSeason14[0]);
    }

    static constexpr int GetSeason14BossCount()
    {
        return sizeof(BossSpawnsSeason14) / sizeof(BossSpawnsSeason14[0]);
    }

    static const wchar_t* GetSeasonPlaylist()
    {
        switch (SeasonPreset)
        {
        case ESeasonPreset::Season1:
        case ESeasonPreset::Season2:
        case ESeasonPreset::Season3:
        case ESeasonPreset::Season4:
        case ESeasonPreset::Season5:
        case ESeasonPreset::Season6:
        case ESeasonPreset::Season7:
        case ESeasonPreset::Season8:
        case ESeasonPreset::Season9:
        case ESeasonPreset::Season10:
        case ESeasonPreset::Season11:
        case ESeasonPreset::Season12:
        case ESeasonPreset::Season13:
        case ESeasonPreset::Season14:
            return DefaultSoloPlaylist;
        default:
            return Playlist;
        }
    }

    static const wchar_t* GetEffectivePlaylist()
    {
        return bUseSeasonPreset ? GetSeasonPlaylist() : Playlist;
    }

    static const FSeasonLevelEntry* GetSeasonLevels(int& OutCount)
    {
        OutCount = 0;
        switch (SeasonPreset)
        {
        case ESeasonPreset::Season14:
            OutCount = GetSeason14LevelCount();
            return SeasonLevelsSeason14;
        default:
            return nullptr;
        }
    }

    static const FBossSpawnEntry* GetBosses(int& OutCount)
    {
        OutCount = 0;
        switch (SeasonPreset)
        {
        case ESeasonPreset::Season14:
            OutCount = GetSeason14BossCount();
            return BossSpawnsSeason14;
        default:
            return nullptr;
        }
    }

    static bool IsRetrac1v1()
    {
        return wcsstr(Playlist, L"/Buddy/Playlist/Playlist_Retrac_1v1") != nullptr;
    }

    static bool IsRetracTurtle()
    {
        return wcsstr(Playlist, L"/Buddy/Playlist/Playlist_Retrac_Turtle") != nullptr;
    }

    static bool IsRetracCustomMap()
    {
        return IsRetrac1v1() || IsRetracTurtle();
    }
};
