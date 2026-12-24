#include <dolphin/types.h>

extern "C" {

// Object type ids assigned by the player actor family.
enum PlayerObjectTypeId {
    PLAYER_OBJECT_TYPE_AUX = 0x224,
    PLAYER_OBJECT_TYPE_MODEL = 0x240,
    PLAYER_OBJECT_TYPE_ACTOR = 0x3B0,
};

#define OBJECT_CHILD_APPEND (-1)
#define OBJECT_BLOCK_SIZE 0x400
#define PLAYER_PILOT_COUNT 8

// Size: 0x48
typedef struct PlayerInfo {
    u32* playerPointer;         // +0x00
    u32 playerHeapObjID;        // +0x04
    s16 currentAmmo;            // +0x08
    u8 weaponHoldID;            // +0x0A
    u8 bombAmount;              // +0x0B
    u8 isClusterBomb;           // +0x0C
    u8 unk_0D;                  // +0x0D
    u8 barrierAmount;           // +0x0E
    u8 unk_0F;                  // +0x0F
    u8 cameraFov;               // +0x10
    s8 isUsingSniperScope;      // +0x11
    s8 isCrosshairHidden;       // +0x12
    s8 hudType;                 // +0x13
    s8 isNearEnterableVehicle;  // +0x14
    s8 livesAmount;             // +0x15
    u8 isHiddenOnRadar;         // +0x16
    s8 isAboutToWin;            // +0x17
    s16 pilotCurrentHealth;     // +0x18
    s16 pilotMaxHealth;         // +0x1A
    s16 vehicleCurrentHealth;   // +0x1C
    s16 vehicleMaxHealth;       // +0x1E
    f32 yellowGaugeSize;        // +0x20
    s16 scoreVSMode;            // +0x24
    u8 unk_26[2];               // +0x26
    u32 reticleTargetHeapObjID; // +0x28
    u32 frameCountLastHit;      // +0x2C
    u8 unk_30;                  // +0x30
    u8 unk_31[3];               // +0x31
    u32 unk_34;                 // +0x34
    s16 unk_38;                 // +0x38
    s16 unk_3A;                 // +0x3A
    u32 unk_3C;                 // +0x3C
    u32 unk_40;                 // +0x40
    u32 unk_44;                 // +0x44
} PlayerInfo;

// Size: 0x07
typedef struct PlayerSettings {
    u8 controlType;            // +0x00
    u8 isPilotUninverted;      // +0x01
    u8 isArwingUninverted;     // +0x02
    u8 isLandmasterUninverted; // +0x03
    u8 isDualStickControls;    // +0x04
    u8 isRumbleEnabled;        // +0x05
    u8 handicap;               // +0x06
} PlayerSettings;

// Size: 0x1AC
typedef struct SceneStateData {
    PlayerInfo players[4];      // +0x000
    PlayerSettings settings[4]; // +0x120
    u8 stageId;                 // +0x13C
    u8 isVersusMode;            // +0x13D
    u8 gameMode;                // +0x13E
    u8 stageEndMode;            // +0x13F
    u8 unk_140[2];              // +0x140
    u8 stagePhase;              // +0x142
    u8 playerActorVariant[4];   // +0x143
    u8 unk_147;                 // +0x147
    u16 sceneFlags;             // +0x148
    u16 stageFlags;             // +0x14A
    u8 unk_14C[0x60];           // +0x14C
} SceneStateData;

struct PlayerActor;

// Size: 0x238
typedef struct PlayerModelState {
    u32 link;                  // +0x000
    u8 unk_004;                // +0x004
    u8 pad_005[9];             // +0x005
    u16 typeId;                // +0x00E
    u8 pad_010[0x0C];          // +0x010
    const char* name;          // +0x01C
    u8 pad_020[8];             // +0x020
    void* freeCallback;        // +0x028
    u8 pad_02C[0x0C];          // +0x02C
    struct PlayerActor* owner; // +0x038
    u8 pad_03C[4];             // +0x03C
    f32 color[3];              // +0x040
    u8 pad_04C[4];             // +0x04C
    f32 lightColors[6];        // +0x050
    f32 lightValues0[6];       // +0x068
    f32 lightValues1[6];       // +0x080
    u8 unk_098[0x48];          // +0x098
    u8 modelInstance[0x4C];    // +0x0E0
    u8 effectHandle[4];        // +0x12C
    u8 pad_130[4];             // +0x130
    s16 soundHandleA;          // +0x134
    s16 soundHandleB;          // +0x136
    u8 pad_138[0x68];          // +0x138
    u32* weakRef;              // +0x1A0
    u32 weakRefId;             // +0x1A4
    f32 blendFactor;           // +0x1A8
    f32 scale;                 // +0x1AC
    f32 worldMatrix[12];       // +0x1B0
    f32 baseMatrix[12];        // +0x1E0
    s16 fadeState;             // +0x210
    u8 pad_212[2];             // +0x212
    f32 morphAmount;           // +0x214
    f32 alpha;                 // +0x218
    u8 pad_21C[0x0C];          // +0x21C
    s16 unk_228[5];            // +0x228
    u8 unk_232;                // +0x232
    s8 unk_233;                // +0x233
    s8 unk_234;                // +0x234
    u8 pad_235[3];             // +0x235
} PlayerModelState;

// Size: 0x30
typedef struct Mat12 {
    f32 v[12]; // +0x00
} Mat12;

// Size: 0x21C
typedef struct PlayerAuxState {
    u32 link;                   // +0x000
    u8 unk_004;                 // +0x004
    u8 pad_005[9];              // +0x005
    u16 typeId;                 // +0x00E
    u8 pad_010[0x0C];           // +0x010
    const char* name;           // +0x01C
    u8 pad_020[8];              // +0x020
    void* freeCallback;         // +0x028
    u8 pad_02C[0x0C];           // +0x02C
    struct PlayerActor* owner;  // +0x038
    f32 segmentPos[4][3];       // +0x03C
    f32 segmentLength[4];       // +0x06C
    f32 tailResponse;           // +0x07C
    f32 segmentBasePos[4][3];   // +0x080
    s16 segmentAngle0[4][3];    // +0x0B0
    s16 segmentAngle1[4][3];    // +0x0C8
    s16 segmentAngle2[4][3];    // +0x0E0
    f32 segmentMatrices[4][12]; // +0x0F8
    u8 pad_1B8[0x30];           // +0x1B8
    f32 segmentFactors[4][3];   // +0x1E8
    u8 pad_218[4];              // +0x218
} PlayerAuxState;

// Size: 0x400
typedef struct PlayerActor {
    u32 link;                        // +0x000
    u8 unk_004;                      // +0x004
    u8 pad_005;                      // +0x005
    u16 flags;                       // +0x006
    u8 pad_008[6];                   // +0x008
    u16 typeId;                      // +0x00E
    u8 pad_010[8];                   // +0x010
    struct PlayerActor* nextSibling; // +0x018
    const char* name;                // +0x01C
    void* updateCallback;            // +0x020
    void* drawCallback;              // +0x024
    void* freeCallback;              // +0x028
    void* redrawCallback;            // +0x02C
    u8 pad_030[8];                   // +0x030
    struct PlayerActor* owner;       // +0x038
    u8 pad_03C[4];                   // +0x03C
    f32 bodyMatrix[16];              // +0x040
    f32 modelPosition[3];            // +0x080
    u8 pad_08C[4];                   // +0x08C
    s32 worldAngleX;                 // +0x090
    s32 worldAngleY;                 // +0x094
    s32 worldAngleZ;                 // +0x098
    u8 pad_09C[0x28];                // +0x09C
    void* damageCallback;            // +0x0C4
    u16 collisionFlags;              // +0x0C8
    u8 pad_0CA[0x14];                // +0x0CA
    s16 health;                      // +0x0DE
    s16 maxHealth;                   // +0x0E0
    u8 pad_E2[4];                    // +0x0E2
    u8 playerSlot;                   // +0x0E6
    u8 unk_E7;                       // +0x0E7
    u8 unk_E8;                       // +0x0E8
    u8 barrierAmount;                // +0x0E9
    u16 vehicleHealth;               // +0x0EA
    u16 vehicleMaxHealth;            // +0x0EC
    s16 gaugeValue;                  // +0x0EE
    u8 pad_F0[4];                    // +0x0F0
    void* resetCallback;             // +0x0F4
    u8 pad_F8[8];                    // +0x0F8
    struct PlayerActor* linkedActor; // +0x100
    PlayerModelState* model;         // +0x104
    PlayerAuxState* auxState;        // +0x108
    u8 pad_10C[0x0A];                // +0x10C
    s8 aimRequest;                   // +0x116
    u8 pad_117[3];                   // +0x117
    s8 aimInput;                     // +0x11A
    s8 controlInput;                 // +0x11B
    u8 pad_11C[0x10];                // +0x11C
    u8 effectHandle[4];              // +0x12C
    void* mountedObject;             // +0x130
    u8 unk_134;                      // +0x134
    u8 unk_135;                      // +0x135
    u8 controlType;                  // +0x136
    u8 isDualStickControls;          // +0x137
    u8 isPilotUninverted;            // +0x138
    u8 handicap;                     // +0x139
    s8 vsModeValue;                  // +0x13A
    u8 pad_13B;                      // +0x13B
    f32 posX;                        // +0x13C
    f32 posY;                        // +0x140
    f32 posZ;                        // +0x144
    f32 unk_148;                     // +0x148
    f32 unk_14C;                     // +0x14C
    f32 unk_150;                     // +0x150
    s16 bodyAngleX;                  // +0x154
    s16 bodyAngleY;                  // +0x156
    s16 bodyAngleZ;                  // +0x158
    s16 unk_15A;                     // +0x15A
    s16 unk_15C;                     // +0x15C
    s16 unk_15E;                     // +0x15E
    f32 unk_160;                     // +0x160
    f32 unk_164;                     // +0x164
    f32 unk_168;                     // +0x168
    s16 unk_16C;                     // +0x16C
    u8 pad_16E[2];                   // +0x16E
    s16 unk_170;                     // +0x170
    s16 unk_172;                     // +0x172
    f32 unk_174;                     // +0x174
    f32 unk_178;                     // +0x178
    f32 unk_17C;                     // +0x17C
    f32 unk_180;                     // +0x180
    f32 unk_184;                     // +0x184
    f32 unk_188;                     // +0x188
    u8 pad_18C[0x0C];                // +0x18C
    f32 unk_198;                     // +0x198
    u8 pad_19C[0x38];                // +0x19C
    f32 unk_1D4;                     // +0x1D4
    f32 unk_1D8;                     // +0x1D8
    f32 unk_1DC;                     // +0x1DC
    s16 aimAngles[3];                // +0x1E0
    s16 aimOffsetX;                  // +0x1E6
    s16 aimOffsetY;                  // +0x1E8
    s16 aimOffsetZ;                  // +0x1EA
    s16 unk_1EC;                     // +0x1EC
    s16 unk_1EE;                     // +0x1EE
    s16 unk_1F0;                     // +0x1F0
    s16 unk_1F2;                     // +0x1F2
    s16 unk_1F4;                     // +0x1F4
    s16 unk_1F6;                     // +0x1F6
    s16 unk_1F8;                     // +0x1F8
    s8 playerIndex;                  // +0x1FA
    s8 pilotIndex;                   // +0x1FB
    u8 unk_1FC;                      // +0x1FC
    u8 unk_1FD;                      // +0x1FD
    s8 state;                        // +0x1FE
    s8 subState;                     // +0x1FF
    s8 variantIndex;                 // +0x200
    u8 previousVariantIndex;         // +0x201
    u8 ammoTypes[0x11];              // +0x202
    u8 unk_213;                      // +0x213
    u8 ammoSlotCount;                // +0x214
    s8 isHidden;                     // +0x215
    u8 isActive;                     // +0x216
    s8 hasBoosterPack;               // +0x217
    u8 unk_218;                      // +0x218
    u8 unk_219;                      // +0x219
    s16 ammo[17];                    // +0x21A
    s8 initialAmmo[17];              // +0x23C
    u8 pad_24D;                      // +0x24D
    u16 damageValue;                 // +0x24E
    f32 aimBlend;                    // +0x250
    f32 blinkTimer;                  // +0x254
    u8 pad_258[4];                   // +0x258
    f32 unk_25C;                     // +0x25C
    f32 respawnTimer;                // +0x260
    f32 unk_264;                     // +0x264
    f32 damageFlashTimer;            // +0x268
    f32 damageFlashFactor;           // +0x26C
    f32 unk_270;                     // +0x270
    f32 angleMatrix[12];             // +0x274
    f32 worldMatrix[12];             // +0x2A4
    u32 unk_2D4;                     // +0x2D4
    u32 unk_2D8;                     // +0x2D8
    u8 pad_2DC[0x3C];                // +0x2DC
    f32 unk_318;                     // +0x318
    f32 unk_31C;                     // +0x31C
    f32 unk_320;                     // +0x320
    s16 unk_324;                     // +0x324
    s16 unk_326;                     // +0x326
    s16 unk_328;                     // +0x328
    u8 pad_32A[2];                   // +0x32A
    u8* modelResource;               // +0x32C
    u8 modelSubResource[0x20];       // +0x330
    u8 pad_350[4];                   // +0x350
    u8* secondaryModelResource;      // +0x354
    f32 unk_358;                     // +0x358
    f32 unk_35C;                     // +0x35C
    u16 modelAnimId0;                // +0x360
    u16 modelAnimId1;                // +0x362
    s8 subModelIdA;                  // +0x364
    s8 subModelIdB;                  // +0x365
    u8 pad_366;                      // +0x366
    u8 unk_367;                      // +0x367
    u8 modelContext[0x24];           // +0x368
    void* subObjectRef;              // +0x38C
    u32 subObjectRefId;              // +0x390
    u32 unk_394;                     // +0x394
    s16 initialAngleX;               // +0x398
    s16 initialAngleY;               // +0x39A
    s16 initialAngleZ;               // +0x39C
    s16 unk_39E;                     // +0x39E
    s8 armState;                     // +0x3A0
    s8 previousArmState;             // +0x3A1
    s8 isSniperScope;                // +0x3A2
    s8 trailRebuildFlag;             // +0x3A3
    u8 unk_3A4;                      // +0x3A4
    u8 unk_3A5;                      // +0x3A5
    s8 hasAlphaOverride;             // +0x3A6
    u8 pad_3A7;                      // +0x3A7
    f32 alphaOverride;               // +0x3A8
    u8 pad_3AC[0x54];                // +0x3AC
} PlayerActor;

static inline void* GetValidSubObject(PlayerActor* self) {
    if (self->subObjectRef != 0 && *(u32*)self->subObjectRef == self->subObjectRefId) {
        return self->subObjectRef;
    }
    return 0;
}

// Size: 0x10
typedef struct BattleStateSlot {
    u8 pad_00[4];  // +0x00
    s16 health;    // +0x04
    s16 maxHealth; // +0x06
    u8 pad_08[8];  // +0x08
} BattleStateSlot;

// Size: 0x1024
typedef struct BattleStateData {
    u8 pad_00[0x24];            // +0x00
    BattleStateSlot slots[256]; // +0x24
} BattleStateData;

extern SceneStateData g_GameState;   // gSceneState
extern BattleStateData lbl_802A2D20; // gBattleState

// Size: 0x1C
typedef struct ObjectPool {
    void* base;      // +0x00
    void* firstFree; // +0x04
    void* lastFree;  // +0x08
    u32 blockSize;   // +0x0C
    u32 maxCount;    // +0x10
    u32 used;        // +0x14
    u32 highWater;   // +0x18
} ObjectPool;

// Size: 0x7C
typedef struct ObjectArenaData {
    PlayerActor* head;   // +0x00
    PlayerActor* tail;   // +0x04
    u32 serial;          // +0x08
    ObjectPool pools[4]; // +0x0C
} ObjectArenaData;
extern ObjectArenaData lbl_802B2900; // gObjectArena

void fn_80108974(s32, void*, s32);
void fn_800FE404(s32);
void fn_800FE368(s32);
void fn_8010B150(void*, s32);
void fn_800FE798(s32, s32, f32, f32, f32);
void fn_800FE768(s32);
void fn_80102D08(s32, s32);
void fn_80091020(s16, f32);
void fn_800D31D8(void*, s32, f32); // gEffectHandle_DestroyOrFade
void fn_80094DD0(void*);
void fn_80040EFC(s32, PlayerActor*, f32); // gAttachWeaponTrailDefault
void fn_8003E69C(s32, s32, f32, s32);
void fn_800134B4(void*, void*, const void*);
void fn_80013454(void*, const void*, const void*);
void fn_8001295C(void*, const s16*, s32);
void fn_800139B8(void*, const s16*, s32, const void*);
void fn_800135E8(void*, void*, s32, f32*);
void fn_80014340(void*, void*, void*);
void fn_8001475C(void*, const void*);
void fn_800335CC(PlayerActor*, void*, void*, void*, s32);
f32 fn_8005DF68(s32, void*, void*, PlayerActor*, s32);
void fn_80014538(void*, const void*, const void*);
void fn_80011CCC(f32*, const f32*); // gCopyAffineMatrix
void fn_8015D214(const void*);      // gSetCurrentMatrix
void fn_801621B0(s32, f32);         // gDrawModelWithFade
void fn_80160D18(s32, f32, f32);
void fn_80162250(s32, s32, f32, f32);
void fn_8017B510(s32, s32);
void fn_8016106C(s32, s32);
void fn_80092F1C(s32, s32, const void*, f32);
void fn_80093180(s32, void*, const void*, f32);
void fn_80016D70(s32, const void*, f32); // gDrawModelWithMatrix
void fn_80177900(s32, s32);              // gSetGameOption
void fn_80019BE0(void);
void fn_80019A1C(s32);
void fn_80019C50(const void*);
void fn_80019808(s32, const void*, const void*);
void fn_80019898(s32, s32);
s32 fn_8003FC38(void);
void fn_80070C78(void*, f32, f32);
f32 fn_80070B80(void);
void fn_800198B8(void);
void fn_800213AC(s32, s32, s32, s32);
void fn_8001D100(f32); // gRequestStageEnd
void fn_8008436C(PlayerActor*, s32, PlayerActor*);
void fn_80083B94(PlayerActor*);
extern f32 lbl_80385B00; // gFrameTimerStep
void fn_80019B90(void);
PlayerActor* fn_800797EC(void*, int, int, f32*, s16*, PlayerActor*); // gPlayerActor_Create
void fn_8007A0A4(PlayerActor*, f32*, s16*);                          // gPlayerActor_Init
void fn_80084D5C(PlayerActor*, s32, s32);
void fn_80084DB0(PlayerActor*, s32, s32);
void fn_800818BC(PlayerActor*, s32);
void fn_8003A23C(void*);
void fn_8008D4FC(PlayerActor*, s32);
void fn_80094D18(void*, s32);
void fn_80016560(s32, s32, s32);
void fn_8003CE84(ObjectArenaData*, PlayerActor*); // gRemoveObjectChildren
void fn_8003CFD0(ObjectArenaData*, PlayerActor*); // gRemoveObject
s32 fn_80092FB8(s16, u8*);
void fn_800A2404(PlayerActor*, s32, u8, s32);
void fn_80025C58(PlayerActor*);
void fn_80016388(s32, s32);
void fn_8007FE88(PlayerActor*);
void fn_80084DE4(PlayerActor*);
void fn_80014E84(void*, const void*, s32, const void*); // gBuildMatrixWithMode
u32 fn_80022BF0(void*, PlayerActor*, f32);
void fn_80084434(PlayerActor*, u32);
void fn_8008C92C(void*, void*, void*, void*, PlayerActor*, s32, s32);
extern u8 g_VsModeData[];
extern u32 lbl_80385B14; // gActivePlayerIndex
extern u32 lbl_80385AE8; // gMainLoopCount
extern u8* lbl_80385190;

void* fn_8003D1D4(ObjectArenaData*, void*, s32, u32); // gCreateObject
void fn_80020288(void*, s32);
void fn_8002010C(void*, s32, s32);
void fn_80032D40(PlayerActor*, s32);
void* fn_80094DE8(void*, void*);
void fn_800950A4(void*, void*, void*, void*);
void fn_800148BC(void*, void*, void*);
void fn_80014A04(void*, const void*, s32, const void*);
void fn_8001D3C0(s32, void*);
void fn_80032460(PlayerActor*, s32);
s32 fn_80032A8C(PlayerActor*, void*);
void fn_8005E0BC(void*, const void*);
void fn_8003A450(void*);
void* fn_80088634(PlayerActor*, s32);
void fn_8007FE10(PlayerActor*);
void fn_80014854(void*);
void fn_800355EC(void*);
s32 Random_Next8__Fi(s32); // gGameRand8__Fi
extern u8 lbl_8029B2F0[];

extern const char lbl_8020B2D0[11] __attribute__((aligned(4))) = "PILOT(FOX)";     // gg_PilotNameFox
extern const char lbl_8020B2DC[13] __attribute__((aligned(4))) = "PILOT(FALCO)";   // gg_PilotNameFalco
extern const char lbl_8020B2EC[14] __attribute__((aligned(4))) = "PILOT(SLIPPY)";  // gg_PilotNameSlippy
extern const char lbl_8020B2FC[15] __attribute__((aligned(4))) = "PILOT(CRYSTAL)"; // gg_PilotNameCrystal
extern const char lbl_8020B30C[12] __attribute__((aligned(4))) = "PILOT(ETC1)";    // gg_PilotNameEtc1
extern const char lbl_8020B318[12] __attribute__((aligned(4))) = "PILOT(ETC2)";    // gg_PilotNameEtc2

// Size: 0x24
typedef struct PlayerActorStats {
    s16 modelId[2]; // +0x00 (primary and alternate model ids)
    s16 unk_04;     // +0x04
    s16 unk_06;     // +0x06
    u16 unk_08;     // +0x08
    u8 modelState;  // +0x0A
    u8 unk_0B;      // +0x0B
    s32 unk_0C;     // +0x0C
    f32 unk_10;     // +0x10
    f32 unk_14;     // +0x14
    f32 unk_18;     // +0x18
    f32 unk_1C;     // +0x1C
    u32 flags;      // +0x20
} PlayerActorStats;

extern u8 lbl_802306F0[];
extern u8 lbl_80230710[];
extern u8 lbl_80230734[];
extern u8 lbl_802308B8[];
extern u8 lbl_80231038[];
extern u8 lbl_802317B8[];
extern u8 lbl_80231F38[];
extern u8 lbl_802326B8[];
extern u8 lbl_80232E38[];

// Size: 0x2A8
typedef struct PlayerActorConfig {
    PlayerActorStats stats[17]; // +0x000
    u8 ammoTypes[20];           // +0x264
    u8* modelDataA[6];          // +0x278
    u8* modelDataB[6];          // +0x290
} PlayerActorConfig;

// Size: 0x140
typedef struct PilotModelData {
    u16 modelIds[6][8];     // +0x000
    f32 modelOffsets[6][8]; // +0x060
    const char* names[8];   // +0x120
} PilotModelData;

// Size: 0x4B8
typedef struct PlayerActorConfigBlock {
    PlayerActorStats stats[17];    // +0x000
    u8 ammoTypes[20];              // +0x264
    u8* modelDataA[6];             // +0x278
    u8* modelDataB[6];             // +0x290
    f32 actorScale[6][3];          // +0x2A8
    s16 modelPairVersus[6][2];     // +0x2F0
    s16 modelPairSingle[6][2];     // +0x308
    s16 fadeModelPairVersus[6][2]; // +0x320
    s16 fadeModelPairSingle[6][2]; // +0x338
    u16 pilotModelIds[6][8];       // +0x350
    f32 pilotModelOffsets[6][8];   // +0x3B0
    const char* pilotNames[8];     // +0x470
    f32 muzzleOffsets[10];         // +0x490
} PlayerActorConfigBlock;

extern const char lbl_80388168[4] = "???"; // gg_PilotUnknownName

// Size: 0x2A8
extern PlayerActorConfig lbl_8022BB20; // gg_PlayerActorConfig
// Size: 0x140
extern PilotModelData lbl_8022BE70; // gg_PilotModelIds
extern f32 lbl_8022BDC8[18];        // gg_PlayerActorScaleTable
extern s16 lbl_8022BE10[6][2];      // gg_PlayerModelPairVersus
extern s16 lbl_8022BE28[6][2];      // gg_PlayerModelPairSingle
extern s16 lbl_8022BE40[6][2];      // gg_PlayerFadeModelPairVersus
extern s16 lbl_8022BE58[6][2];      // gg_PlayerFadeModelPairSingle

PlayerActorConfig lbl_8022BB20 = {
    {
        // gg_PlayerActorConfig
        {0x1FA2, 0x1FA2, -1, -1, 0x270F, 0x00, 0x00, 0x06, 0.0f, 0.5f, 0.0f, 0.15f, 0x00000001},
        {0x1FB3, 0x1FB3, 10, 10, 0x0063, 0x04, 0x00, 0x14, 0.0f, 0.0f, 0.0f, -1.0f, 0x00000000},
        {0x0261, 0x0262, 5, 10, 0x0063, 0x0C, 0x01, 0x1E, 6.0f, 0.0f, 0.0f, 0.0f, 0x0000000C},
        {0x1FDA, 0x1FDA, -1, -1, 0x270F, 0x0D, 0x00, 0x06, 4.0f, 0.03f, 0.11f, -0.9f, 0x00000002},
        {0x05CF, 0x05CE, 5, 5, 0x000A, 0x07, 0x01, 0x1E, 6.0f, 0.0f, 0.0f, 0.0f, 0x00000004},
        {0x1FE1, 0x1FE1, 10, 20, 0x0063, 0x05, 0x00, 0x14, 0.0f, 0.9f, 0.0f, 0.15f, 0x00000010},
        {0x1FE2, 0x1FE2, 200, 200, 0x03E7, 0x08, 0x00, 0x04, 0.0f, 0.7f, 0.0f, 0.25f, 0x00000002},
        {0x0263, 0x0263, 1, 1, 0x0001, 0x0A, 0x01, 0x05, 0.0f, 0.0f, 0.0f, 0.0f, 0x00000004},
        {0x1FBE, 0x1FBE, 3, 5, 0x0005, 0x0B, 0x00, 0x05, 0.0f, 0.0f, 0.0f, 0.0f, 0x00000020},
        {0x0254, 0x0254, 3, 3, 0x0003, 0x0E, 0x01, 0x1E, 6.0f, 0.0f, 0.0f, 0.0f, 0x00000004},
        {0x1FA2, 0x1FA2, -1, -1, 0x270F, 0x00, 0x00, 0x06, 0.0f, 0.7f, 0.0f, 0.15f, 0x00000000},
        {0x1FBF, 0x1FBF, 10, 10, 0x0063, 0x00, 0x00, 0x14, 0.0f, 0.0f, 0.0f, -1.0f, 0x00000000},
        {0x05CF, 0x05CE, 5, 5, 0x000A, 0x00, 0x01, 0x1E, 6.0f, 0.0f, 0.0f, 0.0f, 0x00000000},
        {0x1FA5, 0x1FA5, 5, 20, 0x0063, 0x06, 0x00, 0x14, 0.0f, 0.9f, 0.0f, 0.15f, 0x00000010},
        {0x1FB2, 0x1FB2, 100, 200, 0x03E7, 0x09, 0x00, 0x04, 0.0f, 0.0f, 0.0f, 1.05f, 0x00000002},
        {0x0263, 0x0263, 1, 1, 0x0001, 0x00, 0x01, 0x05, 0.0f, 0.0f, 0.0f, 0.0f, 0x00000000},
        {0x1FA4, 0x1FA4, 3, 3, 0x0003, 0x0F, 0x00, 0x14, 0.0f, 1.0f, 0.0f, 0.0f, 0x00000000},
    },
    {
        0x00,
        0x06,
        0x0E,
        0x01,
        0x08,
        0x10,
        0x05,
        0x0D,
        0x02,
        0x04,
        0x07,
        0x09,
        0x03,
        0x0A,
        0x0B,
        0x0C,
        0x0F,
        0x00,
        0x00,
        0x00,
    },
    {
        lbl_802306F0,
        lbl_802306F0,
        lbl_802306F0,
        lbl_802306F0,
        lbl_80230710,
        lbl_80230734,
    },
    {
        lbl_802308B8,
        lbl_80231038,
        lbl_802317B8,
        lbl_80231F38,
        lbl_802326B8,
        lbl_80232E38,
    },
};

f32 lbl_8022BDC8[18] = {
    // gg_PlayerActorScaleTable
    1.0f,
    1.0f,
    1.0f,
    0.8f,
    1.0f,
    1.2f,
    1.1f,
    1.2f,
    0.75f,
    0.8f,
    1.0f,
    1.0f,
    0.8f,
    1.4f,
    0.7f,
    1.2f,
    1.0f,
    1.4f,
};

s16 lbl_8022BE10[6][2] = {
    // gg_PlayerModelPairVersus
    {0x1F6B, 0x1F6C},
    {0x070D, 0x070F},
    {0x0726, 0x0728},
    {0x0701, 0x0703},
    {0x1F88, 0x1F89},
    {0x1FA0, 0x1FA1},
};

s16 lbl_8022BE28[6][2] = {
    // gg_PlayerModelPairSingle
    {0x1F67, 0x1F68},
    {0x070A, 0x070B},
    {0x0723, 0x0724},
    {0x06FE, 0x06FF},
    {0x1F81, 0x1F82},
    {0x1F9C, 0x1F9D},
};

s16 lbl_8022BE40[6][2] = {
    // gg_PlayerFadeModelPairVersus
    {0x1F69, 0x1F6A},
    {0x070C, 0x070E},
    {0x0725, 0x0727},
    {0x0700, 0x0702},
    {0x1F86, 0x1F87},
    {0x1F9E, 0x1F9F},
};

s16 lbl_8022BE58[6][2] = {
    // gg_PlayerFadeModelPairSingle
    {0x1F65, 0x1F66},
    {0x0708, 0x0709},
    {0x0721, 0x0722},
    {0x06FC, 0x06FD},
    {0x1F7F, 0x1F80},
    {0x1F9A, 0x1F9B},
};

PilotModelData lbl_8022BE70 = {
    {
        // gg_PilotModelIds
        {0x182E, 0x1830, 0x1833, 0x1839, 0x182D, 0x1832, 0x1836, 0x183A},
        {0x2426, 0x2427, 0x2428, 0x3498, 0x287E, 0x287F, 0x2880, 0x3499},
        {0x28DA, 0x28FD, 0x28FE, 0x2983, 0x2948, 0x294A, 0x294B, 0x2984},
        {0x2367, 0x1B3B, 0x2369, 0x3496, 0x23EA, 0x23F0, 0x23F1, 0x3497},
        {0x18A1, 0x18A2, 0x18A3, 0x2A26, 0x18A6, 0x18A7, 0x18A9, 0x2A27},
        {0x19F1, 0x19FE, 0x1A01, 0x2A28, 0x19F6, 0x19FF, 0x1A02, 0x2A29},
    },
    {
        // gg_PilotModelOffsets
        {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.125f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f, 0.0f, 0.12f, 0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f, 0.0f, 0.086f, 0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.125f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f, 0.0f, 0.125f, 0.0f, 0.0f, 0.0f},
    },
    {
        // gg_PilotNames
        lbl_8020B2D0,
        lbl_8020B2DC,
        lbl_8020B2EC,
        lbl_8020B2FC,
        lbl_8020B30C,
        lbl_8020B318,
        lbl_80388168,
        lbl_80388168,
    },
};

f32 lbl_8022BFB0[10] = {
    // gg_PlayerMuzzleOffsets
    0.0f,
    0.0f,
    0.25f,
    0.0f,
    0.0f,
    0.2f,
    0.0f,
    -0.2f,
    0.05f,
    0.0f,
};

// Size: 0x28
typedef struct PlayerStateCache {
    s16 ammo[17]; // +0x00
    u8 unk_22;    // +0x22
    u8 unk_23;    // +0x23
    u8 unk_24;    // +0x24
} __attribute__((aligned(8))) PlayerStateCache;

PlayerStateCache lbl_802BF8B8; // gg_SavedPlayerState
PlayerStateCache lbl_802BF8E0; // gg_PendingPlayerState

s8 lbl_803853C0[8] = {0x01, 0x00, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00}; // gg_PlayerAuxEnabled
s8 lbl_803853C8[8] = {0x00, 0x00, 0x02, 0x01, 0x00, 0x03, 0x00, 0x00}; // gg_PlayerDustEffectIds

char lbl_80385EB0;    // gg_PlayerStateDirty
char lbl_80385EB1[7]; // gg_PlayerStateRestoreFlags

extern const f64 lbl_80388170[1];  // gg_PlayerZeroDouble
extern const f32 lbl_80388178[1];  // gg_PlayerZeroFloat
extern const f32 lbl_8038817C[1];  // gg_PlayerLowThreshold
extern const f32 lbl_80388180[1];  // gg_PlayerEffectHeightOffset
extern const f32 lbl_80388184[1];  // gg_PlayerGaugeScale
extern const f32 lbl_80388190[1];  // gg_PlayerAuxTailScale
extern const char lbl_80388194[5]; // gg_PlayerAuxName
extern const f32 lbl_8038819C[1];  // gg_PlayerArmTransitionTime
extern const f32 lbl_803881A0[1];  // gg_PlayerArmLoweredValue
extern const f32 lbl_803881A4[1];  // gg_PlayerArmRaisedValue
extern const f32 lbl_803881A8[1];  // gg_PlayerOneFloat
extern const f32 lbl_803881AC[1];  // gg_PlayerFadeScale
extern const f32 lbl_803881B0[1];  // gg_PlayerFadeBlendThreshold
extern const f32 lbl_803881B4[1];  // gg_PlayerFlashDecayRate
extern const f32 lbl_803881B8[1];  // gg_PlayerBlinkAlphaScale
extern const f32 lbl_803881BC[1];  // gg_PlayerHitFadeFactor
extern const f32 lbl_803881C0[1];  // gg_PlayerSpawnTimer
extern const f32 lbl_803881C4[1];  // gg_PlayerStageEndDelay
extern const f32 lbl_803881C8[1];  // gg_PlayerDeathTimer
extern const char lbl_803881CC[4]; // gg_PlayerModelName
extern const f32 lbl_803881D0[1];  // gg_PlayerModelBlendFactor
extern const f32 lbl_803881D4[1];  // gg_PlayerInitialTimer

extern const f64 lbl_80388170[1] = {0.0};           // gg_PlayerZeroDouble
extern const f32 lbl_80388178[1] = {0.0f};          // gg_PlayerZeroFloat
extern const f32 lbl_8038817C[1] = {0.1f};          // gg_PlayerLowThreshold
extern const f32 lbl_80388180[1] = {1.5f};          // gg_PlayerEffectHeightOffset
extern const f32 lbl_80388184[1] = {0.0009765625f}; // gg_PlayerGaugeScale

void fn_80077328(PlayerActor* self) { // gPlayerActor_SyncState
    if (self->state != 0) {
        g_GameState.players[self->playerIndex].weaponHoldID = self->variantIndex;
        g_GameState.players[self->playerIndex].currentAmmo = self->ammo[self->variantIndex];
        g_GameState.players[self->playerIndex].barrierAmount = self->barrierAmount;
        if (self->state == 0x18) {
            *(s16*)((u8*)&lbl_802A2D20 + 0x28 + ((self->pilotIndex & 3) << 4)) = self->health;
        }
    }

    if (g_GameState.isVersusMode == 1) {
        fn_80108974(self->playerIndex, &self->posX, self->bodyAngleY + self->aimOffsetY);
    }

    if (self->controlInput > 0) {
        fn_800FE404(self->playerIndex);
    } else if (self->controlInput < 0) {
        fn_800FE368(self->playerIndex);
    }

    if (self->mountedObject != 0 && g_GameState.isVersusMode == 0) {
        f32 pos[3];
        pos[0] = self->posX;
        pos[1] = self->posY;
        pos[2] = self->posZ;
        pos[1] = self->posY + lbl_80388180[0];
        fn_8010B150(pos, lbl_803853C8[(s8)self->pilotIndex]);
    }

    if (self->health > 0) {
        s32 id;
        if (self->mountedObject != 0) {
            id = self->pilotIndex;
        } else {
            id = self->playerIndex;
        }
        fn_800FE798(id, self->bodyAngleY + self->aimOffsetY,
                    self->posX, self->posY, self->posZ);
    } else {
        fn_800FE768(self->playerIndex);
    }

    if (self->linkedActor != 0 &&
        (self->state == 0 || g_GameState.stageEndMode == 2)) {
        self->health = self->linkedActor->health;
        self->vehicleHealth = self->linkedActor->vehicleHealth;
        self->vehicleMaxHealth = self->linkedActor->vehicleMaxHealth;
    } else {
        self->vehicleHealth = 0;
    }

    g_GameState.players[self->playerIndex].pilotCurrentHealth = self->health;
    g_GameState.players[self->playerIndex].pilotMaxHealth = self->maxHealth;
    g_GameState.players[self->playerIndex].vehicleCurrentHealth = self->vehicleHealth;
    g_GameState.players[self->playerIndex].vehicleMaxHealth = self->vehicleMaxHealth;
    g_GameState.players[self->playerIndex].yellowGaugeSize = (f32)self->gaugeValue * lbl_80388184[0];

    if (self->armState == 0) {
        fn_80102D08(self->playerIndex, self->aimOffsetY);
    }
}

extern const f32 lbl_80388190[1] = {0.15f};  // gg_PlayerAuxTailScale
extern const char lbl_80388194[5] = "TAIL";  // gg_PlayerAuxName
extern const f32 lbl_8038819C[1] = {0.5f};   // gg_PlayerArmTransitionTime
extern const f32 lbl_803881A0[1] = {-1.0f};  // gg_PlayerArmLoweredValue
extern const f32 lbl_803881A4[1] = {20.0f};  // gg_PlayerArmRaisedValue
extern const f32 lbl_803881A8[1] = {1.0f};   // gg_PlayerOneFloat
extern const f32 lbl_803881AC[1] = {0.999f}; // gg_PlayerFadeScale
extern const f32 lbl_803881B0[1] = {0.9f};   // gg_PlayerFadeBlendThreshold
extern const f32 lbl_803881B4[1] = {2.0f};   // gg_PlayerFlashDecayRate
extern const f32 lbl_803881B8[1] = {0.7f};   // gg_PlayerBlinkAlphaScale
extern const f32 lbl_803881BC[1] = {0.8f};   // gg_PlayerHitFadeFactor
extern const f32 lbl_803881C0[1] = {30.0f};  // gg_PlayerSpawnTimer
extern const f32 lbl_803881C4[1] = {3.0f};   // gg_PlayerStageEndDelay
extern const f32 lbl_803881C8[1] = {180.0f}; // gg_PlayerDeathTimer
extern const char lbl_803881CC[4] = "SUB";   // gg_PlayerModelName
extern const f32 lbl_803881D0[1] = {0.3f};   // gg_PlayerModelBlendFactor
extern const f32 lbl_803881D4[1] = {600.0f}; // gg_PlayerInitialTimer

void fn_80077614(PlayerAuxState* self) { // gPlayerAuxState_Free
    PlayerActor* owner = self->owner;
    if (owner->link == 0xFFFFFFFFu) {
        return;
    }
    owner->auxState = 0;
}
void fn_80077634(PlayerActor* self) { // gPlayerActor_UpdateArmState
    if (self->subState != 1 && self->subState != 2) {
        self->aimRequest = 0;
    }

    if ((lbl_8022BB20.stats[self->variantIndex].flags & 0x10) == 0 ||
        (self->state >= 0xE && self->state <= 0x10) ||
        self->state >= 0x12) {
        if (self->armState == 0) {
            self->aimRequest = 1;
            self->aimInput = 0;
        } else {
            self->aimRequest = 0;
        }
    }

    if (self->trailRebuildFlag != 0) {
        void* p = GetValidSubObject(self);
        if (p == 0) {
            self->trailRebuildFlag = 0;
            fn_80040EFC(self->playerIndex, self, lbl_80388178[0]);
            g_GameState.players[self->playerIndex].isCrosshairHidden = 0;
        }
    } else {
        switch (self->armState) {
        case 0:
            if (self->state >= 0x13) {
                if (self->state == 0x16) {
                    break;
                }
                self->previousArmState = self->armState;
                fn_8003E69C(self->playerIndex, 3, lbl_8038819C[0], 6);
                self->armState = 3;
                self->aimBlend = lbl_803881A0[0];
                break;
            }
            if (self->aimRequest == 0) {
                break;
            }
            {
                s32 prev = (s8)self->previousArmState;
                if (prev == 1) {
                    self->previousArmState = self->armState;
                    fn_8003E69C(self->playerIndex, prev, lbl_8038819C[0], 6);
                    self->armState = prev;
                    self->aimBlend = lbl_80388178[0];
                } else {
                    self->previousArmState = self->armState;
                    fn_8003E69C(self->playerIndex, prev, lbl_8038819C[0], 6);
                    self->armState = prev;
                    self->aimBlend = lbl_803881A0[0];
                }
            }
            break;
        case 1:
            if (self->state >= 0x13) {
                if (self->state == 0x16) {
                    break;
                }
                self->previousArmState = self->armState;
                fn_8003E69C(self->playerIndex, 3, lbl_8038819C[0], 6);
                self->armState = 3;
                self->aimBlend = lbl_803881A0[0];
                break;
            }
            if (self->state >= 0xE && self->state <= 0x10) {
                self->previousArmState = self->armState;
                fn_8003E69C(self->playerIndex, 2, lbl_8038819C[0], 6);
                self->armState = 2;
                self->aimBlend = lbl_803881A0[0];
                break;
            }
            if (self->aimInput > 0) {
                self->previousArmState = self->armState;
                fn_8003E69C(self->playerIndex, 2, lbl_8038819C[0], 6);
                self->armState = 2;
                self->aimBlend = lbl_803881A0[0];
                break;
            }
            if (self->aimInput < 0) {
                self->previousArmState = self->armState;
                fn_8003E69C(self->playerIndex, 2, lbl_8038819C[0], 6);
                self->armState = 2;
                self->aimBlend = lbl_803881A0[0];
                break;
            }
            if (self->aimRequest != 0) {
                self->previousArmState = self->armState;
                fn_8003E69C(self->playerIndex, 0, lbl_8038819C[0], 6);
                self->armState = 0;
                self->aimBlend = lbl_80388178[0];
            }
            break;
        case 2:
            if (self->state >= 0x13) {
                if (self->state == 0x16) {
                    break;
                }
                self->previousArmState = self->armState;
                fn_8003E69C(self->playerIndex, 3, lbl_8038819C[0], 6);
                self->armState = 3;
                self->aimBlend = lbl_803881A0[0];
                break;
            }
            if (self->aimInput > 0) {
                self->previousArmState = self->armState;
                fn_8003E69C(self->playerIndex, 1, lbl_8038819C[0], 6);
                self->armState = 1;
                self->aimBlend = lbl_803881A4[0];
                break;
            }
            if (self->aimInput < 0) {
                if (lbl_8022BB20.stats[self->variantIndex].flags & 0x10) {
                    self->previousArmState = self->armState;
                    fn_8003E69C(self->playerIndex, 0, lbl_803881A8[0], 6);
                    self->armState = 0;
                    self->aimBlend = lbl_803881A4[0];
                } else {
                    self->previousArmState = self->armState;
                    fn_8003E69C(self->playerIndex, 1, lbl_8038819C[0], 6);
                    self->armState = 1;
                    self->aimBlend = lbl_803881A4[0];
                }
                break;
            }
            if (self->aimRequest != 0) {
                self->previousArmState = self->armState;
                fn_8003E69C(self->playerIndex, 0, lbl_8038819C[0], 6);
                self->armState = 0;
                self->aimBlend = lbl_803881A4[0];
            }
            break;
        case 3:
            break;
        }
    }
    g_GameState.players[self->playerIndex & 3].isUsingSniperScope = self->isSniperScope = (self->armState == 0);
}
void fn_80077AF4(PlayerActor* self) { // gPlayerActor_UpdateModelPose
    s16 angles[3];
    f32 mtx[12];
    f32 rot[9];
    f32 pos[3];
    f32 dir[3];
    f32 vec[3];

    if (lbl_80385B14 == (u32)self->playerIndex) {
        fn_800134B4(mtx, self->modelResource + 0xB88, self->worldMatrix);
        if (lbl_8022BB20.stats[self->variantIndex].flags & 0x10) {
            fn_80013454(vec, lbl_8022BFB0, self->modelResource + 0xB88);
            fn_80013454(vec, vec, self->worldMatrix);
            pos[0] = vec[0];
            pos[1] = vec[1];
            pos[2] = vec[2];
            angles[0] = self->bodyAngleX + self->aimOffsetX;
            angles[1] = self->bodyAngleY + self->aimOffsetY;
            angles[2] = 0;
            fn_8001295C(rot, angles, 4);
            dir[0] = rot[6];
            dir[1] = rot[7];
            dir[2] = rot[8];
        } else {
            vec[0] = self->posX;
            vec[1] = mtx[10];
            vec[2] = self->posZ;
            pos[0] = vec[0];
            pos[1] = vec[1];
            pos[2] = vec[2];
            fn_800139B8(mtx, self->aimAngles, 4, 0);
            dir[0] = mtx[6];
            dir[1] = mtx[7];
            dir[2] = mtx[8];
        }
        if (self->state < 0x13) {
            s32 modelState;
            if (lbl_8022BB20.stats[self->variantIndex].flags & 1) {
                if (self->damageValue < 0x3200) {
                    modelState = lbl_8022BB20.stats[self->variantIndex].modelState;
                } else if (self->damageValue < 0x6400) {
                    modelState = 1;
                } else if (self->damageValue < 0x9600) {
                    modelState = 2;
                } else {
                    modelState = 3;
                }
            } else {
                modelState = lbl_8022BB20.stats[self->variantIndex].modelState;
            }
            fn_800335CC(self, self->modelContext, pos, dir, modelState);
        }
    } else if (g_GameState.isVersusMode == 1 && self->model != 0) {
        pos[0] = self->modelPosition[0];
        pos[1] = self->modelPosition[1];
        pos[2] = self->modelPosition[2];
        fn_8005DF68(self->playerIndex, self->modelPosition, self->model->modelInstance, self, 0);
    }
}
void fn_80077D3C(PlayerActor* self, f32 fade) { // gPlayerActor_DrawModelTransition
    f32 compact[12];
    f32 full[16] __attribute__((aligned(16)));
    f32 c0;
    f32 c1;
    f32 c2;
    u8* base = (u8*)&lbl_8022BB20;
    s16(*table)[2] = ((PlayerActorConfigBlock*)base)->fadeModelPairSingle;
    f32(*coeff)[8];
    PlayerModelState* sub;

    if (g_GameState.isVersusMode != 0) {
        table = ((PlayerActorConfigBlock*)base)->fadeModelPairVersus;
    }

    sub = self->model;
    if (sub != 0) {
        s32 idx = sub->fadeState >> 1;
        if (idx >= 0 && idx < 4) {
            coeff = ((PlayerActorConfigBlock*)base)->pilotModelOffsets;
            c1 = coeff[self->pilotIndex][idx * 2];
            c2 = coeff[self->pilotIndex][idx * 2 + 1];
        } else {
            c2 = lbl_80388178[0];
            c1 = c2;
        }
        c0 = sub->morphAmount;
    } else {
        c0 = lbl_80388178[0];
        c2 = c0;
        c1 = c0;
    }

    fn_80160D18(0, c1, c2);

    if (table[self->pilotIndex][0] != 0) {
        u8* obj = self->modelResource;
        fn_80014538(compact, obj + 0x198, obj + 0x858);
        fn_800134B4(compact, compact, self->worldMatrix);
        fn_80011CCC(full, compact);
        fn_8015D214(full);
        if (c0 < lbl_8038817C[0]) {
            fn_801621B0(table[self->pilotIndex][0], lbl_803881AC[0] * fade);
        } else if (c0 <= lbl_803881B0[0]) {
            fn_80162250(table[self->pilotIndex][0], table[self->pilotIndex][1], c0,
                        lbl_803881AC[0] * fade);
        } else {
            fn_801621B0(table[self->pilotIndex][1], lbl_803881AC[0] * fade);
        }
        fn_80160D18(0, lbl_80388178[0], lbl_80388178[0]);
    }
}
void fn_80077F1C(PlayerActor* self) { // gPlayerActor_Redraw
    f32 color[4];
    f32 values[6];
    f32 mtx2[12];
    f32 mtx0[12];
    f32 mtx1[12];
    f32 alpha;
    f32 scale;
    PlayerModelState* sub;

    if ((g_GameState.stageFlags & 4) == 0 && self->state != 0 &&
        self->state != 0x15 && self->state != 0x17) {
        fn_80019BE0();
        fn_80019A1C(0);
        fn_80019A1C(1);

        sub = self->model;
        if (sub != 0) {
            color[0] = sub->color[0] * lbl_803881A8[0];
            color[1] = sub->color[1] * lbl_803881A8[0];
            color[2] = sub->color[2] * lbl_803881A8[0];
            color[3] = lbl_803881A8[0];
            fn_80019C50(color);

            values[0] = sub->lightValues0[0] * lbl_803881A8[0];
            values[1] = sub->lightValues0[1] * lbl_803881A8[0];
            values[2] = sub->lightValues0[2] * lbl_803881A8[0];
            values[3] = sub->lightValues0[3] * lbl_803881A8[0];
            values[4] = sub->lightValues0[4] * lbl_803881A8[0];
            values[5] = sub->lightValues0[5] * lbl_803881A8[0];
            fn_80019808(0, sub->lightColors, values);
            fn_80019898(0, 1);

            if (fn_8003FC38() <= 1) {
                f32 l3 = sub->lightValues1[3];
                f32 l4 = sub->lightValues1[4];
                f32 l5 = sub->lightValues1[5];
                if (sub->lightValues1[0] + sub->lightValues1[1] + sub->lightValues1[2] + l3 + l4 + l5 > lbl_80388178[0]) {
                    values[0] = sub->lightValues1[0] * lbl_803881A8[0];
                    values[1] = sub->lightValues1[1] * lbl_803881A8[0];
                    values[2] = sub->lightValues1[2] * lbl_803881A8[0];
                    values[3] = l3 * lbl_803881A8[0];
                    values[4] = l4 * lbl_803881A8[0];
                    values[5] = l5 * lbl_803881A8[0];
                    fn_80019808(1, sub->lightColors + 3, values);
                    fn_80019898(1, 1);
                } else {
                    fn_80019898(1, 0);
                }
            }
        }

        fn_80070C78(&self->posX, lbl_803881B4[0], lbl_803881A8[0]);
        alpha = fn_80070B80();
        if (lbl_80388178[0] != self->blinkTimer && g_GameState.sceneFlags == 0 &&
            (lbl_80385AE8 & 1) == 0) {
            alpha *= lbl_803881B8[0];
        }
        if (self->damageFlashTimer > *(const f32*)lbl_80388178) {
            alpha *= lbl_803881A8[0] - lbl_803881BC[0] * self->damageFlashFactor;
        }
        if (self->pilotIndex == 5 && self->model != 0) {
            alpha *= self->model->alpha;
        }
        if (self->hasAlphaOverride != 0) {
            alpha *= self->alphaOverride;
        }
        if (alpha > lbl_8038817C[0]) {
            fn_8017B510(
                lbl_8022BE70.modelIds[self->pilotIndex][0] + 0x10000000,
                lbl_8022BE70.modelIds[self->pilotIndex][self->playerIndex & 3] +
                    0x10000000);
            fn_8017B510(
                lbl_8022BE70.modelIds[self->pilotIndex][4] + 0x10000000,
                lbl_8022BE70.modelIds[self->pilotIndex]
                                     [4 + (self->playerIndex & 3)] +
                    0x10000000);

            s16(*table)[2] = g_GameState.isVersusMode == 0 ? lbl_8022BE28 : lbl_8022BE10;

            if (lbl_80385B14 == (u32)(int)self->playerIndex ||
                *(s16*)(lbl_80385190 + 0xBA) == self->playerIndex) {
                if (lbl_80385B14 != (u32)(int)self->playerIndex ||
                    lbl_80388178[0] != self->aimBlend) {
                    fn_80077D3C(self, alpha);
                }
                if (g_GameState.isVersusMode == 0 && self->playerIndex == 0 &&
                    g_GameState.sceneFlags == 0 && self->model != 0) {
                    scale = self->model->scale;
                    if (scale > lbl_8038817C[0]) {
                        fn_8016106C(table[self->pilotIndex][1], 3);
                        fn_80092F1C(table[self->pilotIndex][1], self->subModelIdB,
                                    self->model->worldMatrix, alpha * scale);
                        fn_8016106C(table[self->pilotIndex][1], 1);
                    }
                }
                fn_80177900(1, 0);
                if (self->subModelIdA >= 0) {
                    fn_80092F1C(table[self->pilotIndex][0], self->subModelIdA,
                                self->worldMatrix, lbl_803881AC[0] * alpha);
                } else {
                    fn_80093180(table[self->pilotIndex][0], self->modelResource,
                                self->worldMatrix, lbl_803881AC[0] * alpha);
                }
                fn_80177900(1, 2);
            } else {
                fn_8016106C(table[self->pilotIndex][1], 1);
                fn_80092F1C(table[self->pilotIndex][1], self->subModelIdB,
                            self->worldMatrix, lbl_803881AC[0] * alpha);
            }

            if (lbl_80385B14 != (u32)self->playerIndex ||
                self->isSniperScope == 0 ||
                lbl_80388178[0] != self->aimBlend) {
                if (g_GameState.isVersusMode == 0 && self->playerIndex == 0 &&
                    g_GameState.sceneFlags == 0 && self->model != 0) {
                    scale = self->model->scale;
                    if (scale > lbl_8038817C[0]) {
                        f32* worldMatrix = self->model->worldMatrix;
                        if (self->model != 0 && scale > lbl_80388178[0]) {
                            s32 modelId =
                                lbl_8022BB20.stats[self->variantIndex].modelId[1];
                            if (modelId != 0 && self->isHidden == 0) {
                                fn_800134B4(mtx0, self->secondaryModelResource + 0xB88,
                                            worldMatrix);
                                fn_8016106C(modelId, 3);
                                fn_80016D70(modelId, mtx0, alpha * scale);
                                fn_8016106C(modelId, 1);
                            }
                        }
                    }
                }
                {
                    s32 slot = self->playerIndex & 3;
                    s32 modelId =
                        lbl_8022BB20.stats[self->variantIndex].modelId[lbl_80385B14 != (u32)slot];
                    if (modelId != 0 && self->isHidden == 0) {
                        fn_800134B4(mtx1, self->modelResource + 0xB88, self->worldMatrix);
                        fn_80016D70(modelId, mtx1, alpha);
                    }
                }
            }
            if (self->hasBoosterPack != 0) {
                fn_800134B4(mtx2, self->modelResource + 0x7C8, self->worldMatrix);
                fn_80016D70(0x5AA, mtx2, alpha);
            }
        }

        fn_800198B8();
        fn_800198B8();
        fn_80019B90();
        fn_80077AF4(self);
    }
}

void fn_80078594(PlayerActor* self) { // gPlayerActor_Draw
    if (g_GameState.stageFlags & 4) {
        return;
    }
    if (self->state == 0x17) {
        self->subModelIdA = -1;
        self->subModelIdB = -1;
        fn_8003CE84(&lbl_802B2900, self);
        fn_8003CFD0(&lbl_802B2900, self);
        return;
    }
    fn_80016560(3, 0, -1);
    if (self->state != 0 && self->state != 0x15 && self->state != 0x17) {
        s16(*table)[2] = g_GameState.isVersusMode != 0 ? lbl_8022BE10 : lbl_8022BE28;
        if (g_GameState.isVersusMode != 0) {
            self->subModelIdA = fn_80092FB8(table[self->pilotIndex][0], self->modelResource);
        } else {
            self->subModelIdA = -1;
        }
        self->subModelIdB = fn_80092FB8(table[self->pilotIndex][1], self->secondaryModelResource);
        if (g_GameState.isVersusMode != 0 || self->playerIndex == 0) {
            fn_800A2404(self, 0, self->playerSlot, 0);
        }
    } else {
        self->subModelIdA = -1;
        self->subModelIdB = -1;
    }
    if (self->flags & 2) {
        fn_80025C58(self);
    }
    fn_80016388(3, 0);
}
static inline void SaveStateAll(PlayerActor* a) {
    for (s32 i = 0; 17 > i; i++) {
        lbl_802BF8E0.ammo[i] = a->ammo[i];
    }
    lbl_802BF8E0.unk_22 = a->unk_E7;
    lbl_802BF8E0.unk_23 = a->unk_E8;
    lbl_802BF8E0.unk_24 = a->barrierAmount;
    lbl_80385EB0 = 1;
}
s32 fn_8007871C(PlayerActor* self) { // gPlayerActor_Update
    if (g_GameState.stageFlags & 4) {
        return;
    }
    fn_80016560(3, 0, -0x80);
    fn_8007FE88(self);
    fn_80084DE4(self);
    if (self->state != 0) {
        f32 vec[3];
        fn_80013454(vec, self->modelResource + 0x78C, self->worldMatrix);
        self->modelPosition[0] = vec[0];
        self->modelPosition[1] = vec[1];
        self->modelPosition[2] = vec[2];
        self->worldAngleX = self->bodyAngleX;
        self->worldAngleY = self->bodyAngleY;
        self->worldAngleZ = self->bodyAngleZ;
        fn_80014E84((u8*)self + 0x40, &self->bodyAngleX, 4, vec);
        self->flags |= 2;
        if (self->health > 0) {
            u32 result = fn_80022BF0(&self->posX, self, lbl_803881A8[0]);
            fn_80084434(self, result);
        }
    } else {
        self->flags &= ~2;
    }
    if (self->model != 0) {
        PlayerModelState* model = self->model;
        f32 tmp[4];
        f32 vec2[3];
        fn_80013454(vec2, self->modelResource + 0x78C, self->worldMatrix);
        if (fn_8003FC38() <= 1) {
            fn_8008C92C(vec2, model->lightValues0, model->lightColors, model->color, self, 1, 0);
            fn_8008C92C(vec2, model->lightValues1, &model->lightColors[3], tmp, self, 1, 1);
        } else {
            fn_8008C92C(vec2, model->lightValues0, model->lightColors, model->color, self, 1, -1);
        }
    }
    if (self->state != 0 && self->state != 0x15 && self->state != 0x17) {
        fn_80077634(self);
    }
    fn_80077328(self);
    self->vsModeValue = g_VsModeData[self->playerIndex + 0x10];
    if (self->playerIndex == 0) {
        SaveStateAll(self);
    }
    fn_80016388(3, 0);
}
void fn_80078A00(PlayerModelState* self) { // gPlayerModelState_Free
    fn_80091020(self->soundHandleA, lbl_80388178[0]);
    fn_80091020(self->soundHandleB, lbl_80388178[0]);
    fn_800D31D8(self->effectHandle, 1, lbl_803881A0[0]);
    PlayerActor* owner = self->owner;
    if (owner->link != 0xFFFFFFFFu) {
        owner->model = 0;
    }
}
void fn_80078A6C(PlayerActor* self) { // gPlayerActor_Free
    if (self->secondaryModelResource != self->modelResource) {
        fn_80094DD0((void*)self->secondaryModelResource);
    }
    fn_80094DD0((void*)self->modelResource);
    self->updateCallback = 0;
    self->drawCallback = 0;
    self->redrawCallback = 0;
}
void fn_80078AC0(void) { // gPlayerState_CommitPendingState
    if (lbl_80385EB0 != 0) {
        lbl_802BF8B8 = lbl_802BF8E0;
        lbl_80385EB1[0] = 1;
    }
}
void fn_80078B64(void) { // gPlayerState_ClearPendingState
    lbl_80385EB0 = 0;
    lbl_80385EB1[0] = 0;
}
s32 fn_80078B74(PlayerActor* self) { // gPlayerActor_SetAlive
    if (self->link == 0xFFFFFFFFu) {
        return -1;
    }
    self->state = 1;
    return 0;
}
static inline void Player_InitAuxState(PlayerActor* self) {
    f32 lvec[3];
    f32 mtx[12];
    PlayerAuxState* state = self->auxState;
    if (state != 0) {
        for (s32 i = 0; i < 4; i++) {
            fn_800134B4(state->segmentMatrices[i], self->modelResource + 0x4F8 + i * 0x30,
                        self->worldMatrix);
            s32 idx = (s8)self->modelResource[0x3D + i];
            fn_80014340(mtx, self->modelResource + 0x4F8 + i * 0x30,
                        self->modelResource + 0x48 + idx * 0x30);
            state->segmentAngle1[i][0] = 0;
            state->segmentAngle1[i][1] = 0;
            state->segmentAngle1[i][2] = 0;
            fn_800135E8(mtx, state->segmentAngle1[i], 0, lvec);
            state->segmentPos[i][0] = lvec[0];
            state->segmentPos[i][1] = lvec[1];
            state->segmentPos[i][2] = lvec[2];
            state->segmentBasePos[i][0] = lvec[0];
            state->segmentBasePos[i][1] = lvec[1];
            state->segmentBasePos[i][2] = lvec[2];
            f32 mag = lvec[0] * lvec[0] + lvec[1] * lvec[1] + lvec[2] * lvec[2];
            f64 dist;
            if (lbl_80388178[0] == mag) {
                dist = lbl_80388170[0];
            } else {
                dist = (f64)mag * __frsqrte((f64)mag);
            }
            state->segmentLength[i] = (f32)dist;
            state->segmentAngle0[i][0] = 0;
            state->segmentAngle0[i][1] = 0;
            state->segmentAngle0[i][2] = 0;
            state->segmentAngle2[i][0] = 0;
            state->segmentAngle2[i][1] = 0;
            state->segmentAngle2[i][2] = 0;
            state->segmentFactors[i][0] = lbl_80388178[0];
            state->segmentFactors[i][1] = lbl_80388178[0];
            state->segmentFactors[i][2] = lbl_80388178[0];
        }
        state->tailResponse = lbl_80388190[0];
    }
}
s32 fn_80078B9C(void* selfv, const f32* pos, const s16* angle, s32 mode) { // gPlayerActor_Reset
    if (((PlayerActor*)selfv)->link == 0xFFFFFFFFu) {
        return -1;
    }
    PlayerActor* self = (PlayerActor*)selfv;
    if (pos != 0) {
        self->posX = pos[0];
        self->posY = pos[1];
        self->posZ = pos[2];
        self->unk_148 = lbl_80388178[0];
        self->unk_14C = lbl_80388178[0];
        self->unk_150 = lbl_80388178[0];
    }
    if (angle != 0) {
        self->bodyAngleX = angle[0];
        self->bodyAngleY = angle[1];
        self->bodyAngleZ = angle[2];
        self->bodyAngleZ = 0;
        self->bodyAngleX = 0;
        self->unk_15A = 0;
        self->unk_15C = 0;
        self->unk_15E = 0;
        self->aimOffsetX = 0;
        self->aimOffsetY = 0;
        self->aimOffsetZ = 0;
        self->unk_1EC = 0;
        self->unk_1EE = 0;
        self->unk_1F0 = 0;
    }
    fn_800139B8(self->angleMatrix, angle, 4, pos);
    self->initialAngleX = self->bodyAngleX;
    self->initialAngleY = self->bodyAngleY;
    self->initialAngleZ = self->bodyAngleZ;
    fn_8001475C(self->worldMatrix, self->angleMatrix);

    Player_InitAuxState(self);

    PlayerActor* target = self->linkedActor;
    if (target == 0 || target->vehicleHealth == 0) {
        fn_8008436C(self, 0, 0);
        self->linkedActor = 0;
    } else {
        fn_8008436C(self, 2, target);
    }

    if (mode != 1) {
        self->previousVariantIndex = self->variantIndex;
        self->variantIndex = 0;
        self->state = 0x10;
        self->subState = 8;
        self->unk_367 = 0;
        self->subState = 0;
        self->respawnTimer = lbl_803881C0[0];
        fn_80094D18(self->modelResource, 0x10);
        fn_80094D18(self->modelSubResource, 0x10);
        self->modelAnimId0 = 0x10;
        self->modelAnimId1 = 0x10;
        fn_80040EFC(self->playerIndex, self, lbl_803881A8[0]);
        self->previousArmState = self->armState;
        fn_8003E69C(self->playerIndex, 2, lbl_80388178[0], 6);
        self->armState = 2;
        self->aimBlend = lbl_803881A0[0];
    } else {
        if (g_GameState.isVersusMode == 0 && self->playerIndex == 0) {
            fn_8001D100(lbl_803881C4[0]);
        }
        self->health = 0;
        g_GameState.players[self->playerIndex].pilotCurrentHealth = 0;
        self->state = 0x15;
        self->subState = 0;
        self->unk_367 = 1;
        self->respawnTimer = lbl_803881C8[0];
        fn_80094D18(self->modelResource, 0x1E);
        fn_80094D18(self->modelSubResource, 0x1E);
        self->modelAnimId0 = 0x1E;
        self->modelAnimId1 = 0x1E;
    }
    self->blinkTimer = lbl_80388178[0];
    self->isActive = 1;
    fn_8008D4FC(self, 1);
    return 0;
}
s32 fn_80078F8C(PlayerActor* self, s32 arg) { // gPlayerActor_BeginDeath
    if (self->link == 0xFFFFFFFFu) {
        return -1;
    }
    fn_800213AC(self->playerSlot, 1, 5, -1);
    self->armState = 2;
    self->isSniperScope = 0;
    g_GameState.players[self->playerIndex & 3].isUsingSniperScope = 0;
    self->subState = 0;
    self->unk_367 = 1;
    self->health = 0;
    self->respawnTimer = lbl_803881C8[0];
    self->damageFlashTimer = lbl_80388178[0];
    self->damageFlashFactor = lbl_80388178[0];
    lbl_80385EB0 = 0;
    lbl_80385EB1[0] = 0;
    if (g_GameState.isVersusMode == 0 && self->playerIndex == 0) {
        fn_8001D100(lbl_803881C4[0]);
    }
    fn_8008436C(self, 0, 0);
    if (arg != 0) {
        self->state = 0x16;
        fn_80094D18(self->modelResource, 0x1C);
        fn_80094D18(self->modelSubResource, 0x1C);
        self->modelAnimId0 = 0x1C;
        self->modelAnimId1 = 0x1C;
        self->unk_1FC = 0;
        self->unk_14C = lbl_8038817C[0] * lbl_80385B00;
    } else {
        self->state = 0x13;
        fn_80094D18(self->modelResource, 0x1E);
        fn_80094D18(self->modelSubResource, 0x1E);
        self->modelAnimId0 = 0x1E;
        self->modelAnimId1 = 0x1E;
    }
    return 0;
}
s32 fn_800790F4(PlayerActor* self, s32 arg) { // gPlayerActor_DetachFromActor
    if (self->link == 0xFFFFFFFFu) {
        return -1;
    }
    self->linkedActor = (PlayerActor*)arg;
    self->state = 0;
    self->subState = 0;
    if (self->model != 0) {
        fn_8003A23C(self->model->unk_098);
    }
    self->damageFlashTimer = lbl_80388178[0];
    self->damageFlashFactor = lbl_80388178[0];
    s32 slot = self->playerIndex;
    g_GameState.players[slot].isHiddenOnRadar = 0;
    self->variantIndex = self->previousVariantIndex;
    fn_8008D4FC(self, 0);
    return 0;
}
void fn_8007919C(void* parent, s32 pilot, f32* pos, s16* angle) { // gPlayerActor_SpawnMissionActor
    g_GameState.settings[1].controlType = 3;
    PlayerActor* actor = fn_800797EC(parent, 1, pilot, pos, angle, 0);
    if (actor != 0 && actor->state == 1) {
        actor->controlType = 3;
        actor->state = 1;
        actor->subState = 2;
        actor->unk_367 = 1;
        actor->collisionFlags &= ~0xC000;
        BattleStateSlot* slot = &lbl_802A2D20.slots[pilot];
        slot->health = actor->health;
        slot->maxHealth = actor->health;
    }
}
static inline void CopyStateAll(PlayerActor* a) {
    for (s32 i = 0; 17 > i; i++) {
        a->ammo[i] = lbl_802BF8B8.ammo[i];
    }
    a->unk_E7 = lbl_802BF8B8.unk_22;
    a->unk_E8 = lbl_802BF8B8.unk_23;
    a->barrierAmount = lbl_802BF8B8.unk_24;
}
PlayerActor* fn_80079250(void* parent, s32 slot, s32 color, const f32* pos, const s16* angle, PlayerActor* src) { // gPlayerActor_Clone
    f32 mtx[16] __attribute__((aligned(16)));
    f32 posCopy[3];
    s16 angleCopy[3];

    if (src != 0) {
        posCopy[0] = src->modelPosition[0];
        posCopy[1] = src->modelPosition[1];
        posCopy[2] = src->modelPosition[2];
        angleCopy[0] = (s16)src->worldAngleX;
        angleCopy[1] = (s16)src->worldAngleY;
        angleCopy[2] = (s16)src->worldAngleZ;
        fn_80014E84(src->bodyMatrix, angleCopy, 4, posCopy);
        fn_80014E84(mtx, angle, 4, pos);
        fn_800148BC(mtx, mtx, src->bodyMatrix);
        angleCopy[0] = 0;
        angleCopy[1] = 0;
        angleCopy[2] = 0;
        fn_80014A04(mtx, angleCopy, 4, posCopy);
    } else {
        return 0;
    }

    PlayerActor* actor = fn_800797EC(parent, slot, color, posCopy, angleCopy, src);
    if (actor != 0 && actor->linkedActor != 0) {
        actor->state = 7;
        actor->subState = 2;
        actor->isActive = 1;
        fn_8008436C(actor, 2, actor->linkedActor);
        if (lbl_80385EB1[0] != 0 && actor->playerIndex == 0) {
            CopyStateAll(actor);
            fn_80084D5C(actor, 3, 0);
        }
        fn_80084D5C(actor, 3, -1);
        actor->previousVariantIndex = 3;
        actor->variantIndex = 3;
        fn_80094D18(actor->modelResource, 36);
        fn_80094D18(actor->modelSubResource, 36);
        actor->modelAnimId0 = 36;
        actor->modelAnimId1 = 36;
        fn_80040EFC(slot, actor, lbl_80388178[0]);
        actor->previousArmState = actor->armState;
        fn_8003E69C(actor->playerIndex, 2, lbl_80388178[0], 6);
        actor->armState = 2;
        actor->aimBlend = lbl_803881A0[0];
    }
    return actor;
}
PlayerActor* fn_80079514(void* parent, s32 slot, s32 color, f32* pos, s16* angle, // gPlayerActor_SpawnWithFlags
                         PlayerActor* linkedActor, s32 flags) {
    PlayerActor* actor = fn_800797EC(parent, slot, color, pos, angle, linkedActor);
    if (actor != 0 && actor->state == 1 && (flags & 1)) {
        fn_80084DB0(actor, 0x10, 3);
        fn_800818BC(actor, 1);
    }
    return actor;
}
void fn_80079580(void) { // gPlayerActor_ResetAllAlive
    PlayerActor* actor = lbl_802B2900.head;
    switch (g_VsModeData[5]) {
    case 1:
    case 3:
        return;
    case 2:
        return;
    case 5:
        return;
    default:
        break;
    }
    s32 i = 0;
    s32 count = lbl_802B2900.pools[0].used + lbl_802B2900.pools[1].used;
    count += lbl_802B2900.pools[2].used;
    count += lbl_802B2900.pools[3].used;
    for (; i < count; i++) {
        if (actor->unk_004 == 5 && actor->state != 0 &&
            actor->state != 0x15 && actor->state != 0x17) {
            fn_80094D18(actor->modelResource, 1);
            fn_80094D18(actor->modelSubResource, 1);
            actor->modelAnimId0 = 1;
            actor->modelAnimId1 = 1;
            actor->state = 9;
            actor->subState = 0;
            actor->unk_367 = 1;
            actor->respawnTimer = lbl_803881C0[0];
        }
        actor = actor->nextSibling;
    }
}
PlayerActor* fn_800796A4(void* parent, s32 slot, s32 color, f32* pos, s16* angle, // gSpawnPlayerActor
                         PlayerActor* linkedActor) {
    PlayerActor* actor = fn_800797EC(parent, slot, color, pos, angle, linkedActor);
    if (g_GameState.isVersusMode == 0 && lbl_80385EB1[0] != 0 && actor->playerIndex == 0) {
        CopyStateAll(actor);
        fn_80084D5C(actor, 3, 0);
    }
    return actor;
}
static inline PlayerAuxState* CreateAuxTmp(PlayerActor* self) {
    PlayerAuxState* aux = (PlayerAuxState*)fn_8003D1D4(&lbl_802B2900, self,
                                                       OBJECT_CHILD_APPEND, OBJECT_BLOCK_SIZE);
    return aux;
}
static inline void InitAuxTmp(PlayerAuxState* aux, PlayerActor* self, f32* selfMat) {
    s32 i = 0;
    for (; i < 4; i++) {
        f32 mtx[12];
        f32 vec[3];
        fn_800134B4(aux->segmentMatrices[i], self->modelResource + 0x4F8 + i * 0x30,
                    selfMat);
        s32 idx = (s8)self->modelResource[0x3D + i];
        fn_80014340(mtx, self->modelResource + 0x4F8 + i * 0x30,
                    self->modelResource + 0x48 + idx * 0x30);
        aux->segmentAngle1[i][0] = 0;
        aux->segmentAngle1[i][1] = 0;
        aux->segmentAngle1[i][2] = 0;
        fn_800135E8(mtx, aux->segmentAngle1[i], 0, vec);
        aux->segmentPos[i][0] = vec[0];
        aux->segmentPos[i][1] = vec[1];
        aux->segmentPos[i][2] = vec[2];
        aux->segmentBasePos[i][0] = vec[0];
        aux->segmentBasePos[i][1] = vec[1];
        aux->segmentBasePos[i][2] = vec[2];
        f32 mag = vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2];
        f64 dist;
        if (lbl_80388178[0] == mag) {
            dist = lbl_80388170[0];
        } else {
            dist = (f64)mag * __frsqrte((f64)mag);
        }
        aux->segmentLength[i] = (f32)dist;
        aux->segmentAngle0[i][0] = 0;
        aux->segmentAngle0[i][1] = 0;
        aux->segmentAngle0[i][2] = 0;
        aux->segmentAngle2[i][0] = 0;
        aux->segmentAngle2[i][1] = 0;
        aux->segmentAngle2[i][2] = 0;
        aux->segmentFactors[i][0] = lbl_80388178[0];
        aux->segmentFactors[i][1] = lbl_80388178[0];
        aux->segmentFactors[i][2] = lbl_80388178[0];
    }
    aux->tailResponse = lbl_80388190[0];
}

PlayerActor* fn_800797EC(void* parent, int slot, int color, f32* pos, s16* angle, PlayerActor* linkedActor) { // gPlayerActor_Create
    PlayerActor* self = (PlayerActor*)fn_8003D1D4(&lbl_802B2900, parent, OBJECT_CHILD_APPEND, OBJECT_BLOCK_SIZE);
    if (self != 0) {
        self->typeId = PLAYER_OBJECT_TYPE_ACTOR;
        self->name = lbl_8022BE70.names[color & (PLAYER_PILOT_COUNT - 1)];
        fn_80020288(self, 5);
        fn_8002010C(self, 5, 5);
        fn_80032D40(self, slot);
        u32 idx = color * 4;
        self->damageCallback = (void*)fn_80083B94;
        self->collisionFlags = (u16)((1 << slot) | 0xC010);
        self->updateCallback = (void*)fn_8007871C;
        self->drawCallback = (void*)fn_80078594;
        self->redrawCallback = (void*)fn_80077F1C;
        self->freeCallback = (void*)fn_80078A6C;
        self->flags |= 1;
        self->resetCallback = (void*)fn_80078B9C;
        self->playerSlot = (u8)(slot & 3);
        self->playerIndex = (s8)(slot & 3);
        self->pilotIndex = (s8)color;

        self->controlType = g_GameState.settings[slot].controlType;
        self->isDualStickControls = g_GameState.settings[slot].isDualStickControls;
        self->isPilotUninverted = g_GameState.settings[slot].isPilotUninverted;
        self->handicap = g_GameState.settings[slot].handicap;

        self->modelResource = (u8*)fn_80094DE8(lbl_8022BB20.modelDataA[idx >> 2], lbl_8022BB20.modelDataB[idx >> 2]);
        if (self->modelResource != 0) {
            fn_800950A4(self->modelSubResource, self->modelResource + 0x48, lbl_8022BB20.modelDataA[idx >> 2], lbl_8022BB20.modelDataB[idx >> 2]);
        }

        if (g_GameState.isVersusMode == 0 && self->playerIndex == 0) {
            self->secondaryModelResource = (u8*)fn_80094DE8(lbl_8022BB20.modelDataA[idx >> 2], lbl_8022BB20.modelDataB[idx >> 2]);
            if (self->secondaryModelResource == 0) {
                self->secondaryModelResource = self->modelResource;
            }
        } else {
            self->secondaryModelResource = self->modelResource;
        }

        PlayerAuxState* aux = 0;
        if (lbl_803853C0[(s8)self->pilotIndex] != 0) {
            aux = CreateAuxTmp(self);
            if (aux != 0) {
                aux->typeId = PLAYER_OBJECT_TYPE_AUX;
                aux->name = lbl_80388194;
                aux->unk_004 = 0;
                aux->freeCallback = (void*)fn_80077614;
                aux->owner = self;
                if (aux != 0) {
                    f32* selfMat = self->worldMatrix;
                    InitAuxTmp(aux, self, selfMat);
                }
            }
            self->auxState = aux;
        } else {
            self->auxState = 0;
        }

        self->ammoSlotCount = 17;
        for (int i = 0; i < 17; i++) {
            self->ammo[i] = 0;
            self->initialAmmo[i] = 0;
            self->ammoTypes[i] = lbl_8022BB20.ammoTypes[i];
            self->unk_213 = 0;
        }

        fn_80084DB0(self, 0, -1);
        fn_8007A0A4(self, pos, angle);

        if (g_GameState.isVersusMode == 1) {
            switch (g_VsModeData[5]) {
            case 1:
                fn_80084DB0(self, 0, 0);
                fn_80084DB0(self, 5, -1);
                fn_800818BC(self, 1);
                break;
            case 5:
                self->hasBoosterPack = 1;

            case 2:
                fn_80084DB0(self, 0, 0);
                fn_80084DB0(self, 1, -1);
                fn_800818BC(self, 1);
                break;
            case 3:
                fn_80084DB0(self, 0, 0);
                fn_80084DB0(self, 8, -1);
                fn_800818BC(self, 1);
                break;
            case 4:
                self->hasBoosterPack = 1;
                break;
            default:
                break;
            }
        }

        fn_8001D3C0(slot, self);
        self->blinkTimer = lbl_80388178[0];
        self->isActive = 0;
        f32 param = lbl_8022BDC8[color * 3];
        fn_80032460(self, (s32)(lbl_803881D4[0] * param + lbl_8038819C[0]));

        g_GameState.players[self->playerIndex].pilotCurrentHealth = self->health;
        g_GameState.players[self->playerIndex].pilotMaxHealth = self->maxHealth;

        if (linkedActor != 0) {
            if (fn_80032A8C(self, linkedActor) == 0 && self->link != 0xFFFFFFFFu) {
                self->linkedActor = linkedActor;
                self->state = 0;
                self->subState = 0;
                if (self->model != 0) {
                    fn_8003A23C(self->model->unk_098);
                }
                self->damageFlashTimer = lbl_80388178[0];
                self->damageFlashFactor = lbl_80388178[0];
                g_GameState.players[self->playerIndex].isHiddenOnRadar = 0;
                self->variantIndex = self->previousVariantIndex;
                fn_8008D4FC(self, 0);
            }
        }

        PlayerModelState* model = (PlayerModelState*)fn_8003D1D4(&lbl_802B2900, self, OBJECT_CHILD_APPEND, OBJECT_BLOCK_SIZE);

        if (model != 0) {
            char* modelName = (char*)lbl_803881CC;
            model->typeId = PLAYER_OBJECT_TYPE_MODEL;
            model->name = modelName;
            model->unk_004 = 0;
            model->owner = self;
            fn_8005E0BC(model->modelInstance, modelName);
            fn_8003A450(model->unk_098);
            model->soundHandleA = -1;
            model->soundHandleB = -1;
            model->freeCallback = (void*)fn_80078A00;
            model->weakRef = 0;
            model->weakRefId = model->weakRef != 0 ? *model->weakRef : (u32)-1;
            model->blendFactor = lbl_803881D0[0];
            model->fadeState = (s16)((Random_Next8__Fi(0) >> 1) + 60);
            model->morphAmount = lbl_80388178[0];
            model->alpha = lbl_803881A8[0];
            for (s32 i = 0; i < 5; i++) {
                model->unk_228[i] = 0;
            }
            model->unk_233 = -1;
            model->unk_232 = 0;
            model->unk_234 = -1;
            *(Mat12*)model->worldMatrix = *(Mat12*)self->worldMatrix;
            fn_800134B4(model->baseMatrix, self->worldMatrix, lbl_8029B2F0 + self->playerIndex * 0xBC + 0x5C);
            model->scale = lbl_80388178[0];
        }
        self->model = model;
        if (self->model == 0) {
            fn_8003CE84(&lbl_802B2900, self);
            fn_8003CFD0(&lbl_802B2900, self);
            return 0;
        }
        switch ((s8)self->controlType) {
        default:
            self->mountedObject = 0;
            break;
        case 3:
            self->mountedObject = fn_80088634(self, 1);
            break;
        case 7:
            self->mountedObject = fn_80088634(self, 2);
            break;
        }
    }
    return self;
}
void fn_8007A0A4(PlayerActor* self, f32* pos, s16* angle) { // gPlayerActor_Init
    f32 vec[3];
    f32 lvec[3];
    f32 mtx[12];
    s32 i;

    self->posX = pos[0];
    self->posY = pos[1];
    self->posZ = pos[2];
    self->bodyAngleX = angle[0];
    self->bodyAngleY = angle[1];
    self->bodyAngleZ = angle[2];
    self->unk_148 = lbl_80388178[0];
    self->unk_14C = lbl_80388178[0];
    self->unk_150 = lbl_80388178[0];
    self->unk_15A = 0;
    self->unk_15C = 0;
    self->unk_15E = 0;
    self->unk_160 = lbl_80388178[0];
    self->unk_164 = lbl_80388178[0];
    self->unk_168 = lbl_80388178[0];
    self->aimOffsetX = 0;
    self->aimOffsetY = 0;
    self->aimOffsetZ = 0;
    self->unk_1EC = 0;
    self->unk_1EE = 0;
    self->unk_1F0 = 0;
    self->aimAngles[0] = angle[0];
    self->aimAngles[1] = angle[1];
    self->aimAngles[2] = angle[2];
    fn_800139B8(self->angleMatrix, angle, 4, pos);
    self->unk_1F2 = 0;
    self->unk_1F4 = 0;
    fn_8001475C(self->worldMatrix, self->angleMatrix);
    fn_80013454(vec, self->modelResource + 0x78C, self->worldMatrix);
    self->modelPosition[0] = vec[0];
    self->modelPosition[1] = vec[1];
    self->modelPosition[2] = vec[2];
    self->worldAngleX = self->bodyAngleX;
    self->worldAngleY = self->bodyAngleY;
    self->worldAngleZ = self->bodyAngleZ;
    fn_80014E84((u8*)self + 0x40, &self->bodyAngleX, 4, vec);
    self->unk_16C = -1;
    self->unk_170 = 0;
    self->unk_172 = 0;
    self->unk_174 = lbl_80388178[0];
    self->unk_178 = lbl_803881A8[0];
    self->unk_17C = lbl_80388178[0];
    self->unk_180 = pos[0];
    self->unk_184 = lbl_80388178[0];
    self->unk_188 = pos[2];
    self->unk_198 = lbl_80388178[0];
    self->unk_1D4 = self->unk_174;
    self->unk_1D8 = self->unk_178;
    self->unk_1DC = self->unk_17C;
    self->unk_1FC = 0;
    self->unk_1FD = 0;
    fn_8007FE10(self);
    self->state = 1;
    self->subState = 2;
    self->unk_367 = 0;
    self->respawnTimer = lbl_80388178[0];
    self->aimBlend = lbl_803881A0[0];
    self->unk_134 = 0;
    self->unk_135 = 0;
    self->blinkTimer = lbl_803881C8[0];
    self->isActive = 1;
    self->variantIndex = 0;
    self->previousVariantIndex = 0;
    self->isHidden = 0;
    for (i = 0; i < 17; i++) {
        s16 cur = self->ammo[i];
        s8 val = self->initialAmmo[i];
        if (cur < val || val < 0) {
            self->ammo[i] = val;
        }
    }
    self->unk_219 = 0;
    self->unk_25C = lbl_80388178[0];
    self->damageValue = 0;
    self->hasBoosterPack = 0;
    self->unk_218 = 0;
    self->unk_1F6 = 0;
    self->unk_1F8 = 0;
    fn_80094D18(self->modelResource, 33);
    fn_80094D18(self->modelSubResource, 33);
    self->modelAnimId0 = 33;
    self->modelAnimId1 = 33;
    self->unk_358 = lbl_803881A8[0];
    self->unk_35C = lbl_803881A8[0];
    self->subModelIdA = -1;
    self->subModelIdB = -1;
    self->initialAngleX = angle[0];
    self->initialAngleY = angle[1];
    self->initialAngleZ = angle[2];
    self->unk_39E = 0;
    self->previousArmState = self->armState;
    fn_8003E69C(self->playerIndex, 2, lbl_80388178[0], 6);
    self->armState = 2;
    self->aimBlend = lbl_803881A0[0];
    self->armState = 2;
    self->previousArmState = 2;
    self->isSniperScope = 0;

    Player_InitAuxState(self);

    self->linkedActor = 0;
    fn_800355EC(self->modelContext);
    self->unk_E7 = 0;
    self->unk_E8 = 0;
    self->vehicleHealth = 0;
    self->unk_3A4 = 0;
    fn_80014854((u8*)self + 0x2DC);
    self->unk_318 = lbl_80388178[0];
    self->unk_31C = lbl_80388178[0];
    self->unk_320 = lbl_80388178[0];
    self->unk_324 = 0;
    self->unk_326 = 0;
    self->unk_328 = 0;
    self->unk_2D4 = 0;
    self->unk_2D8 = (u32)-1;
    fn_80032460(self, 600);
    self->gaugeValue = 1024;
    g_GameState.players[self->playerIndex].pilotCurrentHealth = self->health;
    g_GameState.players[self->playerIndex].pilotMaxHealth = self->maxHealth;
    g_GameState.players[self->playerIndex].vehicleCurrentHealth = 0;
    g_GameState.players[self->playerIndex].vehicleMaxHealth = 0;
    self->unk_264 = lbl_80388178[0];
    self->damageFlashTimer = lbl_80388178[0];
    self->damageFlashFactor = lbl_80388178[0];
    g_GameState.players[self->playerIndex].isHiddenOnRadar = 0;
    self->unk_270 = lbl_80388178[0];
    self->vsModeValue = -1;
    self->unk_394 = 0;
    self->hasAlphaOverride = 0;
    self->alphaOverride = lbl_803881A8[0];
    self->unk_3A5 = 0;
}
}
