#ifndef M8_SCENE_H
#define M8_SCENE_H

#include <dolphin/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Shared mission/scene state.
 *
 * SceneState is the DOL-owned 0x1AC-byte state block used by the scene
 * manager.  Only the offsets already identified by ported m8 code are named.
 */
enum SceneStateOffset {
    SCENE_STATE_SIZE = 0x1AC,
    SCENE_STAGE_ID_OFFSET = 0x13C,
    /* Game mode byte (0 = normal mission; other values select versus/special
     * mission variants).  See globals/GameState.h, which names the same byte
     * isVersusMode. */
    SCENE_GAME_MODE_OFFSET = 0x13E,
    SCENE_STAGE_PHASE_OFFSET = 0x142,

    /* Stage-completion watch slot.  +0x00 holds a GameObjectHeader pointer
     * whose +0x00 link word must match +0x04 for the object to count as the
     * live stage object (arena links are reused, so the pair is a
     * stale-pointer guard).  UpdateSceneManager treats a missing/mismatched
     * object as "stage over" and calls RequestStageEnd.  Retail never
     * populates the pair: the m10 stage initialiser (fn_13_CF0) clears both
     * words, so the guard always falls through in the shipped build. */
    SCENE_WATCH_OBJECT_OFFSET = 0x00,
    SCENE_WATCH_LINK_OFFSET = 0x04,

    /* Scene-state fields reset/read by InitSceneManager. */
    /* Player-1 rumble option byte.  It is passed as the flag to
     * SetMotorCueEnabled, which stores (flag == 1) into the enable byte of
     * motor cue slot 0 in MotorCueSlots (DOL .bss 0x802DD4C0); when it is 0
     * rumble is off for that player.  SceneState[0x124..0x127] are four
     * independent option bytes (the neighbouring 0x124/0x121/0x126 bytes are
     * copied into spawned actors by fn_800797EC and 0x127 is set to 3 by the
     * mission-actor spawner fn_8007919C).  No writer for this byte exists in
     * the shipped DOL text or in m8, so the slot starts out disabled. */
    SCENE_SLOT0_ENABLE_OFFSET = 0x125,

    /* ---------------------------------------------------------------------
     * Per-player scene records.
     *
     * The first 0x120 bytes of SceneState are four 0x48-byte player
     * records (fn_8001D3C0 initialises index 0..3 with `index * 0x48`;
     * fn_80077328 and fn_8003488C walk the same array).  The offsets below
     * are relative to the first record, which is the one
     * UpdateSceneManager uses.
     *
     *   0x15  remaining lives / credits, mirrored from the signed
     *         BattleState[0] by the m10 stage initialiser fn_13_CF0, by the
     *         round roll-over fn_8001E508 and by UpdateSceneManager itself
     *         after it advances the round.  SpawnTimedSpawnObject compares it
     *         against a per-spawn threshold to scale its output, so it is the
     *         live player count.
     *   0x18  current hit points of the object tracked by the record, copied
     *         from object +0xDE by the HUD sync fn_80077328.
     *   0x1C  energy / ammo of the tracked object, copied from object +0xEA
     *         by the same sync (fn_8002C19C treats object +0xEA as the shot
     *         meter).
     * --------------------------------------------------------------------- */
    SCENE_PLAYER_LIVES_OFFSET = 0x15,
    SCENE_RECORD_HP_OFFSET = 0x18,
    SCENE_RECORD_AMMO_OFFSET = 0x1C,

    /* Four per-player actor variants (0x143..0x146), filled from the round
     * table (+0xB of each entry) by AdvanceMissionRound.  UpdateSceneManager
     * passes record 0's byte as the third SpawnPlayerActor argument. */
    SCENE_PLAYER_ACTOR_VARIANT_OFFSET = 0x143,

    /* Pause/exit word at 0x148 (see enum SceneFlag for its bits). */
    SCENE_FLAGS_OFFSET = 0x148,
    /* Stage-completion word at 0x14A (the upper half of the 0x148 word pair);
     * see enum SceneFlag for its bits. */
    SCENE_STAGE_FLAGS_OFFSET = 0x14A,
    /* Stage finished/exit-requested byte.  The stage-complete path sets it to
     * 1, after which UpdateSceneManager switches the stage phase to 7 and
     * returns.  Cleared by the stage reset (ResetStageState) and the full
     * scene reset (UpdateStageDirector). */
    SCENE_STAGE_END_FLAG_OFFSET = 0x14C,
    /* Elapsed stage time / countdown pair, advanced by FrameDeltaTime each
     * frame while the stage phase is 5 and clamped by the ZeroFloat /
     * MaxStageTime constants. */
    SCENE_STAGE_TIME_OFFSET = 0x160,
    SCENE_STAGE_TIME_REMAIN_OFFSET = 0x164,
    /* Frame counter incremented by UpdateSceneManager while the scene is
     * not pausing and reset when a stage starts. */
    SCENE_MISSION_COUNTER_OFFSET = 0x15C,
    /* First of three 32-bit stage-flag words (0x16C/0x170/0x174).  The stage
     * reset ResetStageState clears all three (0xC bytes at 0x16C); the
     * scene manager only needs to clear word 0 at startup.
     * The top byte (0x16F) carries the "stage is ending" bit (see
     * SCENE_STAGE_ENDING_FLAG); fn_8001D024 and fn_8001D1FC raise it on
     * the stage-end paths and UpdateSceneManager waits for it before
     * running the result countdown. */
    SCENE_STAGE_FLAG_WORD0_OFFSET = 0x16C,
    SCENE_STAGE_ENDING_OFFSET = 0x16F,

    /* Player survival override.  When it is non-zero the weapon update
     * fn_8002C19C clamps the player's hit points to 1 instead of 0, so the
     * player cannot be killed.  SetupStageFromTable sets it for stages whose per-stage
     * spawn mode is 0 (except stage 0x14), and UpdateSceneManager forces it
     * for stages 9 and 10. */
    SCENE_PLAYER_NO_DEATH_OFFSET = 0x154,

    /* Mission parent-object pointer.  Cleared at scene-manager init and by
     * the full scene reset fn_8001D904; CreateStageTimerObjects uses it as
     * the CreateObject parent once the stage phase reaches 5. */
    SCENE_MISSION_PARENT_OFFSET = 0x178,

    /* Object-pointer slots in SceneState filled by the stage setup
     * (StartMissionStage) and cleared by the ResetMissionVar* destroy
     * callbacks.
     *
     *   0x17C  0x38-byte object created by StartMissionStage (destroy =
     *          ResetMissionVar17C)
     *   0x180  mission object handed to fn_80057378/fn_801272AC/
     *          SpawnM4BossController
     *   0x184  0x400-byte mission object container, update =
     *          TryDespawnSceneObject, destroy = ResetMissionVar184
     *   0x188  mission stage object (destroy = ResetMissionVar188), also kept
     *          at SceneManagerObj.stageObject
     *   0x18C  mission object slots cleared by the full scene reset
     *   0x190
     */
    SCENE_MISSION_OBJ_17C_OFFSET = 0x17C,
    SCENE_MISSION_FLAGS_OFFSET = 0x180,
    SCENE_MISSION_OBJ_184_OFFSET = 0x184,
    SCENE_MISSION_OBJ_188_OFFSET = 0x188,
    SCENE_STAGE_OBJECT_OFFSET = SCENE_MISSION_OBJ_188_OFFSET,
    SCENE_MISSION_OBJ_18C_OFFSET = 0x18C,
    SCENE_MISSION_OBJ_190_OFFSET = 0x190,
};

/* Bit masks for the SceneState flag words.
 *
 * SCENE_FLAG_PAUSED lives in the 0x148 word: bit 0 pauses the scene
 * (UpdateSceneManager returns early, SceneManagerDraw passes the bit on
 * to fn_8003CB48).
 * SCENE_FLAG_STAGE_DONE lives in the 0x14A word: bit 0x400 is raised on the
 * stage-complete / round-finish path; fn_8001D024 additionally raises bits
 * 0x4 and 0x8 there.
 * SCENE_STAGE_ENDING_FLAG lives in the byte at 0x16F (top byte of stage-flag
 * word 0); bit 1 is raised by fn_8001D024/fn_8001D1FC on the stage-end paths.
 */
enum SceneFlag {
    SCENE_FLAG_PAUSED = 0x0001,
    SCENE_FLAG_STAGE_DONE = 0x0400,
    SCENE_STAGE_ENDING_FLAG = 0x0002,
};

/* Button mask passed to GetPlayerPressingButton when the scene manager
 * creates the stage timer objects: 0x1000 is the GameCube START button
 * (PAD_BUTTON_START). */
enum SceneButtonMask {
    SCENE_TIMER_PROMPT_BUTTON = 0x1000,
};

/*
 * DOL game-object header, 0x20 bytes, zeroed by CreateObject.
 *
 * Every arena block starts with this header followed by the type's own data.
 * Destroy code walks the parent/prevSibling/nextSibling links and calls the
 * callbacks that the type installs at +0x20../+0x2C:
 *
 *   +0x20 update   called by the object-tree pass (fn_8003CC58/fn_8003CB48)
 *                  unless flag 0x10000 is set or the pass is paused
 *   +0x24 draw     called unconditionally after the update callback; the m8
 *                  scene manager is the type that installs a function here
 *                  (InitCutsceneObject explicitly clears the slot)
 *   +0x28 destroy  called by fn_8003CFD0 before the block is released
 *   +0x2C redraw   called by fn_8003CC58 for live objects only; every
 *                  ObjectH-family type installs its Draw* function here
 */
typedef struct GameObjectHeader {
    u32 link;                              /* +0x00 arena list link/id       */
    u8 unk04;                              /* +0x04                          */
    u8 unk05;                              /* +0x05                          */
    u16 flags;                             /* +0x06 bit0 alive, 0x10000 skip
                                            * update, 0x20000 recurse       */
    u16 childCount;                        /* +0x08 live children            */
    u8 unk0A[2];                           /* +0x0A                          */
    u8 arenaIndex;                         /* +0x0C bucket record index      */
    u8 depth;                              /* +0x0D nesting depth            */
    u8 unk0E[2];                           /* +0x0E                          */
    struct GameObjectHeader *parent;       /* +0x10                          */
    struct GameObjectHeader *prevSibling;  /* +0x14                          */
    struct GameObjectHeader *nextSibling;  /* +0x18                          */
    void *descriptor;                      /* +0x1C class descriptor table   */
} GameObjectHeader;

/* Kept for the scene despawn code, which only needs the header count. */
typedef GameObjectHeader SceneObjectHeader;

/**
 * Scene manager object, 0x44 bytes.  InitSceneManager allocates it as a
 * child of the m8 module object and installs the three callbacks at
 * +0x20/+0x24/+0x28.
 *
 * state walks 0 -> 1 -> 2 and is driven by UpdateSceneManager:
 *   0 the stage has not been started yet (calls StartMissionStage)
 *   1 waiting for SceneState[SCENE_STAGE_PHASE_OFFSET] to reach 3
 *   2 the stage is running, `step` selects the sub-step
 * `step` is reset whenever `state` changes.
 */
typedef struct SceneManagerObj {
    GameObjectHeader header;               /* +0x00 object header            */
    void (*update)(struct SceneManagerObj *self);  /* +0x20 UpdateSceneManager  */
    void (*draw)(struct SceneManagerObj *self);    /* +0x24 SceneManagerDraw    */
    void (*destroy)(struct SceneManagerObj *self); /* +0x28 SceneManagerDestroy */
    u32 unk2C;                             /* +0x2C unused                   */
    u32 unk30;                             /* +0x30 unused                   */
    u32 state;                             /* +0x34 stage state              */
    u32 step;                              /* +0x38 stage sub-step           */
    u32 unk3C;                             /* +0x3C unused                   */
    struct GameObjectHeader *stageObject;  /* +0x40 same as
                                            * SceneState[0x188]; the tree
                                            * this manager updates, draws and
                                            * destroys                      */
} SceneManagerObj;

/*
 * 0x20-byte per-stage despawn mask.  It is copied as words and then indexed
 * as signed bytes by the current stage id.
 */
typedef struct {
    u32 words[8];
} SceneDespawnMask;

/*
 * Externs.
 *
 * SceneState:        DOL .bss 0x802A2B60, 0x1AC bytes.
 * SceneDespawnFlags: m8 .rodata +0x328, 8 words of per-stage despawn flags
 *                       (see TryDespawnSceneObject).
 * SceneStageActive:  m8 auto_05 .bss +0x0, 8 bytes (word 0 used).  "The
 *                       mission stage is live".  InitSceneManager clears
 *                       it; UpdateSceneManager sets it when a stage is
 *                       (re)started and on every frame where the stage phase
 *                       is 5, and clears it as soon as the phase leaves 5.
 *                       The only reader is UpdateSceneManager, where it
 *                       gates the one-shot creation of the stage timer
 *                       objects (CreateStageTimerObjects) once no mission
 *                       object is left in the 0x60-slot table lbl_8029E2C0.
 */
extern u8 SceneState[SCENE_STATE_SIZE];
extern u32 SceneDespawnFlags[8];
extern u32 SceneStageActive[];

/* DOL battle/mission state block at 0x802A2D20 (0xDC bytes), shared by the
 * scene manager and the battle code.  Field layout is recorded in the
 * symbol database under BattleState; the fields UpdateSceneManager touches
 * are named here.
 *
 *   0xA8  stage-end request.  RequestStageEnd (0x8001D100) and the alternate
 *         end path fn_8001D024 set it to 1 when the stage is cleared; the
 *         result initialiser fn_8001D1FC clears it again.  UpdateSceneManager
 *         takes the result path only when it is set.
 *   0xB4  f32 countdown to the result screen.  RequestStageEnd stores the
 *         caller's delay, fn_8001D024 the caller's delay, fn_8001D1FC a
 *         per-stage duration.  UpdateSceneManager decrements it by
 *         FrameDeltaTime and clamps it at 0.
 *   0xB8  result data ready.  fn_8001DD64 builds the display snapshot and sets
 *         it to 1; UpdateEffectSpawner skips effect spawning while it is set.
 *         UpdateSceneManager clears it when a new stage starts. */
enum BattleStateOffset {
    BATTLE_STAGE_END_PENDING_OFFSET = 0xA8,
    BATTLE_STAGE_END_DELAY_OFFSET = 0xB4,
    BATTLE_RESULT_READY_OFFSET = 0xB8,
};
extern u8 BattleState[];

/* DOL per-stage parameter table at 0x80223560: 0x3B entries of 0x14 bytes,
 * indexed stageId * 0x14.  The +0x06 flag byte selects the spawn mode used by
 * SpawnStageWeaponObject (bit 2 -> mode 1, bit 1 -> mode 3). */
extern u8 StageInfoTable[];

/*
 * Scene-state DOL entry points, named while matching UpdateSceneManager.
 * Addresses are DOL .text; the symbol database holds the full evidence.
 *
 *   0x8001DCD4  UpdateMissionTimers          advance stage elapsed/countdown
 *   0x8001D398  SetScenePhase             write phase + phase flag bits
 *   0x8001AF34  CountActiveMissionObjects    count lbl_8029E2C0 entries
 *   0x80059138  GetPlayerPressingButton      first player holding the mask
 *   0x80057E9C  CreateStageTimerObjects      spawn the five timer/HUD objects
 *   0x8001D4F8  ResetStageState              full per-stage reset
 *   0x8001D100  RequestStageEnd              enter phase 6 with a delay
 *   0x8001E04C  AdvanceMissionRound          round counter/timer rollover
 *   0x8001D458  ResetPlayerRecord            clear one 0x48-byte player record
 *   0x8003AB80  SpawnStageWeaponObject       spawn by per-stage spawn mode
 *   0x800796A4  SpawnPlayerActor             create the player actor
 *   0x80073C40  ResetPlayerObjects           clear/reinit both player objects
 *   0x8007323C  SetupPlayerForStage          per-player stage setup
 *   0x80096ECC  AdvanceBossPhase             boss-present phase step
 *   0x8008FD50  SetMissionResultScreen       set mission-result HUD ids
 *   0x800A9C40  SetSessionResultId           store the pending session result
 *   0x800B4028  ResetBattleDisplay           reset/update the battle display
 *   0x8010C758  ResetScreenFlash             reset the screen-flash overlay
 *   0x80114454  ResetStageFade               reset the stage-fade overlay
 *   0x801143CC  BeginStageFadeIn             start fade in (mode 2)
 *   0x8011442C  IsStageFadeInRunning         fade-in mode test
 *   0x80114188  BeginStageFadeOut            start fade out (mode 3, per-stage
 *                                            duration)
 *   0x80114404  IsStageFadeOutRunning        fade-out mode test
 *   0x80042068  AttachWeaponTrailA           weapon-trail mode 1
 *   0x80042DE4  AttachWeaponTrailB           weapon-trail mode 3
 *   0x80040EFC  AttachWeaponTrailDefault     default weapon trail
 */
void UpdateMissionTimers(void);
s32 SetScenePhase(s32 phase);
s32 CountActiveMissionObjects(void);
s32 GetPlayerPressingButton(s32 mask);
void CreateStageTimerObjects(void);
void ResetStageState(void);
s32 RequestStageEnd(f32 delay);
void AdvanceMissionRound(void);
void ResetPlayerRecord(s32 index);
s32 SpawnStageWeaponObject(void *pos, void *angle, s32 mode);
s32 SpawnPlayerActor(s32 a0, s32 a1, s32 a2, void *pos, void *angle, s32 obj);
void ResetPlayerObjects(void);
void SetupPlayerForStage(s32 playerIndex);
void AdvanceBossPhase(void);
void SetMissionResultScreen(s32 id, s32 value);
void SetSessionResultId(s32 id);
void ResetBattleDisplay(void);
void ResetScreenFlash(void);
void ResetStageFade(void);
void BeginStageFadeIn(void);
s32 IsStageFadeInRunning(void);
void BeginStageFadeOut(void);
s32 IsStageFadeOutRunning(void);
/* Weapon-trail wrappers.  A takes a fourth mask/flag argument (r5); B and the
 * default variant take only (id, owner, value) - the r5 copy of ZeroFloat in
 * the target's B call is a constant-load temp, not an argument. */
void AttachWeaponTrailA(s32, s32, s32, f32);
void AttachWeaponTrailB(s32, s32, f32);
void AttachWeaponTrailDefault(s32, s32, f32);

/*
 * Timed mission-actor waypoint callbacks.  SpawnMissionActorTimed installs two
 * of these per prop-spawn descriptor (lbl_11_data_28) at actor+0x190 and
 * actor+0x194.  UpdateMissionActor calls them with the actor's target vector
 * (actor+0x120) whenever it advances to the next waypoint, so each callback
 * reloads that vector with the next target point.
 *
 * The B/C/D/E variants match the SetRandomSpawnPositionB..E entries they ship
 * next to in the spawn table; B is the only one that picks its point at
 * random.
 */
void SetTargetPositionB(f32 *target);
void SetTargetPositionC(f32 *target);
void SetTargetPositionD(f32 *target);
void SetTargetPositionE(f32 *target);

/*
 * Damage callback installed at object+0xC4 by SpawnObjectFromTableEntry for
 * breakable scene props.  A hit with a non-zero damage kind is ignored (the
 * prop only reacts to the default kind); otherwise the hit is forwarded to
 * the linked boss/state object cached at self+0x220 as long as its id word
 * still matches self+0x224, and then the common damage handler runs.
 */
u32 ForwardDamageToLinkedObject(void *self, const void *hit, u32 damage);

void TryDespawnSceneObject(SceneObjectHeader *obj);

void InitSceneManager(u32 module);
void UpdateSceneManager(SceneManagerObj *self);

/* 0x0D50: build the mission stage for the current stage id.  Called once when
 * the scene manager enters state 0; fills the mission object slots at
 * SceneState 0x17C..0x190 and hands the stage object to the manager. */
void StartMissionStage(SceneManagerObj *self);

/* 0x31198: reset the mission spawn-node tables.  Clears the 8 x 0x18 node
 * records and their 0x40-slot sub-arrays of the stage context
 * (lbl_80386450), drops the child objects of the mission containers, clears
 * the battle counters and re-runs SetupM4BossGroup.  Returns 0, or -1 when
 * the stage context is not live or SceneState 0x13D/0x13F is set.
 *
 * `arg` is unused by the body (r3 is overwritten before its first read);
 * UpdateSceneManager passes 0 and the retail caller still emits the
 * constant load, so the parameter must stay in the prototype. */
s32 ResetSpawnNodeTable(s32 arg);
void SceneManagerDraw(SceneManagerObj *self);
void SceneManagerDestroy(SceneManagerObj *self);


/*
 * Stage/session state helpers called by the main stage controller
 * (main/unk_8000EBAC.cpp) and the scene manager.
 */
void PrepareStageResult(void);
void FinalizeStageResult(void);
void ResetStageResult(void);
/* Copy `stage` (clamped 0..0x3B) into SceneState+0x13C and reload the stage
 * fields from StageInfoTable. */
void SetupStageFromTable(s32 stage);
/* Reset the SceneState stage slots and related tables. */
void ResetScenePlayers(void);
/* Return StageInfoTable[stage].byte0 with the same 0..0x3B clamp. */
s32 GetStageEntryByte0(s32 stage);

/* Create the 0x400-byte mission object for `stageId`.  `variant` selects the
 * mission setup; when `allowPrev` is 0 and the stage's table entry has no
 * mission object, recurse with stageId-1.  Returns NULL if stageId is out of
 * range or allocation fails. */
void *CreateStageMissionObject(void *parent, s32 stageId, s32 variant, s32 allowPrev);

/* Create the 0x400-byte mission object for the alternate mission path. */
void *CreateStageAlternateObject(void *parent);

/* Reset per-mission fields on the object behind lbl_80386118. */
void ResetMissionRuntime(void);

/* Clear per-object flags in the lbl_80386118 structure. */
void ClearMissionObjectFlags(void);

/* Clear the 36 flag bytes in the lbl_8024923C table. */
void ClearStageSpawnFlags(void);

#ifdef __cplusplus
}
#endif

#endif // M8_SCENE_H
