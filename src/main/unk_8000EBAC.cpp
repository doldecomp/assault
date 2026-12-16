#include <dolphin/types.h>
#include <string.h>
#include "m8/m8_scene.h"
#include "main/game_object.h"
#include "main/game_render.h"
#include "main/game_script.h"
#include "main/game_state.h"
#include "main/game_subsystem.h"

// I haven't wrote any of these comments aside from the one you're reading right now.
// I literally just let the agent rip on this one
// Well, all of this used to match. Before I made this wip branch lol I'll fix it later and then squash the commit


/*
 * Stage/mission controller object (0x98 bytes, allocated by CreateStageController and
 * UpdateStageDirector).  The first 0x20 bytes are the common DOL GameObjectHeader
 * (see include/m8/m8_scene.h); the rest is the stage-director payload.
 *
 * Notes on the less obvious fields:
 *   +0x08  CreateObject increments this for each live child and the director
 *          waits in most states while it is non-zero.
 *   +0x20  update callback: UpdateStageDirector / UpdateLogoOverlay.
 *   +0x24  draw callback (unused by this type; called unconditionally after
 *          update by the object-tree pass).
 *   +0x28  destroy callback: DestroyStageDirector / DestroyLogoOverlay.
 *   +0x2C  redraw callback: DrawLogoOverlay (draws the logo/overlay effects).
 *   +0x34  state-machine state (0..0x24).
 *   +0x40  mode passed to spawned mission scripts (0x1E default, 0xB/0xD
 *          result routes, 1/2 round variants).
 *   +0x5A  playable stage id from the stage table, used to index
 *          StageInfoTable and passed to CreateStageMissionObject.
 *   +0x5B  set when the mission script child finishes normally; chooses the
 *          next-stage script rather than SetScenePhase(1) in state 14.
 *   +0x60  countdown duration; +0x64 remaining countdown (step_timer).
 *   +0x68  fade/progress 0..1 used as a draw argument.
 *   +0x6C  sine phase accumulator; +0x70 abs(sin(phase)) pulse value.
 *   +0x78  saved header link word of spawnedObject (+0x80), used as a
 *          stale-pointer guard after the 0x400-byte mission object is freed.
 *   +0x7C  script/VM pointer returned by CreateScriptVM, loaded with
 *          "sim:ns_logos.nut" and stepped by SetScriptFade in UpdateLogoOverlay.
 *   +0x80  0x400-byte mission object returned by CreateStageMissionObject/CreateStageAlternateObject.
 *   +0x88  0x94-byte script object returned by CreateScriptObject; its +0x54 signed
 *          byte counts down to 0 once the script has finished loading.
 *   +0x94  one-shot session-result/ending guard.
 */
struct Obj {
    /* GameObjectHeader (0x00..0x1F). */
    u32 link;                         /* +0x00 arena list link/id */
    u8 unk04;                         /* +0x04 */
    u8 unk05;                         /* +0x05 */
    u16 flags;                        /* +0x06 bit0 alive, 0x10000 skip update, 0x20000 recurse */
    u16 childCount;                   /* +0x08 live children */
    u8 unk0a[2];                      /* +0x0A */
    u8 arenaIndex;                    /* +0x0C arena bucket index */
    u8 depth;                         /* +0x0D nesting depth */
    u8 unk0e[2];                      /* +0x0E (classId in ObjectH family) */
    Obj *parent;                      /* +0x10 parent object */
    Obj *prevSibling;                 /* +0x14 previous sibling */
    Obj *nextSibling;                 /* +0x18 next sibling */
    void *descriptor;                 /* +0x1C class descriptor */
    /* Per-object callbacks. */
    void (*onUpdate)();               /* +0x20 */
    void (*onDraw)();                 /* +0x24 */
    void (*onDestroy)();              /* +0x28 */
    void (*onRedraw)();               /* +0x2C */
    u32 unk30;                        /* +0x30 */
    s32 state;                        /* +0x34 mission state */
    u32 unk38;                        /* +0x38 */
    u32 unk3c;                        /* +0x3C */
    s32 mode;                         /* +0x40 stage/mode parameter */
    u8 unk44[0x14];                   /* +0x44..0x57 */
    u8 unk58;                         /* +0x58 cleared in state 6 */
    u8 unk59;                         /* +0x59 */
    s8 stageId;                       /* +0x5A current playable stage id */
    s8 missionComplete;               /* +0x5B mission script finished normally */
    u8 unk5c[4];                      /* +0x5C..0x5F */
    f32 timerDuration;                /* +0x60 countdown duration */
    f32 timer;                        /* +0x64 countdown remaining */
    f32 fade;                         /* +0x68 0..1 effect fade/progress */
    f32 pulsePhase;                   /* +0x6C pulse angle accumulator */
    f32 pulse;                        /* +0x70 abs(sin(pulsePhase)) */
    u8 unk74[4];                      /* +0x74..0x77 */
    void *spawnedLink;                /* +0x78 saved spawnedObject->link */
    void *script;                     /* +0x7C logo script/VM state */
    void *spawnedObject;              /* +0x80 0x400-byte mission object */
    u8 unk84[4];                      /* +0x84..0x87 */
    void *scriptObject;               /* +0x88 0x94-byte script object */
    u8 unk8c[8];                      /* +0x8C..0x93 */
    s32 resultTriggered;              /* +0x94 one-shot result/ending guard */
};

/* 0x94-byte script object created by CreateScriptObject. */
struct ScriptObj {
    u8 pad00[0x54];
    s8 scriptState;                   /* +0x54 signed load/lifetime counter */
};

extern "C" {


void UpdateStageDirector(Obj *self);
void DestroyStageDirector(void);
void DestroyLogoOverlay(void);
void DrawLogoOverlay(Obj *self);
void UpdateLogoOverlay(Obj *self);


extern const u8 lbl_80200B40[0x70] = {
    0x73, 0x69, 0x6D, 0x3A, 0x6D, 0x34, 0x2E, 0x72, 0x65, 0x6C, 0x00, 0x00, 0x73, 0x69, 0x6D, 0x3A,
    0x6D, 0x32, 0x2E, 0x72, 0x65, 0x6C, 0x00, 0x00, 0x73, 0x69, 0x6D, 0x3A, 0x6D, 0x35, 0x2E, 0x72,
    0x65, 0x6C, 0x00, 0x00, 0x73, 0x69, 0x6D, 0x3A, 0x6D, 0x38, 0x2E, 0x72, 0x65, 0x6C, 0x00, 0x00,
    0x73, 0x69, 0x6D, 0x3A, 0x6D, 0x39, 0x2E, 0x72, 0x65, 0x6C, 0x00, 0x00, 0x73, 0x69, 0x6D, 0x3A,
    0x6D, 0x31, 0x30, 0x2E, 0x72, 0x65, 0x6C, 0x00, 0x73, 0x69, 0x6D, 0x3A, 0x6D, 0x30, 0x2E, 0x72,
    0x65, 0x6C, 0x00, 0x00, 0x73, 0x69, 0x6D, 0x3A, 0x6D, 0x62, 0x30, 0x32, 0x2E, 0x72, 0x65, 0x6C,
    0x00, 0x00, 0x00, 0x00, 0x73, 0x69, 0x6D, 0x3A, 0x6D, 0x33, 0x2E, 0x72, 0x65, 0x6C, 0x00, 0x00,
};

extern const u8 lbl_80200BB0[0x50] = {
    0x73, 0x69, 0x6D, 0x3A, 0x6E, 0x73, 0x5F, 0x6C, 0x6F, 0x67, 0x6F, 0x73, 0x2E, 0x6E, 0x75, 0x74,
    0x00, 0x00, 0x00, 0x00, 0x82, 0x50, 0x83, 0x58, 0x83, 0x65, 0x83, 0x42, 0x83, 0x62, 0x83, 0x4E,
    0x00, 0x00, 0x00, 0x00, 0x82, 0x51, 0x83, 0x58, 0x83, 0x65, 0x83, 0x42, 0x83, 0x62, 0x83, 0x4E,
    0x00, 0x00, 0x00, 0x00, 0x83, 0x41, 0x83, 0x4E, 0x83, 0x5A, 0x83, 0x8B, 0x00, 0x00, 0x00, 0x00,
    0x82, 0xB1, 0x82, 0xCE, 0x82, 0xC1, 0x82, 0xAD, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

u8 lbl_8021CF38[0x134] = {
    0x00, 0x02, 0x00, 0x00, 0x00, 0x01, 0x00, 0x01, 0x02, 0x00, 0x01, 0x02, 0x03, 0x00, 0x01, 0x02,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x04, 0x00, 0x01, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x04, 0x05, 0x01, 0x00, 0x03, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x06, 0x00, 0x00,
    0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x06, 0x07, 0x00, 0x00, 0x09, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x07, 0x08, 0x00, 0x01, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x09, 0x01,
    0x00, 0x0B, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x09, 0x0A, 0x00, 0x01, 0x0D, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x01, 0x0A, 0x0B, 0x01, 0x00, 0x0E, 0x0F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0B, 0x0C,
    0x00, 0x01, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x0C, 0x0D, 0x00, 0x01, 0x11, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x0D, 0x0E, 0x00, 0x01, 0x12, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0E,
    0x0F, 0x01, 0x00, 0x13, 0x15, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0x12, 0x00, 0x01, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x12, 0x13, 0x01, 0x00, 0x16, 0x17, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x13, 0x14, 0x01, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x01, 0x14, 0x15, 0x00, 0x01, 0x18,
    0x00, 0x00, 0x04, 0x00, 0x00, 0x01, 0x15, 0x16, 0x00, 0x01, 0x19, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x16, 0x18, 0x01, 0x00, 0x1A, 0x1C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x19, 0x00, 0x01,
    0x1D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x19, 0x1A, 0x00, 0x01, 0x1E, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x1A, 0x1B, 0x01, 0x00, 0x1F, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1B, 0x1C, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x01, 0x1C, 0x1D, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x1D, 0x1E, 0x00, 0x01, 0x22, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x1E, 0x1F,
    0x00, 0x01, 0x23, 0x24, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F, 0xFF, 0x02, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x07, 0x00,
};

u8 lbl_8021D06C[0x70] = {
    0x07, 0x07, 0x07, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x04, 0x04,
    0x04, 0x04, 0x04, 0x01, 0x01, 0x07, 0x07, 0x07, 0x00, 0x00, 0x00, 0x00, 0x07, 0x07, 0x07, 0x00,
    0x00, 0x00, 0x00, 0x07, 0x07, 0x07, 0x00, 0x00, 0x00, 0x00, 0x04, 0x04, 0x04, 0x04, 0x04, 0x00,
    0x00, 0x07, 0x07, 0x07, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x07,
    0x07, 0x07, 0x00, 0x00, 0x00, 0x00, 0x04, 0x04, 0x04, 0x04, 0x04, 0x01, 0x01, 0x07, 0x07, 0x07,
    0x01, 0x01, 0x01, 0x01, 0x07, 0x07, 0x07, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x06, 0x06, 0x06, 0x00, 0x00, 0x00, 0x00, 0x07, 0x07, 0x07, 0x00, 0x00, 0x00, 0x00,
};

u8 lbl_802991A0[0x410];
u8 lbl_802995B0[0x30];
u8 lbl_802995E0[0x138];
Obj *lbl_80385B98;
Obj *lbl_80385B9C;

static inline const s8 *lookup_stage(s32 id) {
    int i = 0;
    const s8 *p = (const s8 *)lbl_8021CF38;
    for (; i < 28; i++, p += 11) {
        if (id == p[0]) return p;
    }
    return (const s8 *)lbl_8021CF38;
}

static inline void cleanup_child(Obj *self) {
    Obj *parent = self->parent;
    if (parent->scriptObject != 0) {
        RemoveObjectChildren(ObjectArena, parent->scriptObject);
        fn_8003CFD0(ObjectArena, parent->scriptObject);
        parent->scriptObject = 0;
    }
}

static inline void shutdown_systems(void) {
    fn_80107464();
    fn_80109004();
    fn_8010E7D8();
    fn_801050A4();
    fn_80114CD8();
    fn_801274A4();
    fn_8005760C();
    fn_80044770();
    fn_800714F8();
    fn_800956EC();
    fn_80127190();
}

static inline s32 step_timer(Obj *self) {
    return (self->timer -= lbl_80385B00) < 0.0f
               ? (self->timer = 0.0f, 1)
               : 0;
}

void CreateStageController(Obj *obj) {
    obj = (Obj *)CreateObject(ObjectArena, (u32)obj, -1, 0x98);
    if (obj != 0) {
        lbl_80385B9C = obj;
        SetStageController(obj);
        CreateStageChildController(obj);
        Obj *child = (Obj *)CreateObject(ObjectArena, (u32)obj, -1, 0x98);
        if (child != 0) {
            child->onUpdate = (void (*)())UpdateStageDirector;
            child->onDestroy = (void (*)())DestroyStageDirector;
            child->mode = 0;
            lbl_80386148 = 1;
            lbl_80385B98 = child;
            child->state = 0x23;
        }
        CreateStageAuxObject(obj);
        lbl_802995E0[1] = 0;
    }
}

void DestroyStageDirector(void) {
    fn_80107464();
    fn_80109004();
    fn_8010E7D8();
    fn_801050A4();
    fn_80114CD8();
    fn_801274A4();
    fn_8005760C();
    fn_80044770();
    fn_800714F8();
    fn_800956EC();
    fn_80127190();
    ShutdownGlobalObject(0x1e);
    lbl_80385B98 = 0;
}

void UpdateStageDirector(Obj *self) {
    const u8 *c = (const u8 *)lbl_80200B40;
    const u8 *d = (const u8 *)lbl_80200B40;
    s32 local;
    s32 args[2];

    switch (self->state) {
    case 35: {
        fn_800956EC();
        lbl_80386148 = 0;
        Obj *obj = (Obj *)CreateObject(ObjectArena, (u32)self, -1, 0x98);
        if (obj != 0) {
            obj->onUpdate = (void (*)())UpdateLogoOverlay;
            obj->onRedraw = (void (*)())DrawLogoOverlay;
            obj->onDestroy = (void (*)())DestroyLogoOverlay;
            obj->flags |= 1;
            *(f32 *)(lbl_802991A0 + 8) = 0.0f;
            *(f32 *)(lbl_802991A0 + 4) = 0.0f;
            *(f32 *)(lbl_802991A0 + 0) = 0.0f;
        }
        self->state = 0x24;
        break;
    }
    case 36:
        if (self->childCount != 0) break;
        *(f32 *)(lbl_802991A0 + 8) = 0.0f;
        *(f32 *)(lbl_802991A0 + 4) = 0.0f;
        *(f32 *)(lbl_802991A0 + 0) = 0.0f;
        self->state = 3;
        break;    case 0:
        SetScenePhase(0);
        SetScenePhase(0xb);
        *(f32 *)(lbl_802991A0 + 8) = 0.0f;
        *(f32 *)(lbl_802991A0 + 4) = 0.0f;
        *(f32 *)(lbl_802991A0 + 0) = 0.0f;
        self->mode = 0x1e;
        self->state = 4;
        break;
    case 1:
    case 2:
        break;
    case 4:
        if (self->childCount != 0) break;
        *(u16 *)(SceneState + 0x148) = 0;
        *(u32 *)(SceneState + 0x15c) = 0;
        SceneState[0x14c] = 0;
        Obj *parent = self->parent;
        if (parent->scriptObject == 0) {
            parent->scriptObject = CreateScriptObject(parent, d + 0, 0, 0);
        }
        self->state = 5;
        break;
    case 5: {
        ScriptObj *child = (ScriptObj *)lbl_80385B9C->scriptObject;
        if (child->scriptState != 0) break;
        args[0] = 1;
        args[1] = self->mode;
        CreateScriptObject(self, c + 0xc, 2, args);
        self->state = 6;
    }
    /* fallthrough */
    case 6: {
        if (self->childCount != 0) break;
        switch ((s8)lbl_802995E0[0x1b]) {
        case 0:
            self->state = 2;
            break;
        case 3:
            cleanup_child(self);
            self->state = 3;
            break;
        default: {
        self->unk58 = 0;
        ResetScenePlayers();
        SetupStageFromTable(*(u32 *)(lbl_802995E0 + 0x24));
        *(u16 *)(SceneState + 0x148) = 0;
        const s8 *row = lookup_stage(SceneState[0x13c]);
        self->stageId = row[1];
        ClearStageSpawnFlags();
        if ((s8)lbl_802995E0[0x1b] == 2) {
            cleanup_child(self);
            self->state = 0xc;
            break;
        }
        if (SceneState[0x13c] == 0x1f) {
            self->state = 0x19;
            break;
        }
        if ((s8)lbl_802995E0[0x1d] == 1) {
            cleanup_child(self);
            self->state = 0xa;
            break;
        }
        row = lookup_stage(SceneState[0x13c]);
        int r = row[7];
        if (r != 0) {
            CompleteScriptEvent();
            CreateEventController(self, r);
        }
        self->state = 7;
        break;
        }
        }
        break;
    }
    case 3:
        CompleteScriptEvent();
        CreateEventController(self, 0);
        self->mode = 0x1e;
        self->state = 4;
        break;
    case 7: {
        if (self->childCount != 0) break;
        const s8 *row = lookup_stage(SceneState[0x13c]);
        if (row[0xa] == 0) {
            cleanup_child(self);
            self->state = 0xa;
            break;
        }
        Obj *parent = self->parent;
        if (parent->scriptObject == 0) {
            parent->scriptObject = CreateScriptObject(parent, d + 0, 0, 0);
        }
        self->state = 8;
    }
    /* fallthrough */
    case 8: {
        ScriptObj *child = (ScriptObj *)lbl_80385B9C->scriptObject;
        if (child->scriptState != 0) break;
        u8 mode = lbl_802A2D0C[6];
        s32 id = mode == 0 ? 1 : (s32)mode - 1;
        s32 v = GetStageEntryByte0(SceneState[0x13c]);
        {
            args[0] = id + (v << 1);
            CreateScriptObject(self, c + 0x18, 1, args);
        }
        self->state = 9;
        break;
    }
    case 9:
        if (self->childCount != 0) break;
        lbl_80386148 = 1;
        cleanup_child(self);
        self->state = 0xa;
        break;
    case 10: {
        if ((s8)lbl_802995E0[0x1d] != 1) {
            const s8 *row = lookup_stage(SceneState[0x13c]);
            int r = row[8];
            if (r != 0) {
                CompleteScriptEvent();
                CreateEventController(self, r);
                self->state = 0xb;
                break;
            }
        }
        self->state = 0xc;
        break;
    }
    case 11:
        if (self->childCount != 0) break;
        self->state = 0xc;
        break;
    case 12:
        SetupStageFromTable(SceneState[0x13c]);
        *(u16 *)(SceneState + 0x148) = 0;
        switch ((s8)lbl_802995E0[0x1b]) {
        case 1:
            ResetStageResult();
            lbl_80386148 = 1;
            self->spawnedObject = CreateStageMissionObject(self, SceneState[0x13c], 1, 1);
            self->state = 0xd;
            break;
        case 2:
            lbl_80386148 = 0;
            self->spawnedObject = CreateStageAlternateObject(self);
            self->state = 0xd;
            break;
        default:
            self->state = 2;
            break;
        }
        break;
    case 13: {
        if (self->childCount == 0) {
            self->spawnedObject = 0;
            self->missionComplete = 1;
            SetScenePhase(0);
            self->state = 0xe;
            break;
        }
        if (self->spawnedObject == 0) break;
        if (*(f32 *)((u8 *)self->spawnedObject + 0x44) > 0.9f) {
            ShutdownGlobalObject(0x5a);
        }
        break;
    }
    case 14: {
        s8 mode = (s8)lbl_802995E0[0x1b];
        switch (mode) {
        case 1:
            ResetStageState();
            ResetMissionRuntime();
            lbl_802995E0[0x1e] = 0;
            u8 v = SceneState[0x13f];
            switch (v) {
            case 0:
                if (self->missionComplete != 0) {
                    CreateScriptObject(self, c + 0x24, 0, 0);
                } else {
                    SetScenePhase(1);
                }
                break;
            case 1:
                CreateScriptObject(self, c + 0x30, 0, 0);
                break;
            case 2:
                CreateScriptObject(self, c + 0x3c, 0, 0);
                break;
            }
            self->state = 0xf;
            break;
        case 2:
            SetScenePhase(0);
            CreateScriptObject(self, c + 0x48, 0, 0);
            self->state = 0x16;
            break;
        }
        break;
    }
    case 15:
        if (CountActiveMissionObjects() != 0) break;
        self->state = 0x10;
    /* fallthrough */
    case 16:
        switch (SceneState[0x142]) {
        case 1: {
            if (GetMissionObjectField() != 0) return;
            const s8 *row = lookup_stage(SceneState[0x13c]);
            if (row[4] == 0) {
                SetScenePhase(3);
                return;
            }
            if ((s8)SceneState[0x1a8] != 0) return;
            self->resultTriggered = 0;
            row = lookup_stage(SceneState[0x13c]);
            SetSessionResultId(row[4]);
            return;
        }
        case 2: {
            GetMissionObjectState(&local);
            switch (local) {
            case 0xb:
                if (self->resultTriggered != 0) return;
                self->resultTriggered = 1;
                CreateScriptObject(*(void **)(SceneState + 0x180), c + 0x54, 0, 0);
                break;
            }
            return;
        }
        case 7: {
            if (SceneState[0x14c] != 0) {
                RestoreProfileBackup();
                switch ((s8)lbl_802995E0[0x1d]) {
                case 0:
                default:
                    self->mode = 0xb;
                    break;
                case 1:
                    self->mode = 0xd;
                    break;
                case 2:
                    self->mode = 0xb;
                    break;
                }
                RemoveObjectChildren(ObjectArena, self);
                shutdown_systems();
                self->state = 4;
                return;
            }
            if (BattleState[0xa8] != 0) {
                lbl_802995E0[0x1e] = 1;
                const s8 *row = lookup_stage(SceneState[0x13c]);
                if (row[6] != 0) {
                    row = lookup_stage(SceneState[0x13c]);
                    SetSessionResultId(row[6]);
                    self->state = 0x13;
                    return;
                }
                switch ((s8)lbl_802995E0[0x1d]) {
                case 0:
                default:
                    RestoreProfileBackup();
                    self->mode = 0x1e;
                    self->state = 4;
                    break;
                case 1:
                    RestoreProfileBackup();
                    self->mode = 0xd;
                    self->state = 4;
                    break;
                case 2:
                    self->state = 0x17;
                    break;
                }
                RemoveObjectChildren(ObjectArena, self);
                shutdown_systems();
                return;
            }
            ClearMissionObjectFlags();
            bool ok = (s8)lookup_stage(SceneState[0x13c])[2] == 0 && (s8)lookup_stage(SceneState[0x13c])[3] != 0;
            s32 v = 0x12;
            if (ok) v = 0x11;
            self->state = v;
            return;
        }
        default: {
            if (self->childCount != 0) return;
            if (GetStageChildCount() != 0) return;
            SceneState[0x14c] = 1;
            SetScenePhase(7);
            return;
        }
        }
        break;
    case 17:
        if (CountActiveMissionObjects() != 0) break;
        lbl_80386148 = 1;
        self->spawnedObject = CreateStageMissionObject(self, self->stageId, 0, 1);
        self->spawnedLink = *(void **)self->spawnedObject;
        self->state = 0x12;
    /* fallthrough */
    case 18: {
        if (self->spawnedObject != 0 && *(void **)self->spawnedObject == self->spawnedLink) break;
        self->spawnedObject = 0;
        SceneState[0x1a9] = 1;
        const s8 *row = lookup_stage(SceneState[0x13c]);
        if (row[5] != 0) {
            self->resultTriggered = 0;
            row = lookup_stage(SceneState[0x13c]);
            SetSessionResultId(row[5]);
            self->state = 0x13;
            break;
        }
        row = lookup_stage(SceneState[0x13c]);
        if (row[2] != 0) {
            RemoveObjectChildren(ObjectArena, self);
            self->state = 0x17;
        } else {
            self->state = 0x15;
        }
        break;
    }
    case 19: {
        if (SceneState[0x142] < 8) break;
        GetMissionObjectState(&local);
        switch (local) {
        case 5:
            if (self->resultTriggered == 0 && CountActiveMissionObjects() == 0) {
                self->resultTriggered = 1;
                lbl_80386148 = 1;
                self->spawnedObject = CreateStageMissionObject(self, self->stageId, 0, 1);
                self->spawnedLink = *(void **)self->spawnedObject;
            }
            break;
        }
        self->state = 0x14;
        break;
    }
    case 20: {
        if (self->spawnedObject != 0) {
            if (*(void **)self->spawnedObject == self->spawnedLink) break;
            self->spawnedObject = 0;
        }
        if ((s8)SceneState[0x1a8] != 0) break;
        GetMissionObjectState(&local);
        self->state = 0x13;
        switch (local) {
        case 1:
            SetScenePhase(7);
            SetSessionResultId(5);
            break;
        case 7:
            SetScenePhase(7);
            SetSessionResultId(6);
            break;
        case 0x15:
            SetScenePhase(7);
            SetSessionResultId(0x14);
            break;
        case 0x1c:
            SetScenePhase(7);
            SetSessionResultId(0x1b);
            break;
        default:
            if ((s8)lbl_802995E0[0x1e] != 0) {
                RemoveObjectChildren(ObjectArena, self);
                s8 mode = (s8)lbl_802995E0[0x1d];
                switch (mode) {
                case 0:
                default:
                    RestoreProfileBackup();
                    self->mode = 0x1e;
                    self->state = 4;
                    break;
                case 1:
                    RestoreProfileBackup();
                    self->mode = 0xd;
                    self->state = 4;
                    break;
                case 2:
                    self->state = 0x17;
                    break;
                }
            } else {
                const s8 *row = lookup_stage(SceneState[0x13c]);
                if (row[2] != 0) {
                    RemoveObjectChildren(ObjectArena, self);
                    self->state = 0x17;
                } else {
                    self->state = 0x15;
                }
            }
            break;
        }
        break;
    }
    case 21: {
        u8 flag = (SceneState[0x13f] == 1 || SceneState[0x13f] == 2 || SceneState[0x13f] != StageInfoTable[(s8)self->stageId * 0x14 + 5]);
        self->missionComplete = flag ? 1 : 0;
        if (self->missionComplete != 0) {
            RemoveObjectChildren(ObjectArena, self);
        }
        PrepareStageResult();
        const s8 *row = lookup_stage(SceneState[0x13c]);
        SetupStageFromTable(row[1]);
        row = lookup_stage(SceneState[0x13c]);
        self->stageId = row[1];
        self->state = 0xe;
        break;
    }
    case 22:
        if (SceneState[0x142] < 7) break;
        RemoveObjectChildren(ObjectArena, self);
        shutdown_systems();
        if (SceneState[0x14c] != 0) {
            RemoveObjectChildren(ObjectArena, self);
            switch (SceneState[0x14c]) {
            case 2:
                self->mode = 1;
                break;
            case 3:
                self->mode = 2;
                break;
            case 1:
            default:
                self->mode = 0x1e;
                break;
            }
            self->state = 4;
            break;
        }
        self->state = 0x17;
        break;
    case 23:
        if (self->childCount != 0) break;
        if (GetStageChildCount() != 0) break;
        shutdown_systems();
        Obj *parent23 = self->parent;
        if (parent23->scriptObject == 0) {
            parent23->scriptObject = CreateScriptObject(parent23, d + 0, 0, 0);
        }
        self->state = 0x18;
    /* fallthrough */
    case 24: {
        ScriptObj *child = (ScriptObj *)lbl_80385B9C->scriptObject;
        if (child->scriptState != 0) break;
        s8 mode = (s8)lbl_802995E0[0x1b];
        switch (mode) {
        case 1: {
                args[0] = 1;
            s8 g = (s8)lbl_802995E0[0x1d];
            switch (g) {
            case 0:
            case 1:
                args[1] = 1;
                break;
            case 2:
                args[1] = 2;
                break;
            }
            CreateScriptObject(self, c + 0x64, 2, args);
            self->state = 0x19;
            break;
        }
        case 2: {
            args[0] = 0;
            CreateScriptObject(self, c + 0x64, 1, args);
            self->state = 0x19;
            break;
        }
        }
        break;
    }
    case 25: {
        if (self->childCount != 0) break;
        cleanup_child(self);
        s8 mode = (s8)lbl_802995E0[0x1b];
        switch (mode) {
        case 1: {
            FinalizeStageResult();
            if (BattleState[0xa8] != 0) {
                RestoreProfileBackup();
                self->mode = 0xb;
                self->state = 4;
                break;
            }
            const s8 *row = lookup_stage(SceneState[0x13c]);
            int r = row[9];
            if (r != 0) {
                CompleteScriptEvent();
                CreateEventController(self, r);
                self->state = 0x1a;
                break;
            }
            row = lookup_stage(SceneState[0x13c]);
            if (row[2] == 2) {
                RestoreProfileBackup();
                self->state = 0x1f;
                break;
            }
            self->state = 0x1b;
            break;
        }
        case 2: {
            s8 g = (s8)lbl_802995E0[0x1c];
            switch (g) {
            case 0:
                ResetScenePlayers();
                self->state = 0xc;
                break;
            case 1:
            case 2:
                self->mode = g;
                self->state = 4;
                break;
            case 3:
                self->state = 0;
                self->mode = 0;
                break;
            }
            break;
        }
        }
        break;
    }
    case 26: {
        if (self->childCount != 0) break;
        const s8 *row = lookup_stage(SceneState[0x13c]);
        if (row[2] == 2) self->state = 0x1c;
        else self->state = 0x1b;
        break;
    }
    case 27: {
        if (self->childCount != 0) break;
        if ((s8)lbl_802995E0[0x1b] == 1 && (s8)lbl_802995E0[0x1d] == 1) {
            RestoreProfileBackup();
            self->mode = 0xd;
            self->state = 4;
            break;
        }
        const s8 *row = lookup_stage(SceneState[0x13c]);
        SceneState[0x13c] = row[1];
        row = lookup_stage(SceneState[0x13c]);
        self->stageId = row[1];
        SetupStageFromTable(SceneState[0x13c]);
        *(u16 *)(SceneState + 0x148) = 0;
        row = lookup_stage(SceneState[0x13c]);
        int r = row[7];
        if (r != 0) {
            CompleteScriptEvent();
            CreateEventController(self, r);
        }
        self->state = 7;
        break;
    }
    case 28:
        if (self->childCount != 0) break;
        Obj *parent28 = self->parent;
        if (parent28->scriptObject == 0) {
            parent28->scriptObject = CreateScriptObject(parent28, d + 0, 0, 0);
        }
        self->state = 0x1d;
    /* fallthrough */
    case 29: {
        ScriptObj *child = (ScriptObj *)lbl_80385B9C->scriptObject;
        if (child->scriptState != 0) break;
        args[0] = 3;
        CreateScriptObject(self, c + 0x64, 2, args);
        self->state = 0x1e;
        break;
    }
    case 30:
        if (self->childCount != 0) break;
        cleanup_child(self);
        self->state = 0x1f;
    /* fallthrough */
    case 31:
        if (self->childCount != 0) break;
        CompleteScriptEvent();
        CreateEventController(self, 9);
        self->state = 0x20;
        break;
    case 32:
        if (self->childCount != 0) break;
        self->mode = 0x1e;
        self->state = 4;
        break;
    case 33:
    case 34:
        break;

    }
}

void DestroyLogoOverlay(void) {
    ReleaseScriptResource(0xff);
}

void DrawLogoOverlay(Obj *self) {
    s32 r3 = 0;
    s32 r4;
    s32 r5;
    s32 r6;
    s32 r7;
    s32 r8;

    switch (self->state) {
    case 2:
    case 3:
    case 4:
    case 5:
        r3 = 0x10003a53;
        r4 = 0x10;
        r5 = 0;
        r6 = 0xff;
        r7 = 0xff;
        r8 = 0xff;
        break;
    case 6:
    case 7:
    case 8:
        r4 = 0x85;
        r5 = 0x9a;
        switch (lbl_802A2D0C[6]) {
        case 1:
            r6 = 0;
            r7 = 0x46;
            r8 = 0xff;
            break;
        case 2:
            r6 = 0xdc;
            r7 = 0;
            r8 = 0;
            break;
        }
        r3 = 0x10003317;
        break;
    case 9:
    case 10:
    case 11:
        r3 = 0x10003319;
        r4 = 0x9d;
        r5 = 0xb7;
        r6 = 0xff;
        r7 = 0xff;
        r8 = 0xff;
        break;
    case 12:
    case 13:
    case 14:
        r3 = 0x10003318;
        r4 = 0xe1;
        r5 = 0x7d;
        r6 = 0xff;
        r7 = 0xff;
        r8 = 0xff;
        break;
    }
    if (r3 != 0) {
        DrawColoredQuad(r3, r4, r5, r6, r7, r8, self->fade,
                     1.0f, 1.0f, 0, 0);
    }
    switch (self->state) {
    case 4:
    case 5:
        DrawPulseOverlay(0x10003a54, 0x10, 0x167, self->pulse * self->fade);
        break;
    }
}

void UpdateLogoOverlay(Obj *self) {
    switch (self->state) {
    case 0:
        self->script = CreateScriptVM();
        lbl_80386148 = 0;
        RegisterScriptCallback(self->script, lbl_80200BB0, GetScriptVMState(), 0);
        self->timer = 10.0f;
        self->state++;
    case 1:
        UpdateScriptInput();
        if (GetScriptInputCount() > 0) break;
        if ((self->timer -= 1.0f) <= 0.0f) {
            SetScriptFade(self->script, 0, 0, 0xff);
            self->timerDuration = 30.0f;
            self->timer = 30.0f;
            self->state++;
        } else {
            break;
        }
    case 2: {
        s32 done = step_timer(self);
        self->fade = 1.0f - self->timer / self->timerDuration;
        if (done == 0) break;
        self->timerDuration = 90.0f;
        self->timer = 90.0f;
        self->state++;
        break;
    }
    case 3: {
        s32 done = step_timer(self);
        self->fade = 1.0f;
        if (done == 0) break;
        self->timerDuration = 3600.0f;
        self->timer = 3600.0f;
        self->state++;
        break;
    }
    case 4: {
        s32 done = step_timer(self);
        self->fade = 1.0f;
        if (done != 0) {
            self->timerDuration = 30.0f;
            self->timer = 30.0f;
            self->state++;
        }
        f32 add = (f32)(s32)(0.5f * (65536.0f / lbl_80385AF8));
        f32 x = self->pulsePhase + add;
        self->pulsePhase = x;
        f32 v = fn_8015F068((s32)x);
        self->pulse = v;
        if (v < 0.0f) self->pulse = -self->pulse;
        if (*(s32 *)(lbl_8029A8B0 + 0x10) != 0) {
            self->timerDuration = 30.0f;
            self->timer = 30.0f;
            self->state++;
        }
        break;
    }
    case 5: {
        s32 done = step_timer(self);
        self->fade = self->timer / self->timerDuration;
        if (done == 0) break;
        self->timerDuration = 30.0f;
        self->timer = 30.0f;
        self->state++;
        break;
    }
    case 6: {
        s32 done = step_timer(self);
        self->fade = 1.0f - self->timer / self->timerDuration;
        if (done == 0) break;
        self->timerDuration = 60.0f;
        self->timer = 60.0f;
        self->state++;
        break;
    }
    case 7: {
        s32 done = step_timer(self);
        self->fade = 1.0f;
        if (done == 0) break;
        self->timerDuration = 30.0f;
        self->timer = 30.0f;
        self->state++;
        break;
    }
    case 8: {
        s32 done = step_timer(self);
        self->fade = self->timer / self->timerDuration;
        if (done == 0) break;
        self->timerDuration = 30.0f;
        self->timer = 30.0f;
        self->state++;
        break;
    }
    case 9: {
        s32 done = step_timer(self);
        self->fade = 1.0f - self->timer / self->timerDuration;
        if (done == 0) break;
        self->timerDuration = 60.0f;
        self->timer = 60.0f;
        self->state++;
        break;
    }
    case 10: {
        s32 done = step_timer(self);
        self->fade = 1.0f;
        if (done == 0) break;
        self->timerDuration = 30.0f;
        self->timer = 30.0f;
        self->state++;
        break;
    }
    case 11: {
        s32 done = step_timer(self);
        self->fade = self->timer / self->timerDuration;
        if (done == 0) break;
        self->timerDuration = 30.0f;
        self->timer = 30.0f;
        self->state++;
        break;
    }
    case 12: {
        s32 done = step_timer(self);
        self->fade = 1.0f - self->timer / self->timerDuration;
        if (done == 0) break;
        self->timerDuration = 60.0f;
        self->timer = 60.0f;
        self->state++;
        break;
    }
    case 13: {
        s32 done = step_timer(self);
        self->fade = 1.0f;
        if (done == 0) break;
        self->timerDuration = 30.0f;
        self->timer = 30.0f;
        self->state++;
        break;
    }
    case 14: {
        s32 done = step_timer(self);
        self->fade = self->timer / self->timerDuration;
        if (done == 0) break;
        self->timerDuration = 0.0f;
        self->timer = 0.0f;
        self->state++;
        break;
    }
    case 15:
        fn_8003CFD0(ObjectArena, self);
        break;
    }
}

void StoreControlSchemeOption(void) {
    u8 *p = (u8 *)ResetProfileData(0);
    *(s32 *)(p + 8) = (s8)lbl_802995E0[0x1f];
}

void MigrateControlSchemeNames(void) {
    const u8 *base = lbl_80200B40;
    ResetProfileData(0);
    for (int i = 0; i < 20; i++) {
        u8 *p = lbl_8029E460 + i * 0x1b4 + 0xdc;
        if (strncmp((const char *)p, (const char *)(base + 0x84), 0x10) == 0) {
            strcpy((char *)p, "1STICK");
        } else if (strncmp((const char *)p, (const char *)(base + 0x94), 0x10) == 0) {
            strcpy((char *)p, "2STICK");
        } else if (strncmp((const char *)p, (const char *)(base + 0xa4), 0x10) == 0) {
            strcpy((char *)p, "ACCEL");
        } else if (strncmp((const char *)p, "\x82\xCC\x82\xA0", 0x10) == 0) {
            strcpy((char *)p, "NOA");
        } else if (strncmp((const char *)p, (const char *)(base + 0xb0), 0x10) == 0) {
            strcpy((char *)p, "KOVAK");
        }
    }
    int i = 0;
    u8 *q = lbl_8021D06C;
    s8 flag;
    for (; i < 16; i++, q += 7) {
        flag = lbl_8029E460[0xc4];
        if (flag != 0) {
            if ((q[0] & 4) != 0) {
                q[0] |= 8;
            }
            u8 v = q[0];
            q[1] = v;
            q[2] = v;
            if ((q[2] & 8) != 0) {
                q[4] &= ~4;
            }
        }
    }
}

s32 GetStageMissionObject(void) {
    if (lbl_80385B98 != 0) {
        return (s32)lbl_80385B98->spawnedObject;
    }
    return 0;
}

Obj *GetStageDirector(void) {
    return lbl_80385B98;
}

}
