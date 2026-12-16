#ifndef MAIN_GAME_SCRIPT_H
#define MAIN_GAME_SCRIPT_H

#include <dolphin/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * DOL script/VM runtime entry points used by the stage controller
 * (main/unk_8000EBAC.cpp) and the script-driven HUD/event objects.
 */

/* Create a 0x94-byte ScriptObj under `parent`, copy the script name into it,
 * and copy up to 4 arguments from `args` (argCount is clamped 0..4).
 * Returns the new script object or NULL. */
void *CreateScriptObject(void *parent, const void *scriptName, s32 argCount,
                  const s32 *args);

/* Read the active mission object's state: writes its +0x50 field to *out
 * (when out is non-NULL) and returns whether its child count is nonzero. */
s32 GetMissionObjectState(s32 *out);

/* Returns the mission object's +0x4C pointer field, or 0 if no mission
 * object is active. */
s32 GetMissionObjectField(void);

/* Create a 0xB4-byte event controller child with the given event id, store
 * it in lbl_80386138, and return it (NULL on allocation failure). */
void *CreateEventController(void *parent, s32 eventId);

/* Finish/advance the queued script-event entry.  Returns 0. */
s32 CompleteScriptEvent(void);

/* UI/input script-system helpers. */
void UpdateScriptInput(void);
s32 GetScriptInputCount(void);
s32 SetScriptFade(void *script, s32 arg1, s32 arg2, s32 arg3);
void *CreateScriptVM(void);
s32 GetScriptVMState(void);

/* Register a script/update callback in the script manager; returns status. */
void RegisterScriptCallback(void *script, const void *name, s32 arg, s32 arg2);

/* Release the resource/script group identified by `id` (0xFF used when the
 * overlay ScriptObj is destroyed). */
s32 ReleaseScriptResource(s32 id);

#ifdef __cplusplus
}
#endif

#endif // MAIN_GAME_SCRIPT_H
