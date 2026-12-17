#include "main/random.h"

static u16 sRand8State[8];
static u32 sRand16State[8];

int Random_Next16(int stream) {
    sRand16State[stream] = sRand16State[stream] * 1103515245u + 12345u;
    return (sRand16State[stream] >> 13) & 0xFFFF;
}

void Random_Seed16(int stream, u32 seed) {
    sRand16State[stream] = seed;
}

int Random_Next8(int stream) {
    sRand8State[stream] = sRand8State[stream] * 617 + 111;
    return (sRand8State[stream] >> 1) & 0xFF;
}

void Random_Seed8(int stream, u16 seed) {
    sRand8State[stream] = seed;
}
