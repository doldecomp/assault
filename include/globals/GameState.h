#ifndef GAMESTATE_H
#define GAMESTATE_H

#include "dolphin/types.h"

// Location in memory:
//   - USA: 0x802A2B60
//   - JAPAN: 0x802A71A0
//   - PAL: 0x802BCF20
typedef struct g_GameStateStruct {
  u8 unk_000[0x13D];             // +0x000
  u8 isVersusMode;               // +0x13E
  u8 unk_13F[0x6E];              // +0x13F
} g_GameStateStruct;

extern g_GameStateStruct g_GameState;

#endif
