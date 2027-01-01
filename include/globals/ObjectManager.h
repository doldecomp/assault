#ifndef OBJECTS_OBJECTMANAGER_H
#define OBJECTS_OBJECTMANAGER_H

#include <dolphin/types.h>
#include <objects/ObjectCommon.h>

// the objects are placed in slots divided into 1 of 4 pools
// This struct is for info of 1 of those pools
// Size: 0x1C
struct HeapPoolInfo {
    ObjGeneral* firstSlotLoc;   // +0x00 (doesn't change during gameplay)
    ObjGeneral* firstFree;      // +0x04
    ObjGeneral* lastFree;       // +0x08
    u32 heapSlotSize;           // +0x0C
    u32 totalSlots;             // +0x10
    u32 curSlotsUsed;           // +0x14
    u32 maxSlotsUsed;           // +0x18 (value never decreases during gameplay)
};

// This is the global heap data
// Size: 0x80
// Location in memory:
//   - USA: 0x802B2900
//   - JAPAN: ???
//   - PAL: ???
struct ObjectManager {
    ObjGeneral* rootObj;        // +0x00 (0x802B2900) (has no previous object; linked list)
    ObjGeneral* tailObj;        // +0x04 (0x802B2904) (has no next object; linked list)
    u32 nextHeapObjID;          // +0x08 (0x802B2908) (Value is used for newly made objects then incremented by 1)
    HeapPoolInfo heapPool[4];   // +0x0C (0x802B290C)
    u8 pad_7C[4];               // +0x7C (0x802B297C)
};

extern ObjectManager g_ObjectManager;

// The heap is a bunch of slots of different sizes. Each slot size has its own pool.
// This finds the first valid heap pool given an object's size
static inline HeapPoolInfo* FindFreeHeapPool(ObjectManager* objectManager, s16 objSize) {
    for (s32 i = 0; i < 4; i++) {
        HeapPoolInfo* pool = &objectManager->heapPool[i];
        if ((pool->heapSlotSize >= objSize) && (pool->totalSlots > pool->curSlotsUsed)) {
            return pool;
        }
    }
    return NULLPTR;
}

#endif
