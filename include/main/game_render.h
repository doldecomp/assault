#ifndef MAIN_GAME_RENDER_H
#define MAIN_GAME_RENDER_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * DOL render-side entry points used by the modules.
 *
 * This header is filled in incrementally: only the symbols that m8 already
 * calls are declared so far. Everything here is defined in the DOL, so the
 * argument types are the SDK ones - `Vec` and `Quaternion` are the same
 * layouts m8 spells `Vec3`/`Vec4` (see "m8/m8_types.h").
 */

/*
 * Matrix helpers at 0x8015D1C4..0x8015D974. These operate on one game-global
 * "current matrix" (lbl_802FA0B0) that object draw callbacks build up:
 *
 *   identity -> translate -> rotate X/Y/Z -> copy out / concat
 *
 * The rotation argument is a packed id: bits 16-17 pick the sin-table
 * quadrant, the low 14 bits are a 16-bit angle (0x10000 = full turn).
 */
void fn_8015D1C4();                           /* current = identity */
s32 fn_801264EC(const void *pos, f32 scale);   /* view-cone test; negative when pos is in view */
void fn_8015D2A4(u32 id);                     /* rotate current about X */
void fn_8015D484(u32 id);                     /* rotate current about Y */
void fn_8015D660(u32 id);                     /* rotate current about Z */
void fn_8015D840(f32 x, f32 y, f32 z);        /* current = translate(current, x,y,z) */
void fn_8015D25C(void *m);                    /* copy current matrix out (16 f32) */
void fn_8015D974(void *m);                    /* current = current * m */
void fn_8015D214(void *m);                    /* current = *m */
void fn_80011C68(void *dst, void *src);       /* copy 3x4 matrix (12 f32) */

/*
 * Game vector/angle helpers at 0x8015E874..0x8015F3AC. These are game-level
 * functions, not the SDK PSVEC* family (which lives down at 0x8013Bxxx), and
 * they use an output-first convention: fn_xxx(&out, &in, ...).
 */
void fn_8015E874(Vec *out, const Vec *a, const Vec *b);       /* out = a + b */
void fn_8015E8A8(Vec *out, const Vec *a, const Vec *b);       /* out = a - b */
void fn_8015E8DC(Vec *out, const Vec *v, f32 scale);          /* out = v * scale */
Vec *fn_8015E904(Vec *out, const Vec *v);                     /* normalize, returns out */

void fn_8015E974(Quaternion *out, const Vec *v);              /* transform by the view matrix */
void fn_8015EA1C(Vec *out, const Vec *v);                     /* project (perspective divide) */
void fn_8015EAE8(Vec *out, const Vec *v);                     /* rotate by the view matrix 3x3 */
Vec *fn_8015EB54(Vec *out, const Vec *v);                     /* full view transform + project */

void fn_8015EC7C(Vec *out, const Vec *a, const Vec *b);       /* cross product */
f32 fn_8015ECBC(const Vec *a, const Vec *b);                  /* dot product */
f32 fn_8015ECE4(const Vec *v);                                /* magnitude */
void fn_8015EDF0(Vec *out, const Vec *a, const Vec *b, f32 t); /* out = lerp(a, b, t) */

void fn_8015EE30(Quaternion *out, const Quaternion *q);       /* normalize 4 components */
void fn_8015EF74(Quaternion *out, const Quaternion *a, const Quaternion *b,
                 f32 t);                                      /* out = lerp4(a, b, t) */

/* 16-bit angle unit helpers: a full turn is 0x10000, 0x4000 is 90 degrees. */
f32 fn_8015EFD0(s32 angle);        /* cos (sin table at 0x4000-angle) */
f32 fn_8015F068(s32 angle);        /* sin */
s32 fn_8015F100(f32 radians);      /* atan, returns a 16-bit angle */
s32 fn_8015F1BC(f32 y, f32 x);     /* atan2, returns a 16-bit angle */
s32 fn_8015F33C(f32 x);            /* asin, returns a 16-bit angle */
f32 fn_8015F2F0(f32 x);            /* atan series, |x| <= 1 */

/*
 * DOL 2D effect/sprite helpers at 0x800A1160 / 0x800A12A8.
 *
 * DrawColoredQuad draws a colored/faded quad (id, r, g, b, a, e, fade, sx, sy,
 * f, h); DrawPulseOverlay draws the pulsing overlay (id, x, y, alpha).
 */
void DrawColoredQuad(u32 id, s32 r, s32 g, s32 b, s32 a, s32 e, f32 fade,
                 f32 sx, f32 sy, s32 f, s32 h);
void DrawPulseOverlay(u32 id, s32 x, s32 y, f32 alpha);

#ifdef __cplusplus
}
#endif

#endif // MAIN_GAME_RENDER_H
