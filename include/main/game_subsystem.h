#ifndef MAIN_GAME_SUBSYSTEM_H
#define MAIN_GAME_SUBSYSTEM_H

#include <dolphin/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Global subsystem teardown hooks used by the main stage controller
 * (main/unk_8000EBAC.cpp).  Each frees the heap allocation(s) held by the
 * corresponding game subsystem and clears its global pointer(s).
 */
void fn_80107464(void);
void fn_80109004(void);
void fn_8010E7D8(void);
void fn_801050A4(void);
void fn_80114CD8(void);
void fn_801274A4(void);
void fn_8005760C(void);
void fn_80044770(void);
void fn_800714F8(void);
void fn_800956EC(void);
void fn_80127190(void);

#ifdef __cplusplus
}
#endif

#endif // MAIN_GAME_SUBSYSTEM_H
