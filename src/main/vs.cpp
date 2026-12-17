// Not sure where to put these function right now so I'll just place it here

#include "main/vs.h"

#include "globals/GameState.h"
#include "globals/VsModeData.h"

u8 Vs_IsSureShotScuffle() {
    return (g_GameState.isVersusMode == TRUE) &&
           (g_VsModeData.gameMode == VS_MODE_SURE_SHOT);
}
