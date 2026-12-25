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

typedef enum MapID {
    MAPID_KATINA_OUTPOST = 0,
    MAPID_SARGASSO_BASE = 1, // both inner and outer
    MAPID_FICHINA = 2,
    MAPID_TITANIA = 3,
    MAPID_CORNERIA = 4,
    MAPID_ORBITAL_GATE = 5,
    MAPID_APAROID_HOMEWORLD = 6,
    MAPID_APAROID_QUEEN_ALL_RANGE_ARENA = 7,
    MAPID_ZONESS = 8,
    MAPID_GREAT_FOX = 9,
    MAPID_SAURIA = 10,
    MAPID_UNUSED_BIG_SHIP = 11,
    MAPID_SIMPLE_MAP_1 = 12,
    MAPID_SIMPLE_MAP_2 = 13,
    MAPID_SIMPLE_MAP_3 = 14,
    MAPID_SIMPLE_MAP_4 = 15,
    MAPID_SIMPLE_MAP_5 = 16,
    MAPID_MISSION_1_SPACE_SEGMENT = 18,
    MAPID_MISSION_5_SPACE_SEGMENT = 19,
    MAPID_MISSION_10_ON_RAILS_SEGMENT = 21,
    MAPID_APAROID_QUEEN_ON_RAILS_ARENA = 23,
    MAPID_FORTUNA = 25,
    MAPID_OKINNY_ARENA = 26, // this is the same ID for the aparoid boss afterwards
    MAPID_PIGMA_ARENA = 28
} MapID;

typedef enum CurrentGameState {
    GAMESTATE_LOADING_IN = 0,
    GAMESTATE_LOADING_CUTSCENE = 1, // this isn't set for the last cutscenes of missions
    GAMESTATE_CUTSCENE = 2, // this isn't set for the last cutscenes of missions
    GAMESTATE_LOADING_GAMEPLAY = 3,
    GAMESTATE_GAMEPLAY_INTRO = 4, // mostly seen at start of Vs Mode Matches
    GAMESTATE_GAMEPLAY = 5,
    GAMESTATE_LOADING_TRANSITION = 6, // after completeing mission objective, respawn, etc
    GAMESTATE_TRANSITION_COMPLETE = 7, // usually a very temporary state
    GAMESTATE_FINAL_CUTSCENE = 8,
    GAMESTATE_AFTER_FINAL_CUTSCENE = 9,
} CurrentGameState;

typedef enum ActionFlags {
    ACTIONS_UNK_8000 = 0x8000,
    ACTIONS_UNK_4000 = 0x4000,
    ACTIONS_UNK_2000 = 0x2000,
    ACTIONS_UNK_1000 = 0x1000,
    ACTIONS_UNK_0800 = 0x0800,
    ACTIONS_MUTE_SOUND_FX = 0x0400,
    ACTIONS_MUTE_ALLIES = 0x0200,
    ACTIONS_UNK_0100 = 0x0100,
    ACTIONS_UNK_0080 = 0x0080,
    ACTIONS_MAKE_INVINCIBLE = 0x0040,
    ACTIONS_BLOCK_MOVEMENT = 0x0020,
    ACTIONS_HIDE_HUD = 0x0010,
    ACTIONS_DISABLE_RETICLE = 0x0008,
    ACTIONS_HIDE_PLAYER = 0x0004,
    ACTIONS_UNK_0002 = 0x0002,
    ACTIONS_UNK_0001 = 0x0001,
} ActionFlags;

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
    PlayerInfo players[4];                      // +0x000 (0x802A2B60)
    PlayerSettings settings[4];                 // +0x120 (0x802A2C80)
    u8 mapIndex;                                // +0x13C (0x802A2C9C)
    u8 isVersusMode;                            // +0x13D (0x802A2C9D)
    u8 currentMapID;                            // +0x13E (0x802A2C9E) (enum MapID)
    u8 stageType;                               // +0x13F (0x802A2C9F) (enum StageType)
    u8 missionNumber;                           // +0x140 (0x802A2CA0)
    u8 missionSegment;                          // +0x141 (0x802A2CA1)
    u8 currentState;                            // +0x142 (0x802A2CA2) (enum CurrentGameState)
    u8 p1CharacterSelection;                    // +0x143 (0x802A2CA3) (enum PlayerCharacterSelection)
    u8 p2CharacterSelection;                    // +0x144 (0x802A2CA4) (enum PlayerCharacterSelection)
    u8 p3CharacterSelection;                    // +0x145 (0x802A2CA5) (enum PlayerCharacterSelection)
    u8 p4CharacterSelection;                    // +0x146 (0x802A2CA6) (enum PlayerCharacterSelection)
    u8 unk_147;                                 // +0x147 (0x802A2CA7)
    u16 isPaused;                               // +0x148 (0x802A2CA8)
    u16 blockedActions;                         // +0x14A (0x802A2CAA) (enum ActionFlags) (this is a bool array)
    u8 isGoingBackToMenu;                       // +0x14C (0x802A2CAC)
    u8 hidePilotHealth;                         // +0x14D (0x802A2CAD)
    u8 unk_14E;                                 // +0x14E (0x802A2CAE)
    u8 unk_14F;                                 // +0x14F (0x802A2CAF)
    u16 unk_150;                                // +0x150 (0x802A2CB0)
    u8 enabledPlayersMask;                      // +0x152 (0x802A2CB2)
    u8 enabledPlayersCount;                     // +0x153 (0x802A2CB3)
    u8 vehicleEnterExitFlag;                    // +0x154 (0x802A2CB4)
    u8 p1CameraPosition;                        // +0x155 (0x802A2CB5) (0-3 value inclusive)
    u8 p2CameraPosition;                        // +0x156 (0x802A2CB6) (0-3 value inclusive)
    u8 p3CameraPosition;                        // +0x157 (0x802A2CB7) (0-3 value inclusive)
    u8 p4CameraPosition;                        // +0x158 (0x802A2CB8) (0-3 value inclusive)
    u8 unk_159[3];                              // +0x159 (0x802A2CB9) (padding)
    u32 currentPhaseFrameCount;                 // +0x15C (0x802A2CBC)
    f32 currentPhaseTime;                       // +0x160 (0x802A2CC0)
    f32 onScreenTimer;                          // +0x164 (0x802A2CC4) (used in Fichina boss and Vs Mode)
    u8 isHUDHidden;                             // +0x168 (0x802A2CC8) (seems redundant with blockedActions flag, but this seems more for end of missions/games since elements move off screen too)
    u8 unk_169[6];                              // +0x169 (0x802A2CC9) (unused memory?)
    u8 prolongDeathAllRange;                    // +0x16F (0x802A2CCF) (0 for false, 2 for true. Prevents respawn if value is 2 and on foot)
    u8 unk_170[3];                              // +0x170 (0x802A2CD0) (unused memory?)
    u8 isDeadWingRiding;                        // +0x173 (0x802A2CD3)
    u8 unk_174[3];                              // +0x174 (0x802A2CD4) (unused memory?)
    u8 isDeadOnRails;                           // +0x177 (0x802A2CD7)
    u32* pauseHandlerObj;                       // +0x178 (0x802A2CD8)
    u32* spRespawnHandlerObj;                   // +0x17C (0x802A2CDC)
    u32* unk_180_spObj;                         // +0x180 (0x802A2CE0)
    u32* pickupHandlerObj;                      // +0x184 (0x802A2CE4)
    u32* vehicleHandlerObj;                     // +0x188 (0x802A2CE8)
    u32* playerProjectileHandlerObj;            // +0x18C (0x802A2CEC)
    u32* enemyProjectileHandlerObj;             // +0x190 (0x802A2CF0)
    u32* unk_194_obj;                           // +0x194 (0x802A2CF4)
    f32 IconOverlayMinDist;                     // +0x198 (0x802A2CF8) (This is for the diamonds around players and vehicles)
    f32 IconOverlaySize;                        // +0x19C (0x802A2CFC)
    f32 IconOverlayUnk_1A0;                     // +0x1A0 (0x802A2D00)
    f32 IconOverlayUnk_1A4;                     // +0x1A4 (0x802A2D04)
    u8 cutsceneStatus;                          // +0x1A8 (0x802A2D08) (0 if nothing, 1 if loading cutscene, 2 if done loading)
    u8 cutsceneRequested;                       // +0x1A9 (0x802A2D09) (unused? Set to 0 on mission start, set to 1 on first cutscene that isn't at the start, and never read)
    u8 unk_1AA[2];                              // +0x1AA (0x802A2D0A) (padding)
} GameState;

extern GameState g_GameState;

#endif
