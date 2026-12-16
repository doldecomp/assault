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
    s16 Points;                          // +0x00
    s16 Unk_1;                           // +0x02
    s16 Unk_2;                           // +0x04
    s16 BlasterKills;                    // +0x06
    s16 ChargeBlasterGreenKills;         // +0x08
    s16 ChargeBlasterBlueKills;          // +0x0A
    s16 ChargeBlasterRedKills;           // +0x0C
    s16 HomingLauncherKills;             // +0x0E
    s16 SniperRifleKills;                // +0x10
    s16 DemonSniperKills;                // +0x12
    s16 SensorBombKills;                 // +0x14
    s16 MachineGunKills;                 // +0x16
    s16 GatlingGunKills;                 // +0x18
    s16 FireBurstPodKills;               // +0x1A
    s16 MissileLauncherKills;            // +0x1C
    s16 GrenadeKills;                    // +0x1E
    s16 Unk_3;                           // +0x20
    s16 PredatorRocketKills;             // +0x22
    s16 DemonLauncherKills;              // +0x24
    s16 ArwingLaserKills;                // +0x26
    s16 ArwingTwinLaserKills;            // +0x28
    s16 ArwingTwinLaserKills2;           // +0x2A
    s16 ArwingHyperLaserKills;           // +0x2C
    s16 ArwingHyperLaserKills2;          // +0x2E
    s16 ArwingChargeShotKills;           // +0x30
    s16 ArwingHyperChargeShotKills;      // +0x32
    s16 ArwingSmartBombKills;            // +0x34
    s16 ArwingClusterBombKills;          // +0x36
    s16 WolfenLaserKills;                // +0x38
    s16 WolfenTwinLaserKills;            // +0x3A
    s16 WolfenTwinLaserKills2;           // +0x3C
    s16 WolfenHyperLaserKills;           // +0x3E
    s16 WolfenHyperLaserKills2;          // +0x40
    s16 WolfenChargeShotKills;           // +0x42
    s16 WolfenHyperChargeShotKills;      // +0x44
    s16 WolfenSmartBombKills;            // +0x46
    s16 WolfenClusterBombKills;          // +0x48
    s16 LandmasterCannonKills;           // +0x4A
    s16 LandmasterHyperShotKills;        // +0x4C
    s16 LandmasterChargeShotKills;       // +0x4E
    s16 LandmasterHyperChargeShotKills;  // +0x50
    s16 LandmasterCollisionKills;        // +0x52
    s16 P1Kills;                         // +0x54
    s16 P2Kills;                         // +0x56
    s16 P3Kills;                         // +0x58
    s16 P4Kills;                         // +0x5A
    s16 BarriersUsed;                    // +0x5C
    s16 StealthSuitsUsed;                // +0x5E
    s16 FirstAidKitsUsed;                // +0x60
    s16 LargeFirstAidKitsUsed;           // +0x62
    s16 SilverRingsUsed;                 // +0x64
    s16 GoldRingsUsed;                   // +0x66
    s16 PlatinumRingsUsed;               // +0x68
    s16 PowerUpgradesUsed;               // +0x6A
    s16 Unk_4;                           // +0x6C
    s16 SelfDestructs;                   // +0x6E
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
  u8 unk_007[0x1F6];            	// +0x007 (0x802A2E5B)
  u8 unk_008;						// +0x008 (0x802A2E5C)
  u8 unk_009						// +0x009 (0x802A2E5D)
  u8 unk_00A;						// +0x00A (0x802A2E5E) (Padding?)
  u8 unk_00B;						// +0x00B (0x802A2E5F) (Padding?)
  f32 timeLimit;					// +0x00C (0x802A2E60)
  u8 unk_010; 						// +0x010 (0x802A2E64) (Player 2D Array)
  u8 unk_011;						// +0x011 (0x802A2E65)
  u8 unk_012;						// +0x102 (0x802A2E66)
  u8 unk_013;						// +0x103 (0x802A2E67)
  u8 p1Team;						// +0x104 (0x802A2E68)
  u8 p2Team;						// +0x105 (0x802A2E69)
  u8 p3Team;						// +0x106 (0x802A2E6A)
  u8 p4Team;						// +0x107 (0x802A2E6B)
  f32 p1Timer;						// +0x104 (0x802A2E6C)
  f32 p2Timer;						// +0x108 (0x802A2E70)
  f32 p3Timer;						// +0x10C (0x802A2E74)
  f32 p4Timer;						// +0x110 (0x802A2E78)
  playerStatistics playerStats[4];	// p1-p4 stats blocks
} g_VsModeDataStruct;

extern g_VsModeDataStruct g_VsModeData;

#endif
