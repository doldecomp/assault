#ifndef GLOBALS_PICKUPS_H
#define GLOBALS_PICKUPS_H

#include <dolphin/types.h>

// Size:0x1A8
// Location in Memory
// USA:80223B40
// JPN:???
// PAL:???
typedef struct PickupData {
	PickupID array [28];           // +0x00
    s8 PickupLogicID;              // +0x00 Points the game to what actual pickup logic to trigger, 4 would give you a Sniper Rifle.
    s8 PilotAnimation;             // +0x01 Have the animation for vehicle pickups or Pilot pickups
    s8 unk_2;                      // +0x02
    s8 Height;                     // +0x03
    s8 Size;                       // +0x04
    s8 Angle;                      // +0x05
    s8 PilotPickup;                // +0x06 Treat as a vehicle pickup (supply ring+Y) or pilot pickup (aura + stick to ground)
    u8 AuraRed;                    // +0x07
    u8 AuraBlue;                   // +0x08
    u8 AuraGreen;                  // +0x08
    u8 AuraAlpha;                  // +0x08
    s8 unk_9;                      // +0x09
    s16 ModelID;                   // +0x0A
} PickupData;

typedef enum PickupID {
    PICKUP_HOMING_LAUNCHER = 0,
    PICKUP_GRENADE = 1,
    PICKUP_SENSOR_BOMB = 2,
    PICKUP_SNIPER_RIFLE = 3,
    PICKUP_MACHINE_GUN = 4,
    PICKUP_MISSILE_LAUNCHER = 5,
    PICKUP_PREDATOR_ROCKET = 6,
    PICKUP_GATLING_GUN = 7,
    PICKUP_DEMON_SNIPER = 8,
    PICKUP_FIREBURST_POD = 9,
    PICKUP_DEMON_LAUNCHER = 10,
    PICKUP_BOOSTER_PACK = 11,
    PICKUP_BARRIER = 12,
    PICKUP_STEALTH_SUIT = 13,
    PICKUP_GREEN_MEDKIT = 14,
    PICKUP_SILVER_MEDKIT = 15,
    PICKUP_GOLD_MEDKIT = 16,
    PICKUP_HYPER_LASERS = 17,
    PICKUP_SMART_BOMB = 18,
    PICKUP_SILVER_RING = 19,
    PICKUP_GOLD_RING = 20,
    PICKUP_PLATINUM_RING = 21,
    PICKUP_SFLAG_PILOT = 22,
    PICKUP_SFLAG_VEHICLE = 23,
    PICKUP_1UP_PILOT = 24,
    PICKUP_1UP_VEHICLE = 25,
    PICKUP_TWIN_LASERS = 26,
    PICKUP_UNK_27 = 27,
    PICKUP_CROWN = 28,
} PickupID;

extern Projectiles g_Pickups;

#endif
