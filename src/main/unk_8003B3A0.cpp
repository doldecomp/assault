extern "C" int printf(const char *, ...);
#include <dolphin/types.h>

extern "C" {


extern f32 lbl_80385B00;
extern u32 lbl_80385B1C;
extern u32 lbl_80385B20;
extern u32 lbl_80385B24;
extern u32 lbl_80385B28;
extern f32 lbl_80385AA8[];

f32 fn_8015ECE4(const void *v);
f64 __frsqrte(f64);
f32 fn_8015EFD0(s32 angle);
f32 fn_8015F068(s32 angle);
s32 fn_8015F1BC(f32 y, f32 x);
u32 fn_8015F430(void);
f64 fn_801FFD40(f64 x, f64 y);
void fn_80160030(void *ptr);
u32 fn_8015FFD4(u32 size);
u32 fn_801752A4(void);


u32 lbl_80385D28;
u32 lbl_80385D2C;
u32 lbl_80385D30[2];

extern const char lbl_8020A448[0x28] = "%s: REMAINING_PACKET:%d(%xH) TASK:'%s'\n";

static const f32 sHalf = 0.5f;
static const f32 sFullRange = 32768.0f;
static const f32 sHalfRange = 16384.0f;
static const f32 sOne = 1.0f;
static const f64 sIntToFloatBias = 4503601774854144.0;
static const f64 sHalfDouble = 0.5;
static const f64 sThreeDouble = 3.0;
static const f32 sZero = 0.0f;
static const f32 sNegativeOne = -1.0f;



// TODO: add to some sort of math header/library
struct Vec2 {
    f32 x;
    f32 y;
};


// TODO: add to some sort of math header/library
struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};


// TODO: add to some sort of math header/library
struct I32Vec3 {
    s32 x;
    s32 y;
    s32 z;
};


// TODO: add to some sort of math header/library
struct MixedVec3 {
    s32 x;
    s32 y;
    f32 z;
};


// TODO: add to some sort of math header/library
struct AngleSrc {
    s32 angleX;
    s32 angleY;
    f32 scale;
};


// TODO: add to some sort of math header/library
struct S16Angles {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
    s16 e;
    s16 f;
    s16 g;
    s16 h;
    s16 i;
    s16 j;
};


// TODO: add to some sort of math header/library
struct VecAngles {
    s32 x;
    s32 y;
    f32 z;
};


struct VecAnglesOut {
    s16 x;
    s16 y;
    s16 z;
    u8 pad[2];
    s32 a;
    s32 b;
};

// TODO: determine where these belong
typedef struct GameObj GameObj;
typedef void (*ObjectCallback)(GameObj *);
struct GameObj {
    u32 id;
    u8 unk_04;
    u8 unk_05;
    u16 flags;
    u16 childCount;
    u16 blockSize;
    u8 poolIndex;
    u8 depth;
    u8 unk_0E[2];
    GameObj *parent;
    GameObj *prev;
    GameObj *next;
    const char *name;
    ObjectCallback update;
    ObjectCallback draw;
    ObjectCallback free;
    ObjectCallback timing;
    u32 unk_30;
    u32 unk_34;
};
struct ObjectPool {
    void *base;
    GameObj *firstFree;
    GameObj *lastFree;
    u32 blockSize;
    u32 maxCount;
    u32 used;
    u32 highWater;
};
struct ObjectArena {
    GameObj *head;
    GameObj *tail;
    u32 serial;
    ObjectPool pools[4];
};

// TODO: add these to some sort of math header/library
static inline f32 Ease(f32 t, s32 mode) {
    f32 s;
    f32 x;
    switch (mode) {
    case 0:
        return t;
    case 1:
        return sHalf * fn_8015F068((s32) (sFullRange * t - sHalfRange)) + sHalf;
    case 2:
        return fn_8015F068((s32) (sHalfRange * t));
    case 3:
        if (t > sHalf) {
            s = sOne - fn_8015F068((s32) (sFullRange * t - sHalfRange));
            x = sOne - s * s;
        } else {
            s = sOne + fn_8015F068((s32) (sFullRange * t - sHalfRange));
            x = s * s - sOne;
        }
        return sHalf * x + sHalf;
    case 4:
        s = sOne - fn_8015F068((s32) (sHalfRange * t));
        return sOne - s * s;
    case 5:
        if (t > sHalf) {
            s = sOne - fn_8015F068((s32) (sFullRange * t - sHalfRange));
            x = sOne - s * s * s;
        } else {
            s = sOne + fn_8015F068((s32) (sFullRange * t - sHalfRange));
            x = s * s * s - sOne;
        }
        return sHalf * x + sHalf;
    case 6:
        s = sOne - fn_8015F068((s32) (sHalfRange * t));
        return sOne - s * s * s;
    default:
        return sOne;
    }
}


void fn_8003B3A0(Vec2 *out, Vec2 *from, Vec2 *to, f32 t, s32 mode) {
    f32 e = Ease(t, mode);
    out->x = from->x + (to->x - from->x) * e;
    out->y = from->y + (to->y - from->y) * e;
}

void fn_8003B5A8(I32Vec3 *out, I32Vec3 *from, I32Vec3 *to, f32 t, s32 mode) {
    f32 e = Ease(t, mode);
    out->x = (s32) ((f32) from->x + (f32) ((((to->x - from->x) + 0x8000) & 0xFFFF) - 0x8000) * e);
    out->y = (s32) ((f32) from->y + (f32) ((((to->y - from->y) + 0x8000) & 0xFFFF) - 0x8000) * e);
    out->z = (s32) ((f32) from->z + (f32) ((((to->z - from->z) + 0x8000) & 0xFFFF) - 0x8000) * e);
}

void fn_8003B898(Vec3 *out, Vec3 *from, Vec3 *to, f32 t, s32 mode) {
    f32 e = Ease(t, mode);
    out->x = from->x + (to->x - from->x) * e;
    out->y = from->y + (to->y - from->y) * e;
    out->z = from->z + (to->z - from->z) * e;
}

void fn_8003BAB4(MixedVec3 *out, MixedVec3 *from, MixedVec3 *to, f32 t, s32 mode) {
    f32 e = Ease(t, mode);
    out->x = (s32) ((f32) from->x + (f32) (to->x - from->x) * e);
    out->y = (s32) ((f32) from->y + (f32) (to->y - from->y) * e);
    out->z = from->z + (to->z - from->z) * e;
}

s32 fn_8003BD40(s32 from, s32 to, f32 t, s32 mode) {
    f32 e = Ease(t, mode);
    return (s32) ((f32) from + (f32) ((((to - from) + 0x8000) & 0xFFFF) - 0x8000) * e);
}

s32 fn_8003BF68(s32 from, s32 to, f32 t, s32 mode) {
    f32 e = Ease(t, mode);
    return (s32) ((f32) from + (f32) (to - from) * e);
}

f32 fn_8003C180(f32 from, f32 to, f32 t, s32 mode) {
    f32 e = Ease(t, mode);
    return from + (to - from) * e;
}

f32 fn_8003C370(f32 start, f32 end, f32 p0, f32 p1, f32 value) {
    f32 x;
    f32 a;
    f32 dist;
    f32 sign;
    f32 range;
    f32 b;
    f32 ratio;

    if (value >= sZero) {
        sign = sOne;
    } else {
        sign = sNegativeOne;
        value = -value;
    }
    if (value <= start) {
        return sZero;
    }
    if (end < start) {
        end = value;
    }
    range = end - start;
    dist = value - start;
    if (range <= sZero) {
        return dist * sign;
    }
    if (p0 != p1) {
        a = (f32) fn_801FFD40(sOne - p1, lbl_80385B00);
        ratio = dist / range;
        if (ratio >= sOne) {
            x = dist * a;
        } else {
            b = (f32) fn_801FFD40(sOne - p0, lbl_80385B00);
            x = dist * ((a - b) * ratio + b);
        }
    } else {
        a = (f32) fn_801FFD40(sOne - p1, lbl_80385B00);
        x = dist * a;
    }
    if (x > range) {
        x = range;
    }
    return sign * (dist - x);
}

static inline s32 MyFpClassify(f32 x) {
    union {
        f32 f;
        s32 i;
    } bits;
    bits.f = x;
    switch (bits.i & 0x7f800000) {
    case 0x7f800000:
        if (bits.i & 0x007fffff) {
            return 1;
        }
        return 2;
    case 0:
        if (bits.i & 0x007fffff) {
            return 5;
        }
        return 3;
    default:
        return 4;
    }
}

static inline f32 MySqrt(f32 x) {
    if (x > sZero) {
        f64 guess = __frsqrte((f64) x);
        guess = sHalfDouble * guess * (sThreeDouble - guess * guess * x);
        guess = sHalfDouble * guess * (sThreeDouble - guess * guess * x);
        guess = sHalfDouble * guess * (sThreeDouble - guess * guess * x);
        return (f32) (x * guess);
    }
    if (x < sZero) {
        return lbl_80385AA8[0];
    }
    if (MyFpClassify(x) == 1) {
        return lbl_80385AA8[0];
    }
    return x;
}

void fn_8003C4D4(S16Angles *out, Vec3 *v) {
    f32 len = MySqrt(v->x * v->x + v->z * v->z);
    out->a = (s16) fn_8015F1BC(-v->y, len);
    out->b = (s16) fn_8015F1BC(v->x, v->z);
    out->c = 0;
}

void fn_8003C614(VecAngles *out, Vec3 *v) {
    out->x = fn_8015F1BC(v->x, v->z);
    f32 len = MySqrt(v->x * v->x + v->z * v->z);
    out->y = fn_8015F1BC(v->y, len);
    out->z = fn_8015ECE4(v);
}

void fn_8003C754(Vec3 *out, AngleSrc *src) {
    f32 c = fn_8015EFD0(src->angleY);
    out->y = src->scale * fn_8015F068(src->angleY);
    out->x = c * (src->scale * fn_8015F068(src->angleX));
    out->z = c * (src->scale * fn_8015EFD0(src->angleX));
}

f32 fn_8003C7E8(f32 x) {
    f32 v = x;
    v += sHalf;
    f32 f = (f32) (s32) v;
    v = v - f;
    if (v < sZero) {
        v = sOne + v;
    }
    return v - sHalf;
}

f32 fn_8003C844(f32 x) {
    f32 f = (f32) (s32) x;
    x = x - f;
    if (x < sZero) {
        x = sOne + x;
    }
    return x;
}

f32 fn_8003C890(f32 x) {
    return (f32) (s32) x;
}

f32 fn_8003C8C4(f32 x) {
    return x - (f32) (s32) x;
}

s32 fn_8003C8FC(void) {
    if ((fn_8015F430() & 0x00000080) != 0) {
        return -1;
    }
    return 1;
}

f32 fn_8003C92C(f32 a, f32 b) {
    f32 ratio = (f32) (s32) (fn_8015F430() & 0x7fff) / sFullRange;
    return a + ratio * (b - a);
}

s32 fn_8003C9A4(s32 min, s32 max) {
    return min + ((max + 1 - min) * (s32) (fn_8015F430() & 0x7fff)) / 0x8000;
}

GameObj *fn_8003C9F8(GameObj *obj) {
    if (obj == 0) {
        return obj;
    }
    u8 depth = obj->depth;
    do {
        obj = obj->next;
        if (obj == 0) {
            return obj;
        }
    } while ((s32) depth < (s32) obj->depth);
    return obj;
}

/* .sdata2 string pool entries; defined here so they are emitted after the
 * numeric pool constants above:
 *   0x803874D8  0x6  char "Error"   (lbl_803874D8)
 *   0x803874E0  0x8  char "Warning" (lbl_803874E0)
 *   0x803874E8  0x5  char "NULL"    (lbl_803874E8)
 */
const char lbl_803874D8[6] = "Error";
const char lbl_803874E0[8] = "Warning";
const char lbl_803874E8[5] = "NULL";

void fn_8003CA20(GameObj *obj) {
    if (obj == 0) {
        return;
    }
    u8 depth = obj->depth;
    do {
        if (obj->timing != 0 && (obj->flags & 1) != 0) {
            obj->timing(obj);
            u32 ts = fn_801752A4();
            if ((s32) ts > (s32) lbl_80385D28) {
                lbl_80385B28 = lbl_80385D28;
                lbl_80385D28 = ts;
                if (lbl_80385B1C != 0) {
                    if (lbl_80385D2C != 0) {
                        lbl_80385D2C = 0;
                    } else {
                        lbl_80385D30[0]++;
                        if (lbl_80385D30[0] >= lbl_80385B20) {
                            lbl_80385B1C = 0;
                            lbl_80385D30[0] = 0;
                        }
                    }
                }
            }
            if (ts < lbl_80385B24) {
                lbl_80385B1C = 1;
                lbl_80385D2C = 1;
                const char *label = ((s32) ts < 0) ? lbl_803874D8 : lbl_803874E0;
                printf(lbl_8020A448, label, ts, ts, obj->name);
            }
            lbl_80385D28 = ts;
        }
        obj = obj->next;
    } while (obj != 0 && (s32) depth < (s32) obj->depth);
}

static inline GameObj *TraverseChildren(GameObj *obj) {
    GameObj *last = obj;
    if (obj != 0 && obj->childCount != 0) {
        s32 childDepth = obj->depth;
        obj = obj->next;
        while (obj != 0 && childDepth < (s32) obj->depth) {
            if (obj->draw != 0) {
                obj->draw(obj);
            }
            last = obj;
            obj = obj->next;
        }
    }
    return last;
}


void fn_8003CB48(GameObj *obj, u32 paused) {
    if (obj == 0) {
        return;
    }
    u8 depth = obj->depth;
    do {
        if (obj->update != 0 && (obj->flags & 0x8000) == 0 && paused == 0) {
            obj->update(obj);
        }
        if (obj->draw != 0) {
            obj->draw(obj);
        }
        if ((obj->flags & 0x4000) != 0) {
            obj = TraverseChildren(obj);
        }
        obj = obj->next;
    } while (obj != 0 && (s32) depth < (s32) obj->depth);
}

void fn_8003CC58(GameObj *obj, u32 paused) { // NOTE: this is where each game object's update callback gets called
    if (obj == 0) {
        return;
    }
    u8 depth = obj->depth;
    do {
        if (obj->update != 0 && (obj->flags & 0x8000) == 0 && paused == 0) {
            obj->update(obj);
        }
        if (obj->draw != 0) {
            obj->draw(obj);
        }
        if (obj->timing != 0 && (obj->flags & 1) != 0) {
            obj->timing(obj);
            u32 ts = fn_801752A4();
            if ((s32) ts > (s32) lbl_80385D28) {
                lbl_80385B28 = lbl_80385D28;
                lbl_80385D28 = ts;
                if (lbl_80385B1C != 0) {
                    if (lbl_80385D2C != 0) {
                        lbl_80385D2C = 0;
                    } else {
                        lbl_80385D30[0]++;
                        if (lbl_80385D30[0] >= lbl_80385B20) {
                            lbl_80385B1C = 0;
                            lbl_80385D30[0] = 0;
                        }
                    }
                }
            }
            if (ts < lbl_80385B24) {
                lbl_80385B1C = 1;
                lbl_80385D2C = 1;
                const char *label = ((s32) ts < 0) ? lbl_803874D8 : lbl_803874E0;
                printf(lbl_8020A448, label, ts, ts, obj->name);
            }
            lbl_80385D28 = ts;
        }
        if ((obj->flags & 0x4000) != 0) {
            obj = TraverseChildren(obj);
        }
        obj = obj->next;
    } while (obj != 0 && (s32) depth < (s32) obj->depth);
}

void fn_8003CE38(GameObj *obj, u32 enableHigh, u32 enableChildren) {
    if (enableHigh != 0) {
        obj->flags |= 0x8000;
    } else {
        obj->flags &= ~0x8000;
    }
    if (enableChildren != 0) {
        obj->flags |= 0x4000;
    } else {
        obj->flags &= ~0x4000;
    }
}

/* Shared inline helper: return node's pool, invoke its free callback and push
 * it onto that pool's free list. */
static inline ObjectPool *Object_PushFreeList(ObjectArena *arena, GameObj *node) {
    ObjectPool *pool = &arena->pools[node->poolIndex];
    if (node->free != 0) {
        node->free(node);
    }
    pool->lastFree->next = node;
    pool->lastFree = node;
    return pool;
}

s32 fn_8003CE84(ObjectArena *arena, GameObj *obj) {
    if (obj == 0) {
        return 0;
    }
    if (obj->id == (u32) -1) {
        return 0;
    }
    GameObj *node = obj->next;
    while (node != 0 && obj->depth < node->depth) {
        if (node->id != (u32) -1) {
            ObjectPool *pool = Object_PushFreeList(arena, node);
            if (node->prev != 0) {
                node->prev->next = node->next;
                if (node->parent != 0) {
                    node->parent->childCount--;
                }
            } else {
                arena->head = node->next;
            }
            if (node->next != 0) {
                node->next->prev = node->prev;
            } else {
                arena->tail = node->prev;
            }
            pool->used--;
            node->id = (u32) -1;
            node->draw = 0;
            node->timing = 0;
        }
        node = node->next;
    }
    return 1;
}

s32 fn_8003CFD0(ObjectArena *arena, GameObj *obj) {
    if (obj == 0) {
        return 0;
    }
    if (obj->id == (u32) -1) {
        return 0;
    }
    if (obj->childCount == 0) {
        ObjectPool *pool = Object_PushFreeList(arena, obj);
        if (obj->prev != 0) {
            obj->prev->next = obj->next;
            if (obj->parent != 0) {
                obj->parent->childCount--;
            }
        } else {
            arena->head = obj->next;
        }
        if (obj->next != 0) {
            obj->next->prev = obj->prev;
        } else {
            arena->tail = obj->prev;
        }
        pool->used--;
        obj->id = (u32) -1;
        obj->draw = 0;
        obj->timing = 0;
    } else {
        ObjectPool *pool = Object_PushFreeList(arena, obj);
        if (obj->prev != 0) {
            obj->prev->next = obj->next;
            if (obj->parent != 0) {
                obj->parent->childCount--;
            }
        } else {
            arena->head = obj->next;
        }
        obj->next->prev = obj->prev;
        s32 remaining;
        GameObj *parent;
        GameObj *child;
        child = obj;
        parent = obj->parent;
        remaining = obj->childCount;
        while (remaining != 0) {
            child = child->next;
            if (child->parent == obj) {
                child->parent = parent;
                if (parent != 0) {
                    parent->childCount++;
                }
            }
            remaining = remaining + (s32) child->childCount - 1;
        }
        pool->used--;
        obj->id = (u32) -1;
        obj->draw = 0;
        obj->timing = 0;
    }
    return 1;
}
static inline ObjectPool *FindObjectPool(ObjectArena *arena, s16 size) {
    for (s32 i = 0; i < 4; i++) {
        ObjectPool *p = &arena->pools[i];
        if (p->blockSize >= size && p->maxCount > p->used) {
            return p;
        }
    }
    return 0;
}

static inline void ZeroMemory(u32 *p, s32 words) {
    while (words-- > 0) {
        *p++ = 0;
    }
}

GameObj *fn_8003D1D4(ObjectArena *arena, GameObj *parent, s32 childIndex, s16 size) {
    if (parent != 0 && parent->id == (u32) -1) {
        return 0;
    }
    ObjectPool *pool = FindObjectPool(arena, size);
    if (pool == 0) {
        return 0;
    }
    GameObj *node = pool->firstFree;
    pool->firstFree = node->next;
    GameObj *prev;
    if (parent != 0) {
        if (childIndex < 0) {
            childIndex = (s32) parent->childCount + childIndex + 1;
            if (childIndex < 0) {
                childIndex = 0;
            }
        } else if (childIndex > (s32) parent->childCount) {
            childIndex = parent->childCount;
        }
        prev = parent;
        while (childIndex != 0) {
            prev = prev->next;
            childIndex = childIndex + (s32) prev->childCount - 1;
        }
        node->next = prev->next;
        prev->next = node;
        if (node->next != 0) {
            node->next->prev = node;
        } else {
            arena->tail = node;
        }
        parent->childCount++;
    } else {
        GameObj *p;
        node->next = p = 0;
        if (arena->head == 0) {
            arena->head = node;
            arena->tail = node;
        } else {
            p = arena->tail;
            p->next = node;
            arena->tail = node;
        }
        prev = p;
    }
    node->id = arena->serial;
    node->unk_04 = 0;
    node->unk_05 = 0;
    node->flags = 0;
    node->childCount = 0;
    if (parent != 0) {
        node->depth = parent->depth + 1;
    } else {
        node->depth = 0;
    }
    node->parent = parent;
    node->prev = prev;
    node->name = lbl_803874E8;
    node->update = 0;
    node->draw = 0;
    node->free = 0;
    node->timing = 0;
    node->unk_30 = 0;
    node->unk_34 = 0;
    arena->serial++;
    if (arena->serial == (u32) -1) {
        arena->serial = 0;
    }
    pool->used++;
    if (pool->highWater < pool->used) {
        pool->highWater = pool->used;
    }
    ZeroMemory((u32 *) ((u8 *) node + 0x38), (s32) (pool->blockSize - 0x38) / 4);
    return node;
}

static inline void InitPool(ObjectArena *arena, s32 index, void *mem, u32 blockSize, u32 count) {
    arena->pools[index].base = mem;
    GameObj *block = (GameObj *) mem;
    arena->pools[index].firstFree = block;
    for (u32 j = 0; j < count; j++) {
        block = (GameObj *) ((u8 *) mem + j * blockSize);
        block->id = (u32) -1;
        block->blockSize = (u16) blockSize;
        block->poolIndex = (u8) index;
        block->next = (GameObj *) ((u8 *) mem + (j + 1) * blockSize);
    }
    block->next = 0;
    arena->pools[index].lastFree = block;
    arena->pools[index].blockSize = blockSize;
    arena->pools[index].maxCount = count - 1;
    arena->pools[index].used = 0;
    arena->pools[index].highWater = 0;
}

static inline void *InitOnePool(ObjectArena *arena, s32 index, const u32 *table) {
    u32 count = table[1];
    u32 blockSize = table[0];
    void *mem;
    if (blockSize < 0x38 || count <= 1) {
        mem = 0;
    } else {
        mem = (void *) fn_8015FFD4((blockSize * count + 0x1f) & ~0x1f);
        if (mem == 0) {
            mem = 0;
        } else {
            InitPool(arena, index, mem, blockSize, count);
        }
    }
    return mem;
}

s32 fn_8003D47C(ObjectArena *arena, const u32 *table) {
    void *allocations[4];
    s32 countPools = 0;
    arena->head = 0;
    arena->tail = 0;
    arena->serial = 0;
    while (countPools < 4) {
        void *mem = InitOnePool(arena, countPools, table);
        allocations[countPools] = mem;
        if (allocations[countPools] == 0) {
            for (s32 j = 0; j < countPools; j++) {
                fn_80160030(allocations[j]);
            }
            return 0;
        }
        table += 2;
        countPools++;
    }
    return 1;
}

}
