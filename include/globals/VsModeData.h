#ifndef VsModeData_H
#define VsModeData_H

#include "dolphin/types.h"

typedef enum GameMode {
  MODE_DEFAULT                        = 0,
  MODE_SNIPER_ONLY                    = 1,
  MODE_HOMING_LAUNCHER                = 2,
  MODE_MISSILE_LAUNCHER               = 3,
  MODE_BOOSTER_PACK                   = 4,
  MODE_BOOSTER_PACK_HOMING_LAUNCHER   = 5,
  MODE_SURE_SHOT                      = 6,
  MODE_CROWN                          = 7
} GameMode;

// Location in memory:
//   - USA: 0x802A2B60
//   - JAPAN: ???
//   - PAL: ???
typedef struct g_VsModeDataStruct {
  u8 unk_000[0x5];               // +0x000
  u8 gameMode;                   // +0x006
  u8 unk_007[0x1F6];             // +0x007
} g_VsModeDataStruct;

extern g_VsModeDataStruct g_VsModeData;

#endif
