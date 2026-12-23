#ifndef GLOBALS_WEAPONS_H
#define GLOBALS_WEAPONS_H

#include <dolphin/types.h>

// Size:0x264.
// Location in Memory
// USA:8022BB20
// JPN:???
// PAL:???
typedef struct WeaponData {
    WeaponID array [16];    // +0x00
    s16 HighLODModel;       // +0x00
    s16 LowLODModel;        // +0x02
    s32 unk_4;              // +0x04
    s16 unk_8;              // +0x08
    s8 Projectile;          // +0x0A Fetches projectile ID + Reticle Data for character.
    s8 unk_B;               // +0x0B
    s32 unk_C;              // +0x0C
    s32 unk_10;             // +0x10
    f32 ProjectileSpawnZ;   // +0x14
    f32 ProjectileSpawnY;   // +0x18
    f32 ProjectileSpawnX;   // +0x1C
    s8 unk_20;              // +0x20
    s8 unk_21;              // +0x21
    s8 unk_22;              // +0x22
    s8 FireMode;            // +0x23 Binary, controls if the weapon should have Blaster/Machine Gun/Sniper properties.
} WeaponData;

//IDs 10, 11 12 & 15 exists on the player with valid data fields.
typedef enum WeaponID {
    WEAPON_BLASTER = 0,
    WEAPON_HOMING_LAUNCHER = 1,
    WEAPON_GRENADE = 2,
    WEAPON_PLASMA_CANNON = 3,
    WEAPON_SENSOR_BOMB = 4,
    WEAPON_SNIPER_RIFLE = 5,
    WEAPON_MACHINE_GUN = 6,
    WEAPON_FIREBURST_POD = 7,
    WEAPON_MISSILE_LAUNCHER = 8,
    WEAPON_PREDATOR_ROCKET = 9,
    WEAPON_UNKNOWN10 = 10,
    WEAPON_UNKNOWN11 = 11,
    WEAPON_UNKNOWN12 = 12,
    WEAPON_DEMON_SNIPER = 13,
    WEAPON_GATLING_GUN = 14,
    WEAPON_UNKNOWN15 = 15,
    WEAPON_DEMON_LAUNCHER = 16,
} WeaponID;

extern Weapons g_Weapons;

#endif
