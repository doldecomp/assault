#ifndef GLOBALS_GAMESTATE_H
#define GLOBALS_GAMESTATE_H

#include <dolphin/types.h>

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
} PlayerWeaponHoldID;

typedef enum PlayerHUDType {
    PLAYER_HUD_PILOT = 0,
    PLAYER_HUD_ARWING = 1,
    PLAYER_HUD_LANDMASTER = 2
} PlayerHUDType;

typedef enum PlayerControlType {
    PLAYER_CONTROLS_SINGLESTICK = 0,
    PLAYER_CONTROLS_RRUN = 1,
    PLAYER_CONTROLS_DUALSTICK = 2,
    PLAYER_CONTROLS_BOT = 3 // used in missions 3, 6, and 9 for Slippy and Krystal
} PlayerControlType;

typedef enum PlayerHandicap {
    PLAYER_HANDICAP_NONE = 0,
    PLAYER_HANDICAP_LOW = 1,
    PLAYER_HANDICAP_HIGH = 2
} PlayerHandicap;

typedef enum StageType {
    STAGE_TYPE_ONRAILS = 0,
    STAGE_TYPE_ALLRANGE = 1,
    STAGE_TYPE_WING_RIDING = 2
} StageType;

typedef enum PlayerCharacterSelection {
    CHAR_SELECT_FOX = 0,
    CHAR_SELECT_FALCO = 1,
    CHAR_SELECT_SLIPPY = 2,
    CHAR_SELECT_KRYSTAL = 3,
    CHAR_SELECT_PEPPY = 4,
    CHAR_SELECT_WOLF = 5
} PlayerCharacterSelection;

// Size: 0x48
// A lot of these are read only (meaning their value is set every frame)
typedef struct PlayerInfo {
    u32* playerPointer;         // +0x00 TODO: retype once the player struct exists
    u32 playerHeapObjID;        // +0x04
    s16 currentAmmo;            // +0x08
    u8 weaponHoldID;            // +0x0A (enum PlayerWeaponHoldID)
    u8 bombAmount;              // +0x0B
    u8 isClusterBomb;           // +0x0C
    u8 isBombActive;            // +0x0D
    u8 barrierAmount;           // +0x0E
    u8 unk_0F;                  // +0x0F
    u8 cameraFov;               // +0x10 (might be wrong?)
    s8 isUsingSniperScope;      // +0x11
    s8 isCrosshairHidden;       // +0x12
    s8 hudType;                 // +0x13 (enum PlayerHUDType)
    s8 isNearEnterableVehicle;  // +0x14
    s8 livesAmount;             // +0x15
    u8 isStealthed;             // +0x16
    s8 isAboutToWin;            // +0x17 (unused in singleplayer?)
    s16 pilotCurrentHealth;     // +0x18
    s16 pilotMaxHealth;         // +0x1A
    s16 vehicleCurrentHealth;   // +0x1C
    s16 vehicleMaxHealth;       // +0x1E
    f32 boostGaugeSize;         // +0x20 (0.0 - 1.0 scale. This is for Arwing Boost/Brake/Maneuvers, Landmaster hover, and Jetpack Hover)
    s16 scoreVsMode;            // +0x24 (unused in singleplayer)
    u8 unk_26[2];               // +0x26 (padding?)
    u32 reticleTargetHeapObjID; // +0x28
    u32 frameCountLastHit;      // +0x2C (updates on respawn. For Vs Mode it updates on hit as well)
    u8 unk_30;                  // +0x30
    u8 unk_31[3];               // +0x31 (padding?)
    u32 unk_timerTickUp;        // +0x34 (only 0x000000FF bits matters)
    s16 unk_timerTickDown;      // +0x38
    s16 unk_timerBehavior;      // +0x3A (its value affects above two timers)
    u32 unk_anotherTimer;       // +0x3C
    u32 unk_aLargeFlag;         // +0x40
    u32 unk_44;                 // +0x44
} PlayerInfo;

// Size: 0x7
typedef struct PlayerSettings {
    u8 controlType;            // +0x00 (enum PlayerControlType)
    u8 isPilotUninverted;      // +0x01
    u8 isArwingUninverted;     // +0x02
    u8 isLandmasterUninverted; // +0x03
    u8 isDualStickControls;    // +0x04 (0 if no, 2 if yes)
    u8 isRumbleEnabled;        // +0x05
    u8 handicap;               // +0x06 (enum PlayerHandicap)
} PlayerSettings;

// Size: 0x1AC
// Location in memory:
//   - USA: 0x802A2B60
//   - JAPAN: 0x802A71A0
//   - PAL: 0x802BCF20
typedef struct GameState {
    PlayerInfo players[4];      // +0x000 (0x802A2B60)
    PlayerSettings settings[4]; // +0x120 (0x802A2C80)
    u8 mapIndex;                // +0x13C (0x802A2C9C)
    u8 isVersusMode;            // +0x13D (0x802A2C9D)
    u8 unk_13E;                 // +0x13E (0x802A2C9E)
    u8 stageType;               // +0x13F (0x802A2C9F) (enum StageType)
    u8 missionNumber;           // +0x140 (0x802A2CA0)
    u8 missionSegment;          // +0x141 (0x802A2CA1)
    u8 gameState;               // +0x142 (0x802A2CA2)
    u8 p1CharacterSelection;    // +0x143 (0x802A2CA3) (enum PlayerCharacterSelection)
    u8 p2CharacterSelection;    // +0x144 (0x802A2CA4) (enum PlayerCharacterSelection)
    u8 p3CharacterSelection;    // +0x145 (0x802A2CA5) (enum PlayerCharacterSelection)
    u8 p4CharacterSelection;    // +0x146 (0x802A2CA6) (enum PlayerCharacterSelection)
    u8 unk_147;                 // +0x147 (0x802A2CA7)
    u16 isPaused;               // +0x148 (0x802A2CA8)
    u16 unk_14A;                // +0x14A (0x802A2CAA)
    u8 unk_14C;                 // +0x14C (0x802A2CAC)
    u8 unk_14D;                 // +0x14D (0x802A2CAD)
    u8 unk_14E;                 // +0x14E (0x802A2CAE)
    u8 unk_14F;                 // +0x14F (0x802A2CAF)
    u16 unk_150;                // +0x150 (0x802A2CB0)
    u8 enabledPlayersMask;      // +0x152 (0x802A2CB2)
    u8 enabledPlayersCount;     // +0x153 (0x802A2CB3)
    u8 vehicleEnterExitFlag;    // +0x154 (0x802A2CB4)
    u8 unk_155[0x57];           // +0x155 (0x802A2CB5)
} GameState;

extern GameState g_GameState;

#endif
