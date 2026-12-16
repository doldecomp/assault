#ifndef MAIN_GAME_OBJECT_H
#define MAIN_GAME_OBJECT_H

#include <dolphin/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * DOL object/actor runtime: arena allocation, object parameters and the
 * per-object callbacks.
 *
 * Filled in incrementally: only the symbols that m8 already calls are
 * declared so far.
 */

/* Generic DOL object block layout. */
#define OBJECT_ARENA_SIZE 0x80
#define OBJECT_BLOCK_SIZE 0x400
#define OBJECT_FREE_CALLBACK_OFFSET 0x28
/* CreateObject's childIndex argument: -1 appends after the last child. */
#define OBJECT_CHILD_APPEND (-1)

/*
 * DOL-owned object arena and allocator.  ObjectArena is a control block, not
 * payload storage: CreateObject walks four 0x1C-byte bucket records beginning
 * at +0xC, +0x28, +0x44 and +0x60.
 *
 * CreateObject(arena, parent, childIndex, size) takes the arena control block,
 * the object that owns the new block (NULL for a root), the child slot to
 * insert at (clamped to the parent's child count, -1 = append) and the payload
 * size.  It returns the zeroed block or 0.
 */
extern u8 ObjectArena[OBJECT_ARENA_SIZE];
u32 CreateObject(void *arena, u32 parent, s32 childIndex, u32 size);

/*
 * Object arena list helpers.
 *
 * RemoveObjectChildren unlinks each arena entry after `obj` whose depth is
 * deeper than the arena's current depth; fn_8003CFD0 removes one object and
 * reparents any surviving children.
 */
#ifdef __cplusplus
s32 RemoveObjectChildren(void *arena, void *object);
s32 fn_8003CFD0(void *arena, void *object);
#else
/* Existing C units pass either pointers or their (u32) casts, matching the
 * unprototyped DOL symbols. */
s32 RemoveObjectChildren();
s32 fn_8003CFD0();
#endif

/*
 * Stage-controller / global-object lifecycle helpers used by the main stage
 * state machine (main/unk_8000EBAC.cpp).
 */
void SetStageController(void *object);       /* register active stage controller  */
void CreateStageChildController(void *parent);       /* attach 0x38-byte child controller */
void *CreateStageAuxObject(void *parent);      /* create 0x3E0-byte child controller */
s32 ShutdownGlobalObject(s32 mode);            /* tear down global object at lbl_80385FCC */
s32 GetStageChildCount(void);                /* live child count of lbl_80385C70 controller */

/* Object life-cycle helpers around 0x8001FCF0. */
void fn_8001FCF0(void *obj);
void fn_8001FD28(void *obj);

/* Player object lookup: returns the live player object for `index`, or NULL
 * when the player slot/table is not active. */
u8 *fn_8001DB04();

/* Object type descriptor table lookup (0xA8 entries of 0x28 bytes).  Returns
 * NULL for an out-of-range id. */
u8 *fn_8001F194();

/* Initialise the object's kind byte (+0x04) and kind-specific fields. */
void fn_8002010C();

/*
 * Spawn-callback registration in the object runtime.  The object table has
 * 0x120 slots and the mission-effect table has 0x16 slots.
 */
void RegisterObjectSpawnFunction(u16 id, void *spawn);
void UnregisterObjectSpawnFunction(u16 id);
void RegisterMissionEffectSpawnFunction(u16 id, void *spawn);
void UnregisterMissionEffectSpawnFunction(u16 id);

/*
 * Player-object table helpers.  lbl_802B2B00 holds five object pointers and
 * lbl_803853A0 holds the two player objects.
 *
 * SetPlayerObjectActive / SetPlayerObjectVisible (0x8003E828 / 0x8003E878)
 * apply a bit mask over the five lbl_802B2B00 objects: the first sets or
 * clears bit 0 of each object header's +0x06 flag word, the second calls
 * fn_8003CE38(obj, enable, enable) so the whole object subtree follows.
 *
 * ResetPlayerObjects (0x80073C40) removes the children of both players, runs
 * fn_80071874 on them, reseeds GameSeedRand with (2, SceneState[0x13E])
 * and clears lbl_80385E30.
 */
void SetPlayerObjectActive(s32 mask);
void SetPlayerObjectVisible(s32 mask);
void ResetPlayerObjects(void);

/*
 * GetPlayerTransform (m8 .text 0x34918): copy the first player object's world
 * position (f32[3]) and rotation words (u32[3], +0x100..+0x108) into the two
 * output arrays.  When the player object (DOL .bss lbl_80386450) is not live,
 * the position is filled with lbl_11_rodata_1488 (0.0f) and the rotation with
 * zeros.
 *
 * The body ignores the third argument, but both retail callers materialise a
 * value in r5 for it (StartMissionStage passes SceneState, the scene
 * manager BattleState), so the parameter stays in the prototype as an untyped
 * context pointer.
 */
void GetPlayerTransform(f32 *pos, u32 *rot, void *unused);

#ifdef __cplusplus
}
#endif

#endif // MAIN_GAME_OBJECT_H
