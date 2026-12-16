#ifndef MAIN_GAME_STATE_H
#define MAIN_GAME_STATE_H

#include <dolphin/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * DOL game state / configuration globals.
 *
 * Filled in incrementally.
 */

/* FrameRate (DOL .sbss 0x80385AF4), frames per second.
 *
 * InitObjectSystem (called from main at 0x8000E0C0) sets it to 30 at boot and
 * InitSceneManager sets it to 30 again.  It is a runtime global, not a
 * constant: UpdateMissionEffect and UpdateMissionSoundSeqA read it every frame.
 * Timing code turns it into a per-frame fixed-point step by dividing 0x10000
 * (fn_11_5CDC, fn_11_FB70), 0x20000 (BallisticProjectileTick,
 * HomingProjectileTick) or 0x20000 / 4 (fn_11_FB70) by it. */
extern u32 FrameRate[];

/* FrameDeltaTime (DOL .sbss 0x80385B08), seconds per frame.
 *
 * Recomputes as 1.0f / FrameRate (fn_8003AEB0 writes it that way; the default
 * 30 fps gives 0.016666668).  Every per-frame timer integration in m8 scales
 * its step by this value instead of assuming a fixed frame time: the scene
 * stage clock/elapsed pair (UpdateMissionTimers, UpdateSceneManager), the
 * countdown timers, projectile steps and effect fades.  The neighbouring
 * members of the same .sbss block are the fixed-point variants
 * (0x80385AFC = 0x3C00 / FrameRate, 0x80385B00 = 60 / FrameRate,
 * 0x80385B04 = 0x10000 / FrameRate). */
extern f32 FrameDeltaTime;

/* Fixed-point per-frame angle/time step: 0x3C00 / FrameRate at the default
 * 30 fps.  Shared by the m8 projectile and boss rotation code. */
extern volatile s32 lbl_80385AFC;

/* DOL .sbss 0x80385AF8, f32 frame rate updated by fn_8003AEB0 from FrameRate.
 * The stage controller divides by it for its sine pulse step and the m8
 * object code uses it for angular rates. */
extern f32 lbl_80385AF8;

/* DOL .sbss 0x80385B00, f32 per-frame timer step (60.0f / frame rate).  The
 * stage controller subtracts it from its countdown timer and m8 movement code
 * scales accumulator updates by it. */
extern f32 lbl_80385B00;

/* DOL .sbss 0x80385C90, 8 bytes.  Byte 0 is the active player/stage mode
 * index (read by the mission sound sequence and m8 boss logic); byte 1 is a
 * spawned-object category switch used by DispatchObjectSpawnRequest. */
extern u8 lbl_80385C90[8];

/* DOL .sbss 0x80386148, signed mission-script/HUD active flag.  Checked by
 * GetScriptInputCount and CreateStageMissionObject and toggled by the stage controller around
 * script transitions. */
extern s8 lbl_80386148;

/* DOL .bss 0x802A2D0C, 0x14-byte session/game-options block.  +0x06 selects
 * the control/difficulty variant (0..2); +0x08 stores the frame time. */
extern u8 lbl_802A2D0C[];

/* DOL .bss 0x8029A8B0, 0x270-byte mission/script runtime state.  +0x10 is
 * nonzero when the active mission should abort and fade out. */
extern u8 lbl_8029A8B0[];

/* DOL .bss 0x8029E460, 0x22EC-byte options/profile save block: a 0xDC-byte
 * header followed by 20 records of 0x1B4 bytes.  The control-scheme name of
 * each record starts at offset +0xDC within the record. */
extern u8 lbl_8029E460[];

/* Reset the options/profile block lbl_8029E460 and return it.  If `out` is
 * non-NULL, stores 0x22EC there first. */
u8 *ResetProfileData(u32 *out);

/* Restore lbl_8029E460 from its backup if the restore flag is set. */
void RestoreProfileBackup(void);

/* SetGameOption (DOL .text 0x80177900), the game-wide option switchboard.
 *
 * One large switch over `id`; `value` is stored either raw or as (value == 1)
 * into the renderer's .sdata/.sbss block at 0x80385938..0x80385968 and
 * 0x80386A68..0x80386A98.  The options m8 and the pause paths use:
 *
 *   1            lbl_80385938  raw          main boot sets it to 2
 *   2            lbl_80386A68  raw
 *   3            lbl_8038593C  bool         play clock running; switching it on
 *                                           re-bases the clock (fn_80169B0C)
 *   0x80000002   lbl_80385940  bool  \
 *   0x80000003   lbl_80385944  bool   > folded into one BP register write by
 *   0x80000004   lbl_80385948  bool  /  the GX setup fn_800A7708/fn_800A6738
 *                                       through fn_80184FD0
 *   0x80000001   lbl_80386A6C  bool
 *   0x80000005..0x8000000E, 0x10001, 0x10002 - remaining render settings
 *                (filter/aniso/LOD style values; see the symbol database)
 *
 * Option 3 drives the play clock in fn_80169B54: while lbl_8038593C is set it
 * accumulates the elapsed seconds in lbl_80386974 and wraps at 0x12C0 (80
 * minutes).  Pausing (fn_8009FA68) clears it, unpausing (fn_80058CC4) and the
 * stage reset ResetStageState set it. */
void SetGameOption(s32 id, s32 value);

/* SetMotorCueEnabled (DOL .text 0x801263D0).
 *
 * Writes (flag == 1) into the enable byte (+0x02) of motor/rumble cue slot
 * `slot & 3` in MotorCueSlots (DOL .bss 0x802DD4C0, four 0xC-byte slots, one
 * per controller).  StartMotorCue and UpdateMotorCues skip disabled slots.
 * The only caller is InitSceneManager, which enables slot 0 from
 * SceneState[SCENE_SLOT0_ENABLE_OFFSET]. */
void SetMotorCueEnabled(s32 slot, u32 flag);

#ifdef __cplusplus
}
#endif

#endif // MAIN_GAME_STATE_H
