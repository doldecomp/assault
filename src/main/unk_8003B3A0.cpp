#include <dolphin/types.h>
#include <globals/ObjectManager.h>
#include <objects/object_common.h>

const char errorStr[6] = "Error";
const char warningStr[8] = "Warning";
const char nullStr[5] = "NULL";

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

static inline void ClearMemory(u32* ptr, s32 words) {
    while (words-- > 0) {
        *ptr++ = 0;
    }
}

ObjGeneral* Obj_Constructor_InitialSetup(ObjectManager* objectManager, ObjGeneral* parent, s32 childIndex, s16 objSize) {
    // Ensure parent is a valid object
    if (parent != NULLPTR && parent->heapObjID == -1) {
        return 0;
    }

    // Finds which heap pool to place new object
    HeapPoolInfo* validPool = FindFreeHeapPool(objectManager, objSize);
    if (validPool == NULLPTR) {
        return 0;
    }

    // Update the object's pointers and the global heap pointers
    ObjGeneral* toReturn = validPool->firstFree;
    validPool->firstFree = toReturn->nextObj;
    ObjGeneral* prev;
    if (parent != NULLPTR) {
        // fix childIndex if needed
        if (childIndex < 0) {
            childIndex = (s32) parent->numChildren + childIndex + 1;
            if (childIndex < 0) {
                childIndex = 0;
            }
        } else if (childIndex > (s32) parent->numChildren) {
            childIndex = parent->numChildren;
        }

        // get first object after parents and children
        prev = parent;
        while (childIndex != 0) {
            prev = prev->nextObj;
            childIndex = childIndex + (s32)prev->numChildren - 1;
        }

        // update linked list
        toReturn->nextObj = prev->nextObj;
        prev->nextObj = toReturn;
        if (toReturn->nextObj != NULLPTR) {
            toReturn->nextObj->prevObj = toReturn;
        } else {
            objectManager->tailObj = toReturn;
        }
        parent->numChildren++;
    } else {
        // update linked list
        ObjGeneral* tail;
        toReturn->nextObj = tail = NULLPTR;
        if (objectManager->rootObj == NULLPTR) {
            // This runs on first object ever
            objectManager->rootObj = toReturn;
            objectManager->tailObj = toReturn;
        } else {
            tail = objectManager->tailObj;
            tail->nextObj = toReturn;
            objectManager->tailObj = toReturn;
        }
        prev = tail;
    }

    // Setup New Object
    toReturn->heapObjID = objectManager->nextHeapObjID;
    toReturn->unk_04 = 0;
    toReturn->unk_05_TwoFlags = 0;
    toReturn->usageFlags = 0;
    toReturn->numChildren = 0;
    if (parent != NULLPTR) {
        toReturn->depthFromRootObj = parent->depthFromRootObj + 1;
    } else {
        toReturn->depthFromRootObj = 0;
    }
    toReturn->parentObj = parent;
    toReturn->prevObj = prev;
    toReturn->name = nullStr;
    toReturn->updateFunc = 0;
    toReturn->unkFunc_24 = 0;
    toReturn->destructor = 0;
    toReturn->render = 0;
    toReturn->unk_30 = 0;
    toReturn->curState = 0;

    // update global heap data
    objectManager->nextHeapObjID++;
    if (objectManager->nextHeapObjID == -1) {
        objectManager->nextHeapObjID = 0;
    }
    validPool->curSlotsUsed++;
    if (validPool->maxSlotsUsed < validPool->curSlotsUsed) {
        validPool->maxSlotsUsed = validPool->curSlotsUsed;
    }

    // zero out memory for remaining object data
    ClearMemory((u32*)toReturn + 14, (s32)(validPool->heapSlotSize - 0x38) / 4);

    return toReturn;
}
