// Not sure where to put these function right now so I'll just place it here

#include "dolphin/types.h"
#include "globals/GameState.h"
#include "globals/VsModeData.h"

u8 isSureShotScuffle() {
  u8 result = ((g_GameState.isVersusMode == TRUE) && (g_VsModeData.gameMode == MODE_SURE_SHOT));
  return result & 0xFF;
}
