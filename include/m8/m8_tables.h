#ifndef M8_TABLES_H
#define M8_TABLES_H

#include <dolphin/types.h>

/*
 * m8 spawn-callback tables.
 *
 * MissionObjectSpawnTable maps mission object ids to their spawn callbacks.
 * MissionEffectSpawnTable maps mission-effect ids to their spawn callbacks.
 * Each record is { u16 id, u16 pad, void *spawn }.
 */
#define MISSION_OBJECT_SPAWN_TABLE_COUNT 0x43
#define MISSION_EFFECT_SPAWN_TABLE_COUNT 0x14

typedef struct {
    u16 id;
    u16 pad;
    void *spawn;
} MissionSpawnTableEntry;

extern MissionSpawnTableEntry MissionObjectSpawnTable[MISSION_OBJECT_SPAWN_TABLE_COUNT];
extern MissionSpawnTableEntry MissionEffectSpawnTable[MISSION_EFFECT_SPAWN_TABLE_COUNT];

void RegisterMissionObjectTables(void *parent);
void UnregisterMissionObjectTables(void);

#endif // M8_TABLES_H
