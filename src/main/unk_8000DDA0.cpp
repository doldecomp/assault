#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/vi.h>
#include <dolphin/base/PPCArch.h>

typedef struct unk_802991A0 {
    f32 unk_00[3];
    u8 unk_0C[4];
    u8 unk_10[0x400];
    OSStopwatch unk_410;
} unk_802991A0;

typedef struct unk_80298F40 {
    u8 unk_00[0x260];
    unk_802991A0 unk_260;
} unk_80298F40;

typedef struct unk_80385B2C {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
} unk_80385B2C;

extern "C" {

void fn_800C939C(void);
void fn_80173C4C(u32 a, u32 b, u32 c, u32 d);
void fn_80174818(u32 width, u32 height, u32 mode, u32 a, u32 b);
u32 fn_801776B8(void);
void fn_80016BD8(void);
void fn_801945A0(void);
void fn_80194650(void);
void fn_8001EBA0(void);
void fn_80174078(u32 a, u32 b, u32 c);
void fn_80160A38(s32 a, u32 b);
void fn_8017A648(u32 a, u32 b);
void fn_8017A6CC(void);
void fn_8015CCF8(void *ptr);
void fn_80018774(void);
void fn_8017703C(f32 x1, f32 y1, f32 x2, f32 y2, f32 x3, f32 y3);
void fn_80176098(f32 x, f32 y, f32 z, f32 w);
void fn_801761A8(f32 f);
void fn_80176218(s32 n);
void fn_801759C0(void);
void fn_80175CCC(void);
void fn_80175910(void *callback, void *data);
void fn_801751B4(void (*callback)(void));
void fn_801751AC(u32 value);
void fn_8003AF6C(void);
void fn_800167FC(void);
void fn_80015E80(void);
u32 fn_8015FFD4(u32 size);
void fn_80017EDC(void);
void fn_800685DC(void);
void fn_8001957C(void);
void fn_80177900(u32 a, u32 b);
void fn_800A7208(s32 arg);
void fn_801263F8(void);
void fn_8001D968(void);
void fn_8001CD30(void);
void fn_8009FD7C(void);
void fn_801811D0(void);
u8 *fn_801815DC(s32 arg);
void fn_801775E4(void);
void fn_800168CC(void);
void fn_800A7204(void);
u32 fn_800A0984(s32 a, s32 b);
void fn_8009FDCC(s32 arg);
void fn_800A012C(s32 arg);
void fn_800D373C(u32 arg);
void fn_8001A24C(void);
s32 fn_8001A128(void);
void fn_80017958(s32 arg);
void fn_8000EBAC(s32 arg);
void fn_800A2144(void);
void fn_80016744(void);
void fn_80126188(void);
void fn_8003AEB0(void);
void fn_80015E8C(void);
void fn_80177604(void);
u32 fn_801752A4(void);
void fn_8018A450(s32 arg);
void fn_8009FA68(void);
void fn_800A0838(void);
void fn_800A2124(void);
s32 fn_800A16AC(void);
void fn_800A16B4(s32 arg);
void fn_800A0EEC(s32 a, s32 b, s32 c, s32 d, f32 f1, f32 f2, f32 f3, f32 f4);

extern OSStopwatch lbl_802995B0;
extern u8 lbl_8029A8B0[];
extern u8 lbl_802A2D0C[];
extern u8 g_GameState[];
extern s8 lbl_80386940;

f32 lbl_8021CF00[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

u8 lbl_80298F40[0x260];

s32 lbl_80385120[2] = { 0x300000, 0 };

u32 lbl_80385AE0;
u32 lbl_80385AE4;
u32 lbl_80385AE8;
u32 lbl_80385AEC;
u32 lbl_80385AF0;
s32 lbl_80385AF4[1];
f32 lbl_80385AF8;
volatile s32 lbl_80385AFC;
f32 lbl_80385B00;
u32 lbl_80385B04;
f32 lbl_80385B08;
u32 lbl_80385B0C;
u32 lbl_80385B10;
u32 lbl_80385B14;
f32 lbl_80385B18;
u32 lbl_80385B1C;
u32 lbl_80385B20;
u32 lbl_80385B24;
u32 lbl_80385B28;
volatile u8 lbl_80385B2C;
u32 lbl_80385B30;
u32 lbl_80385B34;
u32 lbl_80385B38;
u32 lbl_80385B3C;
s32 lbl_80385B40;
u32 lbl_80385B44;
s32 lbl_80385B48;
u32 lbl_80385B4C;
f32 lbl_80385B50;
u32 lbl_80385B54;
s32 lbl_80385B58;
s32 lbl_80385B5C;
s32 lbl_80385B60;
f32 lbl_80385B64;
f32 lbl_80385B68;
f32 lbl_80385B6C;
u8 lbl_80385B70;
u32 lbl_80385B74;
u32 lbl_80385B78;
u32 lbl_80385B7C;
s8 lbl_80385B80;
s8 lbl_80385B81;
s8 lbl_80385B82;
s16 lbl_80385B84;
u32 lbl_80385B88[2];
u32 lbl_80385B90[2];

void fn_8000E72C(void);
void fn_8000EB88(void);

void fn_8000DDA0(void) {
    fn_801752A4();
    lbl_80385B1C = 1;
}

void fn_8000DDC8(u32 *out) {
    if (lbl_80385B38 != 0) {
        *out = (u32)OSCheckStopwatch(&lbl_802995B0) - lbl_80385B3C;
        lbl_80385B38 = 0;
        fn_800A2124();
    }
}

void fn_8000DE20(u32 retraceCount) {
    lbl_80385AE0++;
    lbl_80385AEC += 0x444;
    if (lbl_80385B40 > -0x444)
        lbl_80385B40 -= 0x444;
    if (++lbl_80385B48 >= 0x3C) {
        lbl_80385B4C = lbl_80385B44;
        lbl_80385B48 = 0;
        lbl_80385B44 = 0;
    }
    lbl_80385B50 += 16.666666f;
}

int main(void) {
    unk_80298F40 *workspace = (unk_80298F40 *)&lbl_80298F40;
    unk_802991A0 *state = &workspace->unk_260;

    fn_800C939C();
    lbl_80386940 = 0;
    if ((OSGetResetCode() >> 31) != 0 || OSGetResetCode() == 1) {
        if (OSGetProgressiveMode() != 0 && VIGetDTVStatus() != 0) {
            OSSetProgressiveMode(1);
            fn_80173C4C(0x508, 0, 0, 0);
            VISetBlack(1);
            VIFlush();
            fn_80174818(0x280, 0x1C0, 8, 0, 0);
        } else {
            OSSetProgressiveMode(0);
            fn_80173C4C(0x534, 0, 0, 0);
            VISetBlack(1);
            VIFlush();
            fn_80174818(0x280, 0x1C0, 6, 1, 0);
        }
        lbl_80385B80 = 0;
    } else {
        fn_80173C4C(0x534, 0, 0, 0);
        VISetBlack(1);
        VIFlush();
        fn_80174818(0x280, 0x1C0, 6, 1, 0);
        lbl_80385B80 = 1;
    }
    VISetBlack(1);
    VIFlush();
    DVDSetAutoFatalMessaging(1);
    PPCMthid0(PPCMfhid0() | 0x200);
    if (fn_801776B8() >= 0x1800000)
        lbl_80385B54 = 1;
    fn_80016BD8();
    fn_801945A0();
    fn_80194650();
    fn_8001EBA0();
    fn_80174078(0x300000, 0x800, 0x800);
    fn_80160A38(-1, 0x800);
    fn_8017A648(0x500000, 0x400);
    fn_8017A6CC();
    fn_8015CCF8(state->unk_10);
    fn_80018774();

    for (int i = 0; i < 2; i++) {
        fn_8017703C(0.0f, 0.0f, 640.0f, 448.0f, 0.0f, 1.0f);
        fn_80176098(state->unk_00[0], state->unk_00[1],
                    state->unk_00[1], 1.0f);
        fn_801761A8(1.0f);
        fn_80176218(3);
        fn_801759C0();
    }
    fn_80175910((void *)fn_8000DDC8, &lbl_80385B34);
    fn_801751B4(fn_8000DDA0);
    fn_801751AC(0x2000);
    lbl_80385B90[0] = 0;
    fn_8003AF6C();
    OSInitStopwatch(&workspace->unk_260.unk_410, "CPU");
    OSStartStopwatch(&workspace->unk_260.unk_410);
    fn_800167FC();
    fn_80015E80();
    lbl_80385B7C = 0x634000;
    lbl_80385B74 = fn_8015FFD4(0x634000);
    lbl_80385B78 = 0;
    fn_80017EDC();
    fn_800685DC();
    fn_8001957C();
    lbl_80385B0C = 0;
    lbl_80385AE4 = 0;
    lbl_80385AE8 = 0;
    lbl_80385AE0 = 0;
    lbl_80385AEC = 0;
    lbl_80385AF4[0] = 0x1E;
    lbl_80385B04 = 0x888;
    lbl_80385AF0 = 1;
    lbl_80385B44 = 0;
    lbl_80385B48 = 0;
    lbl_80385B4C = 0;
    lbl_80385B50 = 0.0f;
    state->unk_00[0] = 0.0f;
    state->unk_00[1] = 0.0f;
    state->unk_00[2] = 0.0f;
    VISetPostRetraceCallback(fn_8000DE20);
    VIFlush();
    lbl_80385B40 = 0;
    fn_80177900(1, 2);
    fn_800A7208(0);
    fn_801263F8();
    fn_8001D968();
    fn_8001CD30();
    fn_8009FD7C();
    lbl_80385B20 = 1;
    lbl_80385B24 = 0x10000;
    lbl_80385B68 = 1.0f;
    lbl_80385B08 = 0.016666668f;
    lbl_80385B28 = 0x300000;

    do {
        fn_801811D0();
        lbl_80385B88[0] = (u32)fn_801815DC(0);
    } while (*(s32 *)(lbl_80385B88[0] + 4) == -2);

    volatile unk_80385B2C *resetState = (volatile unk_80385B2C *)&lbl_80385B2C;
    do {
        lbl_802A2D0C[6] = 2;
        fn_801775E4();
        fn_8017703C(0.0f, 0.0f, 640.0f, 448.0f, 0.0f, 1.0f);
        fn_80176098(state->unk_00[0], state->unk_00[1],
                    state->unk_00[1], 1.0f);
        fn_801761A8(1.0f);
        fn_80176218(1);
        fn_800168CC();
        switch (lbl_80385B81) {
        case 0:
            if (++lbl_80385B84 > 10) {
                lbl_80385B81 = lbl_80385B81 + 1;
            } else {
                break;
            }
        case 1:
            if (lbl_80385B80 != 0) {
                if (VIGetDTVStatus() != 0 &&
                    (OSGetProgressiveMode() != 0 ||
                     (*(u32 *)(lbl_8029A8B0 + 8) & 0x200) != 0)) {
                    fn_800A7208(0);
                    lbl_80385B81 = 2;
                    lbl_80385B82 = 1;
                } else {
                    lbl_80385B81 = 5;
                }
                OSSetProgressiveMode(0);
            } else {
                lbl_80385B81 = 5;
            }
            VISetBlack(0);
            VIFlush();
            break;
        case 2:
            if ((*(u32 *)(lbl_8029A8B0 + 0x10) & 0x100) != 0) {
                if (lbl_80385B82 != 0) {
                    OSSetProgressiveMode(1);
                    fn_80174818(0x280, 0x1C0, 8, 0, 0);
                    lbl_80385B84 = 0x12C;
                    lbl_80385B81 = 3;
                } else {
                    OSSetProgressiveMode(0);
                    lbl_80385B84 = 0x12C;
                    lbl_80385B81 = 4;
                }
            } else {
                if (fn_800A0984(0, 1) != 0 || fn_800A0984(0, 2) != 0)
                    lbl_80385B82 = 1 - lbl_80385B82;
            }
            fn_8009FDCC(lbl_80385B82);
            break;
        case 3:
            if (--lbl_80385B84 == 0 ||
                (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x100) != 0) {
                fn_800A7204();
                lbl_80385B81 = 5;
            } else {
                fn_800A012C(1);
            }
            break;
        case 4:
            if (--lbl_80385B84 == 0 ||
                (*(u32 *)(lbl_8029A8B0 + 0x10) & 0x100) != 0) {
                fn_800A7204();
                lbl_80385B81 = 5;
            } else {
                fn_800A012C(0);
            }
            break;
        case 5:
            fn_800D373C(lbl_80385B74);
            lbl_80385B81 = lbl_80385B81 + 1;
            break;
        case 6:
            fn_8001A24C();
            if (fn_8001A128() <= 0) {
                fn_8001A24C();
                lbl_80385B81 = lbl_80385B81 + 1;
            }
            break;
        case 7:
            fn_80017958(0);
            lbl_80385B81 = lbl_80385B81 + 1;
            break;
        case 8:
            fn_8001A24C();
            if (fn_8001A128() <= 0) {
                fn_8001A24C();
                fn_8000EB88();
                lbl_80385B81 = lbl_80385B81 + 1;
            }
            break;
        default: {
            lbl_80385B3C = (u32)OSCheckStopwatch(&workspace->unk_260.unk_410);
            lbl_80385B38 = 1;
            fn_800A2144();
            fn_80016744();
            fn_80126188();
            fn_8003AEB0(); // <- NOTE: this sets the frame delta, timers, and calls the objects updater
            lbl_80385B30 = (u32)OSCheckStopwatch(&workspace->unk_260.unk_410) - lbl_80385B3C;
            fn_80015E8C();
            break;
        }
        }
        fn_80177604();
        {
            u32 frameTimestamp = fn_801752A4();
            if (lbl_80385120[0] > (s32)frameTimestamp)
                lbl_80385120[0] = (s32)frameTimestamp;
        }
        fn_8018A450((s32)lbl_80385B50);
        lbl_80385B50 = 0.0f;
        fn_801775E4();
        fn_8000E72C();
        fn_8009FA68();
        fn_800A0838();
        fn_80177604();
        if (lbl_80385AF0 != 0) {
            while (lbl_80385B40 > 0)
                VIWaitForRetrace();
            if (lbl_80385B70 != 0)
                fn_80175CCC();
            else
                fn_801759C0();
            lbl_80385B44++;
        } else {
            if (lbl_80385B70 != 0)
                fn_80175CCC();
            else
                fn_801759C0();
            lbl_80385B44++;
        }
        lbl_80385AE8++;
        lbl_80385B40 += lbl_80385B04;
        {
            s32 resetButton = OSGetResetButtonState();
            if (lbl_80385B2C == 1) {
                if (resetButton == 0 && (resetState->unk_01 & 2) == 0)
                    resetState->unk_02 = 1;
            } else {
                lbl_80385B2C = (u8)resetButton;
            }
        }
        {
            u8 comboState = resetState->unk_02;
            for (int i = 0; i < 4; i++) {
                if (comboState == 0) {
                    if ((*(s32 *)(lbl_8029A8B0 + i * 0x98 + 8) & 0xFFFF) == 0x1600) {
                        lbl_8021CF00[i] += lbl_80385B08;
                        if (lbl_8021CF00[i] >= 0.5f)
                            comboState = 1;
                    } else {
                        lbl_8021CF00[i] = 0.0f;
                    }
                }
            }
            resetState->unk_02 = comboState;
            if (comboState == 0)
                continue;
        }
        if (resetState->unk_01 != 0)
            continue;
        VISetBlack(1);
        VIFlush();
        for (int j = 0; j < 10; j++) {
            fn_8017703C(0.0f, 0.0f, 640.0f, 448.0f, 0.0f, 1.0f);
            fn_80176098(state->unk_00[0], state->unk_00[1],
                        state->unk_00[1], 1.0f);
            fn_801761A8(1.0f);
            fn_80176218(3);
            fn_801759C0();
        }
        OSResetSystem(0, 1, 0);
    } while (1);
    return 0;
}

void fn_8000E72C(void) {
    if (lbl_80385B58 != 0 || lbl_80385B5C != 0 || lbl_80385B60 != 0) {
        s8 savedOverlayFlag = fn_800A16AC();
        fn_800A16B4(1);
        s32 fadeOutDuration = lbl_80385B58;
        if (fadeOutDuration != 0) {
            if ((*(u16 *)(g_GameState + 0x148) & 1) == 0)
                lbl_80385B64 -= lbl_80385B00;
            if (lbl_80385B64 <= 0.0f) {
                lbl_80385B6C = 1.0f;
                fn_800A0EEC(0, 0, 0x280, 0x1C0, 0.0f, 0.0f, 0.0f, 1.0f);
                lbl_80385B58 = 0;
                s32 fadeInDuration = lbl_80385B5C;
                if (fadeInDuration != 0) {
                    lbl_80385B64 = (f32)fadeInDuration;
                } else {
                    s32 holdDuration = lbl_80385B60;
                    if (holdDuration != 0)
                        lbl_80385B64 = (f32)holdDuration;
                    else
                        lbl_80385B6C = 0.0f;
                }
            } else {
                f32 fadeAlpha = 1.0f - (lbl_80385B68 +
                    ((1.0f - lbl_80385B68) * lbl_80385B64) / (f32)fadeOutDuration);
                lbl_80385B6C = fadeAlpha;
                fn_800A0EEC(0, 0, 0x280, 0x1C0, 0.0f, 0.0f, 0.0f, fadeAlpha);
            }
        } else {
            s32 fadeInDuration = lbl_80385B5C;
            if (fadeInDuration != 0) {
                if ((*(u16 *)(g_GameState + 0x148) & 1) == 0)
                    lbl_80385B64 -= lbl_80385B00;
                if (lbl_80385B64 <= 0.0f) {
                    lbl_80385B5C = 0;
                    s32 holdDuration = lbl_80385B60;
                    if (holdDuration != 0) {
                        lbl_80385B68 = 1.0f;
                        lbl_80385B64 = (f32)holdDuration;
                        fn_800A0EEC(0, 0, 0x280, 0x1C0, 0.0f, 0.0f, 0.0f, 1.0f);
                    } else {
                        lbl_80385B6C = 0.0f;
                    }
                } else {
                    fn_800A0EEC(0, 0, 0x280, 0x1C0, 0.0f, 0.0f, 0.0f, 1.0f);
                }
            } else {
                s32 holdDuration = lbl_80385B60;
                if (holdDuration != 0) {
                    if ((*(u16 *)(g_GameState + 0x148) & 1) == 0)
                        lbl_80385B64 -= lbl_80385B00;
                    if (lbl_80385B64 <= 0.0f) {
                        lbl_80385B6C = 0.0f;
                        lbl_80385B60 = 0;
                    } else {
                        f32 fadeAlpha = (lbl_80385B68 * lbl_80385B64) / (f32)holdDuration;
                        lbl_80385B6C = fadeAlpha;
                        fn_800A0EEC(0, 0, 0x280, 0x1C0, 0.0f, 0.0f, 0.0f, fadeAlpha);
                    }
                }
            }
        }
        fn_800A16B4(savedOverlayFlag);
    }
}

void fn_8000EA2C(s32 fadeOutDuration, s32 fadeInDuration, s32 holdDuration) {
    s8 savedOverlayFlag = fn_800A16AC();
    lbl_80385B58 = fadeOutDuration;
    lbl_80385B5C = fadeInDuration;
    lbl_80385B60 = holdDuration;
    fn_800A16B4(1);
    if (lbl_80385B58 != 0) {
        lbl_80385B64 = (f32)lbl_80385B58;
        lbl_80385B68 = lbl_80385B6C;
    } else if (lbl_80385B5C != 0) {
        lbl_80385B68 = 1.0f;
        lbl_80385B6C = 1.0f;
        lbl_80385B64 = (f32)lbl_80385B5C;
        fn_800A0EEC(0, 0, 0x280, 0x1C0, 0.0f, 0.0f, 0.0f, 1.0f);
    } else if (lbl_80385B60 != 0) {
        lbl_80385B64 = (f32)lbl_80385B60;
        lbl_80385B6C = lbl_80385B68;
        fn_800A0EEC(0, 0, 0x280, 0x1C0, 0.0f, 0.0f, 0.0f, 1.0f);
    } else {
        lbl_80385B6C = 0.0f;
    }
    fn_800A16B4(savedOverlayFlag);
}

void fn_8000EB88(void) {
    fn_8000EBAC(0);
}


}
