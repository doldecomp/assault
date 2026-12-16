#ifndef MAIN_GAME_AUDIO_H
#define MAIN_GAME_AUDIO_H

#include <dolphin/types.h>

/*
 * DOL sound-effect entry points: start/stop/volume/pitch.
 *
 * Filled in incrementally: only the symbols that m8 already calls are
 * declared so far.
 */

/* Play a sound effect by id (0x80162108). */
void fn_80162108(s32 id);

#endif // MAIN_GAME_AUDIO_H
