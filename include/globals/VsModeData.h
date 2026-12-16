#ifndef VsModeData_H
#define VsModeData_H

#include "dolphin/types.h"

typedef enum GameMode {
  MODE_DEFAULT                        = 0,
  MODE_SNIPER_ONLY                    = 1,
  MODE_HOMING_LAUNCHER                = 2,
  MODE_MISSILE_LAUNCHER               = 3,
  MODE_BOOSTER_PACK                   = 4,
  MODE_BOOSTER_PACK_HOMING_LAUNCHER   = 5,
  MODE_SURE_SHOT                      = 6,
  MODE_CROWN                          = 7
} GameMode;

typedef enum BattleType {
	TYPE_POINT		= 0,
	TYPE_SURVIVAL	= 1,
	TYPE_TIME		= 2
};

typedef enum PointLimit {
	LIMIT_3_POINTS	= 0,
	LIMIT_5_POINTS	= 1,
	LIMIT_10_POINTS	= 2,
	LIMIT_20_POINTS	= 3,
	LIMIT_30_POINTS	= 4
};

typedef enum TimeLimit {
	TIME_5_MINUTES	= 0,
	TIME_10_MINUTES	= 1,
	TIME_15_MINUTES	= 2
};

typedef enum SpawnFlags {
	VS_RULES_PILOT 		= 0x1,
	VS_RULES_LANDMASTER	= 0x2,
	VS_RULES_ARWING		= 0x4,
	VS_RULES_WOLFEN		= 0x8
};


typedef struct playerStatistics {
    u16 Points;                          // +0x00
    u16 Unk_02;                           // +0x02
    u16 Unk_04;                           // +0x04
    u16 BlasterKills;                    // +0x06
    u16 ChargeBlasterGreenKills;         // +0x08
    u16 ChargeBlasterBlueKills;          // +0x0A
    u16 ChargeBlasterRedKills;           // +0x0C
    u16 HomingLauncherKills;             // +0x0E
    u16 SniperRifleKills;                // +0x10
    u16 DemonSniperKills;                // +0x12
    u16 SensorBombKills;                 // +0x14
    u16 MachineGunKills;                 // +0x16
    u16 GatlingGunKills;                 // +0x18
    u16 FireBurstPodKills;               // +0x1A
    u16 MissileLauncherKills;            // +0x1C
    u16 GrenadeKills;                    // +0x1E
    u16 Unk_20;                           // +0x20
    u16 PredatorRocketKills;             // +0x22
    u16 DemonLauncherKills;              // +0x24
    u16 ArwingLaserKills;                // +0x26
    u16 ArwingTwinLaserKills;            // +0x28
    u16 ArwingTwinLaserKills2;           // +0x2A
    u16 ArwingHyperLaserKills;           // +0x2C
    u16 ArwingHyperLaserKills2;          // +0x2E
    u16 ArwingChargeShotKills;           // +0x30
    u16 ArwingHyperChargeShotKills;      // +0x32
    u16 ArwingSmartBombKills;            // +0x34
    u16 ArwingClusterBombKills;          // +0x36
    u16 WolfenLaserKills;                // +0x38
    u16 WolfenTwinLaserKills;            // +0x3A
    u16 WolfenTwinLaserKills2;           // +0x3C
    u16 WolfenHyperLaserKills;           // +0x3E
    u16 WolfenHyperLaserKills2;          // +0x40
    u16 WolfenChargeShotKills;           // +0x42
    u16 WolfenHyperChargeShotKills;      // +0x44
    u16 WolfenSmartBombKills;            // +0x46
    u16 WolfenClusterBombKills;          // +0x48
    u16 LandmasterCannonKills;           // +0x4A
    u16 LandmasterHyperShotKills;        // +0x4C
    u16 LandmasterChargeShotKills;       // +0x4E
    u16 LandmasterHyperChargeShotKills;  // +0x50
    u16 LandmasterCollisionKills;        // +0x52
    u16 P1Kills;                         // +0x54
    u16 P2Kills;                         // +0x56
    u16 P3Kills;                         // +0x58
    u16 P4Kills;                         // +0x5A
    u16 BarriersUsed;                    // +0x5C
    u16 StealthSuitsUsed;                // +0x5E
    u16 FirstAidKitsUsed;                // +0x60
    u16 LargeFirstAidKitsUsed;           // +0x62
    u16 SilverRingsUsed;                 // +0x64
    u16 GoldRingsUsed;                   // +0x66
    u16 PlatinumRingsUsed;               // +0x68
    u16 PowerUpgradesUsed;               // +0x6A
    u16 Unk_6C;                           // +0x6C
    u16 SelfDestructs;                   // +0x6E
    f32 CrownTimer;                      // +0x70
} playerStatistics;                      // Size = 0x74


// Location in memory:
//   - USA: 0x802A2E54 (size:0x1FC)
//   - JAPAN: ???
//   - PAL: ???
typedef struct g_VsModeDataStruct {
  u8 spawnFlags;					// +0x000 (0x802A2E54)
  u8 battleType;					// +0x001 (0x802A2E55) (enum BattleType)
  u8 unk_002;						// +0x002 (0x802A2E56)
  u8 pointLimit;					// +0x003 (0x802A2E57) (enum PointLimit)
  u8 liveLimit;						// +0x004 (0x802A2E58)
  u8 gameMode;  					// +0x005 (0x802A2E59) (enum GameMode)
  u8 unk_006;						// +0x006 (0x802A2E5A)
  u8 unk_007;			          	// +0x007 (0x802A2E5B)
  u8 unk_008;						// +0x008 (0x802A2E5C)
  u8 unk_009;						// +0x009 (0x802A2E5D)
  u8 unk_00A;						// +0x00A (0x802A2E5E) (Padding?)
  u8 unk_00B;						// +0x00B (0x802A2E5F) (Padding?)
  f32 timeLimit;					// +0x00C (0x802A2E60)
  u8 unk_010; 						// +0x010 (0x802A2E64) (Player 2D Array)
  u8 unk_011;						// +0x011 (0x802A2E65)
  u8 unk_012;						// +0x012 (0x802A2E66)
  u8 unk_013;						// +0x013 (0x802A2E67)
  u8 p1Team;						// +0x014 (0x802A2E68)
  u8 p2Team;						// +0x015 (0x802A2E69)
  u8 p3Team;						// +0x016 (0x802A2E6A)
  u8 p4Team;						// +0x017 (0x802A2E6B)
  f32 p1Timer;						// +0x014 (0x802A2E6C)
  f32 p2Timer;						// +0x018 (0x802A2E70)
  f32 p3Timer;						// +0x01C (0x802A2E74)
  f32 p4Timer;						// +0x020 (0x802A2E78)
  playerStatistics playerStats[4];	// +0x024 (0x802A2E78) p1-p4 stats blocks
  u32 Unk_1F8;						// +0x1F8 (0x802A304C) (Padding?)
} g_VsModeDataStruct;

extern g_VsModeDataStruct g_VsModeData;

#endif
