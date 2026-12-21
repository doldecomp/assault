#include <stdarg.h> // These are used by the Namco nu library
#include <string.h>

extern "C" int vsprintf(char *s, const char *format, va_list arg);

#include <dolphin/types.h>

typedef struct ObjectArenaData {
    void *head;      // +0x00
    u8 unk_04[0x78]; // +0x04
} ObjectArenaData; // Size: 0x7C

typedef struct DebugTextState {
    s32 mode;           // +0x00
    s32 x;              // +0x04
    s32 y;              // +0x08
    s32 unk_0C;         // +0x0C
    s32 homeX;          // +0x10
    s32 glyphWidth;     // +0x14
    s32 glyphHeight;    // +0x18
    s32 unk_1C;         // +0x1C
    s32 unk_20;         // +0x20
    u8 colorR;          // +0x24
    u8 colorG;          // +0x25
    u8 colorB;          // +0x26
    u8 colorA;          // +0x27
    char buffer[0x108]; // +0x28
} DebugTextState;       // Size: 0x130

extern "C" {

void fn_8003B274(s32 mode);
void fn_8003B354(void);
void fn_800951BC(void);
void fn_8003CC58(void *head, s32 arg);
void fn_8003D47C(void *arena, const u32 *poolTable);
void fn_8009F630(s32 x, s32 y);
void fn_8009F308(const char *fmt, ...);
void fn_8009F618(u8 r, u8 g, u8 b);
void fn_8009F604(s32 width, s32 height);
void fn_8015F49C(s32 x, s32 y);
void fn_8015F4EC(const char *fmt, ...);
void fn_8015F4C0(u8 r, u8 g, u8 b);
void fn_8015F4D8(s32 width, s32 height);

u8 lbl_802B2900[0x80];
DebugTextState lbl_802B2980;

extern u32 lbl_80385AE4;
extern s32 lbl_80385AF4[1];
extern f32 lbl_80385AF8;
extern volatile s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern u32 lbl_80385B04;
extern f32 lbl_80385B08;

void fn_8003AEB0(void) {
    fn_8003B274(0);
    lbl_80385AF8 = (f32) lbl_80385AF4[0];
    lbl_80385AFC = 0x3C00 / lbl_80385AF4[0];
    lbl_80385B00 = 60.0f / (f32) lbl_80385AF4[0];
    lbl_80385B04 = 0x10000 / lbl_80385AF4[0];
    lbl_80385B08 = 1.0f / (f32) lbl_80385AF4[0];
    fn_800951BC();
    lbl_80385AE4++;
    fn_8003CC58(((ObjectArenaData *) lbl_802B2900)->head, 0); // <-- NOTE: updates the objects
}

void fn_8003AF6C(void) {
    memset(lbl_802B2900, 0, sizeof(ObjectArenaData));
    fn_8003B354();
    u32 poolTable[4][2] = {
        {0x100, 0x80},
        {0x200, 0x80},
        {0x300, 0x80},
        {0x400, 0x300},
    };
    fn_8003D47C(lbl_802B2900, (const u32 *) poolTable);
    lbl_80385AF4[0] = 30;
}

void fn_8003B000(const char *fmt, ...) {
    va_list args;
    char line0[0x100];
    char line1[0x100];

    va_start(args, fmt);
    char *p = lbl_802B2980.buffer;
    p[vsprintf(p, fmt, args)] = 0;

    switch (lbl_802B2980.mode) {
    case 0:
        while (*p != 0) {
            char *q = line0;
            while (*p != '\n' && *p != 0) {
                *q = *p;
                q++;
                p++;
            }
            *q = 0;
            fn_8009F630(lbl_802B2980.x, lbl_802B2980.y);
            fn_8009F308(line0);
            if (*p == '\n') {
                p++;
                lbl_802B2980.x = lbl_802B2980.homeX;
                lbl_802B2980.y++;
            } else {
                lbl_802B2980.x += strlen(line0);
            }
        }
        break;
    case 1:
        while (*p != 0) {
            char *q = line1;
            while (*p != '\n' && *p != 0) {
                *q = *p;
                q++;
                p++;
            }
            *q = 0;
            fn_8015F49C(lbl_802B2980.x, lbl_802B2980.y);
            fn_8015F4EC(line1);
            if (*p == '\n') {
                p++;
                lbl_802B2980.x = lbl_802B2980.homeX;
                lbl_802B2980.y++;
            } else {
                lbl_802B2980.x += strlen(line1);
            }
        }
        break;
    }
}

void fn_8003B208(u8 r, u8 g, u8 b) {
    lbl_802B2980.colorR = r;
    lbl_802B2980.colorG = g;
    lbl_802B2980.colorB = b;
    switch (lbl_802B2980.mode) {
    case 0:
        fn_8009F618(r, g, b);
        break;
    case 1:
        fn_8015F4C0(r, g, b);
        break;
    }
}

void fn_8003B25C(s32 x, s32 y) {
    lbl_802B2980.homeX = x;
    lbl_802B2980.x = x;
    lbl_802B2980.y = y;
}

void fn_8003B274(s32 mode) {
    if (mode >= 2 || mode < 0) {
        return;
    }
    lbl_802B2980.mode = mode;
    lbl_802B2980.glyphWidth = 0x10;
    lbl_802B2980.glyphHeight = 0x10;
    switch (mode) {
    case 0:
        fn_8009F604(0x10, 0x10);
        break;
    case 1:
        fn_8015F4D8(0x10, 0x10);
        break;
    }
    lbl_802B2980.homeX = 0;
    lbl_802B2980.x = 0;
    lbl_802B2980.y = 0;
    lbl_802B2980.colorR = 0xFF;
    lbl_802B2980.colorG = 0xFF;
    lbl_802B2980.colorB = 0xFF;
    switch (lbl_802B2980.mode) {
    case 0:
        fn_8009F618(0xFF, 0xFF, 0xFF);
        break;
    case 1:
        fn_8015F4C0(0xFF, 0xFF, 0xFF);
        break;
    }
}

void fn_8003B354(void) {
    lbl_802B2980.homeX = 0;
    lbl_802B2980.unk_0C = 0;
    lbl_802B2980.y = 0;
    lbl_802B2980.x = 0;
    lbl_802B2980.mode = 0;
    lbl_802B2980.glyphHeight = 0;
    lbl_802B2980.glyphWidth = 0;
    lbl_802B2980.unk_20 = 0;
    lbl_802B2980.unk_1C = 0;
    lbl_802B2980.colorA = 0xFF;
    lbl_802B2980.colorB = 0xFF;
    lbl_802B2980.colorG = 0xFF;
    lbl_802B2980.colorR = 0xFF;
    lbl_802B2980.buffer[0] = 0;
}

}
