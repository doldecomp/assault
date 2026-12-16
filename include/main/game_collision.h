#ifndef MAIN_GAME_COLLISION_H
#define MAIN_GAME_COLLISION_H

#include <dolphin/types.h>

/*
 * DOL collision / ground-probe entry points used by m8.
 *
 * Filled in incrementally: only the symbols that m8 already calls are
 * declared so far.
 */

/* Ray/line sweep at 0x80061F84: tests the segment from `a` to `b`, writes
 * the hit record into `out` (`size` bytes), and returns the hit distance
 * (0 when nothing is struck). */
f32 fn_80061F84(const void *a, const void *b, void *out, s32 flags, s32 size,
                f32 radius, f32 height);

/* Ground probe at 0x80066520: drops from the position in `a`, writes the
 * hit point/record into `out` (`size` bytes), and returns the ground height. */
f32 fn_80066520(const void *a, void *out, s32 flags, s32 size);

#endif // MAIN_GAME_COLLISION_H
