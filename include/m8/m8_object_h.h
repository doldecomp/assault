#ifndef M8_OBJECT_H
#define M8_OBJECT_H

#include <dolphin/types.h>

/*
 * ObjectH - the m8 "object" family used by the scene enemies.
 *
 * It is a 0x400-byte arena block (SpawnObjectH:
 * CreateObject(ObjectArena, param, -1, 0x400)) whose first 0x400 bytes are
 * this struct.  InitObjectH installs the callbacks and seeds the fields; the
 * type-specific update code then animates it.
 *
 * Only the fields that the ported ObjectH code touches are named here.  The
 * layout below is derived from the retail code of InitObjectH, UpdateObjectH,
 * DrawObjectH, FreeObjectH and AbsorbHitCallbackB, which all take this struct.
 *
 * Callback slots (confirmed from InitObjectH):
 *   +0x20 update   UpdateObjectH
 *   +0x28 free     FreeObjectH
 *   +0x2C draw     DrawObjectH
 *   +0xC4 damage   AbsorbHitCallbackB
 */

#define OBJECTH_SIZE 0x400

/* Base-object fields. */
#define OBJECTH_FLAGS        0x06    /* u16: life-cycle flags (bit0 = alive) */
#define OBJECTH_CLASS_ID     0x0E    /* s16: object class id (0x3C0) */
#define OBJECTH_UPDATE       0x20    /* void (*)(ObjectH *)                  */
#define OBJECTH_FREE         0x28    /* void (*)(ObjectH *)                  */
#define OBJECTH_DRAW         0x2C    /* void (*)(ObjectH *)                  */

/* Transform. */
#define OBJECTH_MODEL_MTX    0x40    /* f32[16]: 4x4 object matrix            */
#define OBJECTH_POS          0x80    /* Vec3: world position                  */
#define OBJECTH_ROT_X        0x90    /* u32: packed X rotation id             */
#define OBJECTH_ROT_Y        0x94    /* u32: packed Y rotation id             */
#define OBJECTH_ROT_Z        0x98    /* u32: packed Z rotation id             */
#define OBJECTH_SPAWN_POS    0x170   /* Vec3: position at spawn               */
#define OBJECTH_BILLBOARD_YAW   0x17C /* u32: packed yaw of the billboard      */
#define OBJECTH_BILLBOARD_PITCH 0x180 /* u32: 16-bit tilt angle of the billboard */
#define OBJECTH_NODE_MTX     0x230   /* f32[12]: 3x4 node matrix (used when     */
                                     /* there is no attached child object)     */

/* Model / rendering. */
#define OBJECTH_MODEL_RES_ID 0xA8    /* u32: billboard model id (0x661)          */
#define OBJECTH_MODEL_ID     0xF4    /* s16: model/variant id (DrawModelInstance) */
#define OBJECTH_DRAW_MODE    0x104   /* u32: 0 = billboard, 5/6 = full model      */
#define OBJECTH_FADE         0x124   /* f32: render fade, 1.0 = opaque            */
#define OBJECTH_DISSOLVE     0x13C   /* f32: death dissolve value (UpdateObjectH) */
#define OBJECTH_CHILD        0x1B4   /* ObjectH *: attached child object or NULL  */
#define OBJECTH_LIGHT_CFG    0x1B8   /* void *: light channel table or NULL       */

/* Object data. */
#define OBJECTH_PARAMS       0x11C   /* void *: per-type parameter block           */
#define OBJECTH_TABLE_ENTRY  0x1B0   /* void *: GetTableValueForObjectB entry                   */
#define OBJECTH_ANIM_DATA    0x188   /* void *: model/anim data (copied to +0x18C)  */
#define OBJECTH_MODEL_DATA   0x18C   /* 0x30-byte model matrix block                */
#define OBJECTH_HP           0xDE    /* s16: remaining hit/absorb points            */
#define OBJECTH_DAMAGE       0xC4    /* damage callback                             */

/*
 * +0x104 draw mode.  The default (0) is the billboard path; the death code
 * (fn_80020FD4(self, 6, ...) in the damage callback) switches the object to 6,
 * which makes DrawObjectH take the full-model path.
 */
#define OBJECTH_MODE_BILLBOARD  0
#define OBJECTH_MODE_DYING      6

#endif // M8_OBJECT_H
