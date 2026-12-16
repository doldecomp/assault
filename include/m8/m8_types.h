#ifndef M8_TYPES_H
#define M8_TYPES_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/*
 * Shared POD types for the m8 module.
 *
 * m8 spells the 3- and 4-float vectors `Vec3`/`Vec4`; the Dolphin SDK spells
 * the same layouts `Vec`/`Quaternion` (see <dolphin/mtx.h>). These are plain
 * aliases, so a `Vec3 *` is a `Vec *` and m8 TUs can be handed straight to the
 * DOL vector helpers declared in "main/game_render.h".
 */

typedef Vec Vec3;
typedef Quaternion Vec4;

#endif // M8_TYPES_H
