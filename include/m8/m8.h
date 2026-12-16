#ifndef M8_H
#define M8_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>

/*
 * m8 core helpers shared across the module.
 *
 * Filled in incrementally: only the symbols that more than one m8 TU already
 * references are declared here.
 */

/* MathHelpers (m8 .text 0x415E8..0x420F8): shared vector/angle/ballistic
 * helpers used across the m8 module. */

void RotateTowardTarget(u8 *out, u8 *base, u8 *target);
u16 StepAngleToward(s32 current, s32 target, s32 maxStep);
void SolveBallisticVelocity(f32 *out, f32 *offset, f32 speed, f32 gravity);
f32 GetVisibleTargetDistance(u8 *position, u8 *facing, f32 maxDistance,
                             u32 unused, s32 coneAngle);
void ComputeDeathImpulse(u8 *body, Vec *outVelocity, s32 *outSpin,
                         u8 *__restrict attack);
s32 CheckGroundHeight(u8 *position, void *offset, void *matrix);
void GetObjectOffset(u8 *out, u8 *__restrict offset, u8 *base);
void SetObjectParam(void *object, s32 value);
void InitAttackParams(u8 *params, u16 attackId);
s32 IsInputDisabled(u8 *position);

/* 0x41FDC: build a 4x4 rotation matrix from an axis and a 16-bit angle. */
void MakeRotationMatrixFromAxisAngle(f32 *__restrict matrix,
                                     const f32 *__restrict axis, u32 angle);

#endif // M8_H
