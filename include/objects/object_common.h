#ifndef OBJECTS_OBJECT_COMMON_H
#define OBJECTS_OBJECT_COMMON_H

#include <dolphin/types.h>

// Bits not listed here are unused (as far as I know)
enum ObjUsageFlags {
    OBJ_FLAG_DISABLE_UPDATE_FUNC = 0x8000,
    OBJ_FLAG_RUN_CHILDREN_CODE = 0x4000,
    OBJ_FLAG_INTERACT_PROJECTILES = 0x0002,
    OBJ_FLAG_RENDER = 0x0001
};

// Info:
// - Size: 0x38
// - Objects are sorted in a linked list with children being the "nextObj" of their parents
// - This is the topmost 0x38 bytes of every object in the heap
struct ObjGeneral {
    u32 heapObjID;                  // +0x00
    u8 unk_04;                      // +0x04 (value is either 0, 4, 5, or 6)
    u8 unk_05_TwoFlags;             // +0x05 (unsure on exact purpose, but 0x08 bit is for blaster charge display, and 0x02 bit is for if projectiles affect you)
    u16 usageFlags;                 // +0x06 (enum ObjUsageFlags)
    u16 numChildren;                // +0x08
    u16 heapSlotSize;               // +0x0A (possible values: 0x0100, 0x0200, 0x0300, 0x0400)
    u8 heapSlotType;                // +0x0C (possible values: 0x00  , 0x01  , 0x02  , 0x03  )
    u8 depthFromRootObj;            // +0x0D
    u16 actualObjSize;              // +0x0E (should always be <= heapSlotSize)
    ObjGeneral* parentObj;          // +0x10 (this is NULL if depthFromRootObj is 0)
    ObjGeneral* prevObj;            // +0x14 (linked list. Entire list is sorted by parents then its children)
    ObjGeneral* nextObj;            // +0x18 (linked list. Entire list is sorted by parents then its children)
    const char* name;               // +0x1C
    void (*updateFunc)();           // +0x20 (runs core logic for object)
    void (*unkFunc_24)();           // +0x24 (unsure on exact purpose, handles some rendering)
    void (*destructor)();           // +0x28
    void (*render)();               // +0x2C
    u32 unk_30;                     // +0x30
    u32 curState;                   // +0x34 (unused by most objects. Arwings use it as an example)
};

#endif
