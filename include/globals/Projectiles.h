#ifndef GLOBALS_PROJECTILES_H
#define GLOBALS_PROJECTILES_H

#include <dolphin/types.h>

	// Size:0x1A68
	// Location in Memory
	// USA:802A3050
	// JPN:???
	// PAL:???
    // Standard, this doesn't cover Grenades nor Placables.
	typedef struct ProjectileData {
	s16 Velocity;               // +0x00
	s16 LifetimeDistance;       // +0x02 Reticle reads this for autoaim.
	s16 HomingTurning;          // +0x04
	s16 SplashSize;             // +0x06
	f32 HomingStrenght;         // +0x08 Used for Inaccuracy on the Machine/Gatling Gun
	s16 HitboxSize;             // +0x0C
	s16 DirectDamagePilot;      // +0x0E
	s16 DirectDamageLandmaster; // +0x10
	s16 DirectDamageArwing;     // +0x12
	s16 SplashDamagePilot;      // +0x14
	s16 SplashDamageLandmaster; // +0x16
	s16 SplashDamageArwing;     // +0x18
	s16 unk1A;                  // +0x1A Something with Collision?
	s16 Sound;                  // +0x1C
	s16 unk1E;                  // +0x1E
	s16 FireRate;               // +0x20
	s16 VFXSet;                 // +0x22 Pulls from the array at 802131D4 (projectile) 802133C4(muzzle flash), 802134B4(impact).
	s16 VFXSize;                // +0x24 Controls the visual size of various things.
	}ProjectileData;

	// IDs 22 & 31 go unused, this array can be used for ReticleData until the Landmaster Bash, you will overflow into other Pilot's Reticle Data if you do.
	typedef enum ProjectileIndex {
	PROJECTILE_BLASTER = 0,
	PROJECTILE_BLASTER_GREEN = 1,
	PROJECTILE_BLASTER_BLUE = 2,
	PROJECTILE_BLASTER_RED = 3,
	PROJECTILE_HOMING_LAUNCHER = 4,
	PROJECTILE_SNIPER_RIFLE = 5,
	PROJECTILE_DEMON_SNIPER = 6,
	PROJECTILE_SENSOR_BOMB = 7,
	PROJECTILE_MACHINE_GUN = 8,
	PROJECTILE_GATLING_GUN = 9,
	PROJECTILE_FIREBURST_POD = 10,
	PROJECTILE_MISSILE_LAUNCHER = 11,
	PROJECTILE_GRENADE = 12,
	PROJECTILE_PLASMA_CANNON = 13,
	PROJECTILE_PREDATOR_ROCKET = 14,
	PROJECTILE_DEMON_LAUNCHER = 15,
	PROJECTILE_ARWING_LASER = 16,
	PROJECTILE_ARWING_TWIN_RIGHT = 17,
	PROJECTILE_ARWING_TWIN_LEFT = 18,
	PROJECTILE_ARWING_HYPER_RIGHT = 19,
	PROJECTILE_ARWING_HYPER_LEFT = 20,
	PROJECTILE_ARWING_CHARGE_LASER = 21,
	PROJECTILE_ARWING_HYPER_CHARGE_LASER = 22,
	PROJECTILE_ARWING_SMART_BOMB = 23,
	PROJECTILE_ARWING_CLUSTER_BOMB = 24,
	PROJECTILE_WOLFEN_LASER = 25,
	PROJECTILE_WOLFEN_TWIN_RIGHT = 26,
	PROJECTILE_WOLFEN_TWIN_LEFT = 27,
	PROJECTILE_WOLFEN_HYPER_RIGHT = 28,
	PROJECTILE_WOLFEN_HYPER_LEFT = 29,
	PROJECTILE_WOLFEN_CHARGE_LASER = 30,
	PROJECTILE_WOLFEN_HYPER_CHARGE_LASER = 31,
	PROJECTILE_WOLFEN_SMART_BOMB = 32,
	PROJECTILE_WOLFEN_CLUSTER_BOMB = 33,
	PROJECTILE_LANDMASTER_CANNON = 34,
	PROJECTILE_LANDMASTER_HYPER_CANNON = 35,
	PROJECTILE_LANDMASTER_CHARGE_CANNON = 36,
	PROJECTILE_LANDMASTER_HYPER_CHARGE_CANNON = 37,
	PROJECTILE_LANDMASTER_BASH = 38,
	PROJECTILE_ = 39,
    PROJECTILE_ = 40,
    PROJECTILE_ = 41,
    PROJECTILE_ = 42,
    PROJECTILE_ = 43,
    PROJECTILE_ = 44,
    PROJECTILE_ = 45,
    PROJECTILE_ = 46,
    PROJECTILE_ = 47,
    PROJECTILE_ = 48,  
    PROJECTILE_ = 49,
    PROJECTILE_ = 50,
    PROJECTILE_ = 51,
    PROJECTILE_ = 52,
    PROJECTILE_ = 53,
    PROJECTILE_ = 54,
    PROJECTILE_ = 55,
    PROJECTILE_ = 56,
    PROJECTILE_ = 59,
    PROJECTILE_ = 60,
    PROJECTILE_ = 61,
    PROJECTILE_ = 62,
    PROJECTILE_ = 63,
    PROJECTILE_ = 64,
    PROJECTILE_ = 65,
    PROJECTILE_ = 66,
    PROJECTILE_ = 67,
    PROJECTILE_ = 68,
    PROJECTILE_ = 69,
    PROJECTILE_ = 70,
    PROJECTILE_ = 71,
    PROJECTILE_ = 72,
    PROJECTILE_ = 73,
    PROJECTILE_ = 74,
    PROJECTILE_ = 75,
    PROJECTILE_ = 76,
    PROJECTILE_ = 77,
    PROJECTILE_ = 78,
    PROJECTILE_ = 79,
    PROJECTILE_ = 80,
    PROJECTILE_ = 81,
    PROJECTILE_ = 82,
    PROJECTILE_ = 83,
    PROJECTILE_ = 84,
    PROJECTILE_ = 85,
    PROJECTILE_ = 86,
    PROJECTILE_ = 87,
    PROJECTILE_ = 88,
    PROJECTILE_ = 89,
    PROJECTILE_ = 90,
	};

extern Projectiles g_Projectiles;

#endif
