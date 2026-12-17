#ifndef GLOBALS_VSMODEDATA_H
#define GLOBALS_VSMODEDATA_H

#include <dolphin/types.h>

typedef enum VsGameMode {
    VS_MODE_DEFAULT = 0,
    VS_MODE_SNIPER_ONLY = 1,
    VS_MODE_HOMING_LAUNCHER = 2,
    VS_MODE_MISSILE_LAUNCHER = 3,
    VS_MODE_BOOSTER_PACK = 4,
    VS_MODE_BOOSTER_PACK_HOMING_LAUNCHER = 5,
    VS_MODE_SURE_SHOT = 6,
    VS_MODE_CROWN = 7
} VsGameMode;

typedef enum VsBattleType {
    VS_BATTLE_POINT = 0,
    VS_BATTLE_SURVIVAL = 1,
    VS_BATTLE_TIME = 2
} VsBattleType;

typedef enum VsPointLimit {
    VS_POINT_LIMIT_3 = 0,
    VS_POINT_LIMIT_5 = 1,
    VS_POINT_LIMIT_10 = 2,
    VS_POINT_LIMIT_20 = 3,
    VS_POINT_LIMIT_30 = 4
} VsPointLimit;

typedef enum VsTimeLimit {
    VS_TIME_LIMIT_5_MINUTES = 0,
    VS_TIME_LIMIT_10_MINUTES = 1,
    VS_TIME_LIMIT_15_MINUTES = 2
} VsTimeLimit;

typedef enum VsSpawnFlags {
    VS_SPAWN_PILOT = 0x1,
    VS_SPAWN_LANDMASTER = 0x2,
    VS_SPAWN_ARWING = 0x4,
    VS_SPAWN_WOLFEN = 0x8
} VsSpawnFlags;

// Size: 0x74
typedef struct PlayerStatistics {
    u16 points;                         // +0x00
    u16 unk_02;                         // +0x02
    u16 unk_04;                         // +0x04
    u16 blasterKills;                   // +0x06
    u16 chargeBlasterGreenKills;        // +0x08
    u16 chargeBlasterBlueKills;         // +0x0A
    u16 chargeBlasterRedKills;          // +0x0C
    u16 homingLauncherKills;            // +0x0E
    u16 sniperRifleKills;               // +0x10
    u16 demonSniperKills;               // +0x12
    u16 sensorBombKills;                // +0x14
    u16 machineGunKills;                // +0x16
    u16 gatlingGunKills;                // +0x18
    u16 fireburstPodKills;              // +0x1A
    u16 missileLauncherKills;           // +0x1C
    u16 grenadeKills;                   // +0x1E
    u16 unk_20;                         // +0x20
    u16 predatorRocketKills;            // +0x22
    u16 demonLauncherKills;             // +0x24
    u16 arwingLaserKills;               // +0x26
    u16 arwingTwinLaserKills;           // +0x28
    u16 arwingTwinLaserKills2;          // +0x2A
    u16 arwingHyperLaserKills;          // +0x2C
    u16 arwingHyperLaserKills2;         // +0x2E
    u16 arwingChargeShotKills;          // +0x30
    u16 arwingHyperChargeShotKills;     // +0x32
    u16 arwingSmartBombKills;           // +0x34
    u16 arwingClusterBombKills;         // +0x36
    u16 wolfenLaserKills;               // +0x38
    u16 wolfenTwinLaserKills;           // +0x3A
    u16 wolfenTwinLaserKills2;          // +0x3C
    u16 wolfenHyperLaserKills;          // +0x3E
    u16 wolfenHyperLaserKills2;         // +0x40
    u16 wolfenChargeShotKills;          // +0x42
    u16 wolfenHyperChargeShotKills;     // +0x44
    u16 wolfenSmartBombKills;           // +0x46
    u16 wolfenClusterBombKills;         // +0x48
    u16 landmasterCannonKills;          // +0x4A
    u16 landmasterHyperShotKills;       // +0x4C
    u16 landmasterChargeShotKills;      // +0x4E
    u16 landmasterHyperChargeShotKills; // +0x50
    u16 landmasterCollisionKills;       // +0x52
    u16 p1Kills;                        // +0x54
    u16 p2Kills;                        // +0x56
    u16 p3Kills;                        // +0x58
    u16 p4Kills;                        // +0x5A
    u16 barriersUsed;                   // +0x5C
    u16 stealthSuitsUsed;               // +0x5E
    u16 firstAidKitsUsed;               // +0x60
    u16 largeFirstAidKitsUsed;          // +0x62
    u16 silverRingsUsed;                // +0x64
    u16 goldRingsUsed;                  // +0x66
    u16 platinumRingsUsed;              // +0x68
    u16 powerUpgradesUsed;              // +0x6A
    u16 unk_6C;                         // +0x6C
    u16 selfDestructs;                  // +0x6E
    f32 crownTimer;                     // +0x70
} PlayerStatistics;

// Size: 0x1FC
// Location in memory:
//   - USA: 0x802A2E54
//   - JAPAN: ???
//   - PAL: ???
typedef struct VsModeData {
    u8 spawnFlags;                   // +0x000 (0x802A2E54) (enum VsSpawnFlags)
    u8 battleType;                   // +0x001 (0x802A2E55) (enum VsBattleType)
    u8 unk_002;                      // +0x002 (0x802A2E56)
    u8 pointLimit;                   // +0x003 (0x802A2E57) (enum VsPointLimit)
    u8 liveLimit;                    // +0x004 (0x802A2E58)
    u8 gameMode;                     // +0x005 (0x802A2E59) (enum VsGameMode)
    u8 unk_006;                      // +0x006 (0x802A2E5A)
    u8 unk_007;                      // +0x007 (0x802A2E5B)
    u8 unk_008;                      // +0x008 (0x802A2E5C)
    u8 unk_009;                      // +0x009 (0x802A2E5D)
    u8 unk_00A;                      // +0x00A (0x802A2E5E) (padding?)
    u8 unk_00B;                      // +0x00B (0x802A2E5F) (padding?)
    f32 timeLimit;                   // +0x00C (0x802A2E60)
    u8 unk_010;                      // +0x010 (0x802A2E64) (Player 2D Array)
    u8 unk_011;                      // +0x011 (0x802A2E65)
    u8 unk_012;                      // +0x012 (0x802A2E66)
    u8 unk_013;                      // +0x013 (0x802A2E67)
    u8 p1Team;                       // +0x014 (0x802A2E68)
    u8 p2Team;                       // +0x015 (0x802A2E69)
    u8 p3Team;                       // +0x016 (0x802A2E6A)
    u8 p4Team;                       // +0x017 (0x802A2E6B)
    f32 p1Timer;                     // +0x018 (0x802A2E6C)
    f32 p2Timer;                     // +0x01C (0x802A2E70)
    f32 p3Timer;                     // +0x020 (0x802A2E74)
    f32 p4Timer;                     // +0x024 (0x802A2E78)
    PlayerStatistics playerStats[4]; // +0x028 (0x802A2E7C) p1-p4 stats blocks
    u32 unk_1F8;                     // +0x1F8 (0x802A304C) (padding?)
} VsModeData;

extern VsModeData g_VsModeData;

#endif
