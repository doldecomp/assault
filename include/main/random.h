#ifndef MAIN_RANDOM_H
#define MAIN_RANDOM_H

#include <dolphin/types.h>

// Each generator has its own set of streams indexed from 0 to 7.
int Random_Next16(int stream);
void Random_Seed16(int stream, u32 seed);
int Random_Next8(int stream);
void Random_Seed8(int stream, u16 seed);

#endif
