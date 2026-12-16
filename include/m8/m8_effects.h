#ifndef M8_EFFECTS_H
#define M8_EFFECTS_H

#include <dolphin/types.h>

/*
 * m8 effect/particle objects and the shared effect render pipeline.
 *
 * Filled in incrementally: only the symbols that more than one m8 TU already
 * references are declared here.
 */

/* Effect render pipeline (0x3E51C..0x3E554). These bracket every effect
 * draw: BeginEffectRender pushes the object's position into the particle
 * renderer, EndEffectRender restores the renderer state. Both are no-ops
 * when the effect context (lbl_80386450) is not live. */
void EndEffectRender(void *self);       /* effect-render end bracket */
void BeginEffectRender(void *self);     /* effect-render begin bracket */

/* Model draw (0x3E04C). Resolves the model-variant table entry for `id`
 * (lbl_11_data_1D50), sets the render matrix from `renderMtx` (or self+0x40
 * when NULL), wraps the draw in the effect pipeline, then either invokes the
 * variant's custom callback or draws the model with/without the current fade. */
void DrawModelInstance(u8 *self, s32 id, u8 *node, u8 *a, u8 *b,
                       void *renderMtx);

/* Global render fade (1.0 = opaque, restored by DrawModelInstance) and the
 * per-object light channels. */
void SetFadeValue(f32 value);           /* set render alpha/fade */
void SetGlobalLightColor(void *self);   /* apply light channel table */

#endif // M8_EFFECTS_H
