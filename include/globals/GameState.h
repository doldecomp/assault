#ifndef GAMESTATE_H
#define GAMESTATE_H

#include "dolphin/types.h"

typedef enum PlayerWeaponHoldID {
  PLAYER_WEAPON_BLASTER = 0,
  PLAYER_WEAPON_HOMING_LAUNCHER = 1,
  PLAYER_WEAPON_GRENADE = 2,
  PLAYER_WEAPON_PLASMA_CANNON = 3,
  PLAYER_WEAPON_SENSOR_BOMB = 4,
  PLAYER_WEAPON_SNIPER_RIFLE = 5,
  PLAYER_WEAPON_MACHINE_GUN = 6,
  PLAYER_WEAPON_FIREBURST_POD = 7,
  PLAYER_WEAPON_MISSILE_LAUNCHER = 8,
  PLAYER_WEAPON_PREDATOR_ROCKET = 9,
  PLAYER_WEAPON_DEMON_SNIPER_RIFLE = 13,
  PLAYER_WEAPON_GATLING_GUN = 14,
  PLAYER_WEAPON_REVERSAL_WEAPON = 16
};

typedef enum PlayerHUDType {
  PLAYER_HUD_PILOT = 0,
  PLAYER_HUD_ARWING = 1,
  PLAYER_HUD_LANDMASTER = 2
};

typedef enum PlayerControlType {
  PLAYER_CONTROLS_SINGLESTICK = 0,
  PLAYER_CONTROLS_RRUN = 1,
  PLAYER_CONTROLS_DUALSTICK = 2,
  PLAYER_CONTROLS_BOT = 3 // used in missions 3, 6, and 9 for Slippy and Krystal
};

typedef enum PlayerHandicap {
  PLAYER_HANDICAP_NONE = 0,
  PLAYER_CONTROLS_LOW = 1,
  PLAYER_CONTROLS_HIGH = 2
};

// 72 (0x48) bytes in length.
// A lot of these are read only (meaning their value is set every frame)
typedef struct PlayerInfo {
  u32* playerPointer;           // +0x00 (!!!!!! FIX WHEN PLAYER CLASS/STRUCT IS MADE !!!!!!)
  u32 playerHeapObjID;          // +0x04
  s16 currentAmmo;              // +0x08
  u8 weaponHoldID;              // +0x0A (enum PlayerWeaponHoldID)
  u8 bombAmount;                // +0x0B
  u8 isClusterBomb;             // +0x0C
  u8 unk_0D;                    // +0x0D
  u8 barrierAmount;             // +0x0E
  u8 unk_0F;                    // +0x0F

  u8 cameraFov;                 // +0x10 (might be wrong?)
  s8 isUsingSniperScope;        // +0x11
  s8 isCrosshairHidden;         // +0x12
  s8 hudType;                   // +0x13 (enum PlayerHUDType)
  s8 isNearEnterableVehicle;    // +0x14
  s8 livesAmount;               // +0x15
  u8 isHiddenOnRadar;           // +0x16
  s8 isAboutToWin;              // +0x17 (unused in singleplayer?)
  s16 pilotCurrentHealth;       // +0x18
  s16 pilotMaxHealth;           // +0x1A
  s16 vehicleCurrentHealth;     // +0x1C
  s16 vehicleMaxHealth;         // +0x1E

  f32 yellowGaugeSize;          // +0x20 (0.0 - 1.0 scale. This is for Arwing Boost/Brake/Maneuvers, Landmaster hover, and Jetpack Hover)
  s16 scoreVSMode;              // +0x24 (unused in singleplayer)
  u8 unk_26[2];                 // +0x26 (padding?)
  u32 reticleTargetHeapObjID;   // +0x28
  u32 frameCountLastHit;        // +0x2C (updates on respawn. For Vs Mode it updates on hit as well)

  u8 unk_30;                    // +0x30
  u8 unk_31[3];                 // +0x31 (padding?)
  u32 unk_timerTickUp;          // +0x34 (only 0x000000FF bits matters)
  s16 unk_timerTickDown;        // +0x38
  s16 unk_timerBehavior;        // +0x3A (its value affects above two timers)
  u32 unk_anotherTimer;         // +0x3C
  
  u32 unk_aLargeFlag;           // +0x40
  u32 unk_44;                   // +0x44
};

// 7 bytes in length
typedef struct PlayerSettings {
  u8 controlType;               // +0x0 (enum PlayerControlType)
  u8 isPilotUninverted;         // +0x1
  u8 isArwingUninverted;        // +0x2
  u8 isLandmasterUninverted;    // +0x3
  u8 isDualStickControls;       // +0x4 (0 if no, 2 if yes)
  u8 isRumbleEnabled;           // +0x5
  u8 handicap;                  // +0x6 (enum PlayerHandicap)
};

// Location in memory:
//   - USA: 0x802A2B60 (size: 0x1AC)
//   - JAPAN: 0x802A71A0
//   - PAL: 0x802BCF20
typedef struct g_GameStateStruct {
  PlayerInfo players[4];        // +0x000 (0x802A2B60)
  PlayerSettings settings[4];   // +0x120 (0x802A2C80)
  u8 unk_13C[0x1];              // +0x13C (0x802A2C9C)
  u8 isVersusMode;              // +0x13D (0x802A2C9D)
  u8 unk_13E[0x6E];             // +0x13E (0x802A2C9E)
};

extern g_GameStateStruct g_GameState;

#endif
