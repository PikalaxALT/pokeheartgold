#include "screen_fade_funcs.h"

#include "sys_task_api.h"

#define LOCAL_TASK_PRIORITY 1023

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    int unk_14;
    enum GFScreen screen;
} UnkStruct_02010318;

typedef struct {
    int x0;
    int y0;
    int x1;
    int y1;
} UnkStruct_020101B0;

typedef struct {
    u8 x0;
    u8 y0;
    u8 x1;
    u8 y1;
} UnkStruct_0200FD8C;

typedef struct {
    UnkStruct_020101B0 unk_00;
    UnkStruct_020101B0 unk_10;
    UnkStruct_020101B0 unk_20;
    enum GFScreen screen;
    int windowID;
    int unk_38;
    int unk_3C;
    int unk_40;
    int deferToVBlank;
    HardwareWindowSettings *unk_48;
} UnkStruct_02010EA4;

typedef struct {
    UnkStruct_0200FD8C unk_00;
    UnkStruct_0200FD8C unk_04;
    u8 windowID;
    u8 wndInside;
    u8 wndOutside;
    u8 deferToVBlank;
} UnkStruct_0200F980;

typedef struct {
    UnkStruct_02010EA4 unk_00;
    UnkStruct_02010EA4 unk_4C;
} UnkStruct_02010D94;

typedef struct {
    short unk_00[2][192];
    short wndX[2][192];
    int unk_600;
} UnkStruct_02010FC0;

typedef struct {
    UnkStruct_02010FC0 *unk_00;
    int unk_04;
    enum GFScreen screen;
} CustomHBlankWindowParam;

typedef struct {
    CustomHBlankWindowParam unk_00;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    int unk_24;
    enum HeapID heapID;
    int unk_2C;
    HardwareWindowSettings *hwSettings;
    ScreenFadeHBlanks *unk_34;
} UnkStruct_0201109C;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    u8 windowID;
    u8 wndInside;
    u8 wndOutside;
    u8 unk_0B;
} UnkStruct_0200FB7C;

typedef struct {
    CustomHBlankWindowParam hblankWndParam;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int deferToVBlank;
    HardwareWindowSettings *unk_24;
    ScreenFadeHBlanks *hblanks;
    enum HeapID heapID;
} UnkStruct_02011360;

typedef struct {
    u16 unk_00;
    u16 unk_02;
    u8 windowID;
    u8 wndInside;
    u8 wndOutside;
    u8 unk_07;
} UnkStruct_0200FC2C;

typedef struct {
    CustomHBlankWindowParam unk_00;
    int unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    int unk_24;
    HardwareWindowSettings *unk_28;
    ScreenFadeHBlanks *unk_2C;
    enum HeapID heapID;
} UnkStruct_02011568;

typedef struct {
    u16 unk_00;
    u16 unk_02;
    u8 windowID;
    u8 wndInside;
    u8 wndOutside;
    u8 unk_07;
} UnkStruct_0200FD34;

typedef struct {
    UnkStruct_020101B0 unk_00;
    UnkStruct_020101B0 unk_10;
    UnkStruct_020101B0 unk_20;
} UnkStruct_0201184C_sub1;

typedef struct {
    CustomHBlankWindowParam unk_00;
    UnkStruct_0201184C_sub1 *unk_0C;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1C;
    int unk_20;
    HardwareWindowSettings *unk_24;
    ScreenFadeHBlanks *unk_28;
    enum HeapID heapID;
} UnkStruct_0201184C;

typedef struct {
    const UnkStruct_0200FD8C *unk_00;
    const UnkStruct_0200FD8C *unk_04;
    u16 unk_08;
    u16 windowID;
    u8 wndInside;
    u8 wndOutside;
    u16 unk_0E;
} UnkStruct_02011738;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
} UnkStruct_02011C7C;

typedef struct {
    CustomHBlankWindowParam unk_00;
    UnkStruct_02011C7C unk_0C;
    int unk_18;
    int unk_1C;
    int unk_20;
    int unk_24;
    int deferToVBlank;
    enum HeapID heapID;
    HardwareWindowSettings *hwSettings;
    ScreenFadeHBlanks *hblanks;
} UnkStruct_02011AFC;

typedef struct {
    u16 unk_00;
    u16 unk_02;
    u8 wndInside;
    u8 wndOutside;
    u16 deferToVBlank;
} UnkStruct_0200FEA4;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
} UnkStruct_02011F2C;

typedef struct {
    CustomHBlankWindowParam unk_00;
    UnkStruct_02011F2C unk_0C;
    int unk_18;
    int unk_1C;
    int unk_20;
    int unk_24;
    int deferToVBlank;
    enum HeapID heapID;
    HardwareWindowSettings *hwSettings;
    ScreenFadeHBlanks *hblanks;
} UnkStruct_02011E04;

typedef struct {
    u16 unk_00;
    u16 unk_02;
    u8 wndInside;
    u8 wndOutside;
    u16 deferToVBlank;
} UnkStruct_0200FF30;

typedef struct {
    u8 unk_00[192];
    u8 unk_C0[192];
    int unk_180;
} UnkStruct_02012174;

typedef struct {
    UnkStruct_02012174 unk_00[2];
    u8 unk_308;
    u8 screen;
} UnkStruct_0201076C;

typedef struct {
    u8 y0;
    u8 y1;
    u16 direction;
} UnkStruct_0200F898;

typedef struct {
    UnkStruct_0201076C unk_00;
    const UnkStruct_0200F898 *param;
    int num;
    int steps;
    int unk_318;
    int framesPerStep;
    int unk_320;
    int unk_324;
    enum HeapID heapID;
    HardwareWindowSettings *hwSettings;
    ScreenFadeHBlanks *hblanks;
} FadeStruct_SimpleWipeInDirection;

typedef struct {
    const UnkStruct_0200F898 *param;
    u16 num;
    u16 unk_06;
} FadeTemplate_SimpleWipeInDirection;

typedef struct {
    UnkStruct_0200F980 unk_00;
    FadeTemplate_SimpleWipeInDirection unk_0C;
    fx32 unk_14;
} UnkStruct_0201006C;

typedef struct {
    UnkStruct_02010EA4 unk_00;
    FadeStruct_SimpleWipeInDirection unk_4C;
    UnkStruct_0201006C *unk_380;
    u8 unk_384;
    u8 unk_385;
    u8 unk_386;
    u8 unk_387;
} UnkStruct_02012290;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    u32 unk_04;
    u8 windowId;
    u8 wndInside;
    u8 wndOutside;
    u8 deferToVBlank;
} UnkStruct_02012DD8;

typedef struct {
    CustomHBlankWindowParam hblankParam;
    int x_center;
    int y_center;
    int unk_14;
    int angle_0;
    int angle_1;
    int angleRate;
    int steps;
    int framesPerStep;
    int curStepFrames;
    enum HeapID heapID;
    int deferToVBlank;
    enum HardwareWindow windowID;
    enum GFScreen screen;
    BOOL unk_40;
    HardwareWindowSettings *hwSettings;
    ScreenFadeHBlanks *hblanks;
} UnkHeapStruct_02012DD8; // size: 0x4C

static fx32 Fade_FXTanIdx(int idx);
static int sub_020109D8(int param0, int param1);
static void sub_02010A00(int param0, int *param1, int param2, int param3);
static fx32 sub_02010A54(int idx, int param1);
static int sub_02010A6C(int param0, int param1, int param2);
static int sub_02010A7C(int param0, int param1);
static void sub_02010A8C(UnkStruct_020101B0 *param0, UnkStruct_020101B0 *param1);
static void sub_02010AB0(UnkStruct_020101B0 *param0, UnkStruct_020101B0 *param1, UnkStruct_020101B0 *param2, const UnkStruct_0200FD8C *param3, const UnkStruct_0200FD8C *param4, int param5);
static void FadeFinish_SimpleWipeInDirection(int param0, HardwareWindowSettings *param1, enum GFScreen screen);
static void sub_02010C38(void *param0);
static void sub_02010EC8(CustomHBlankWindowParam *param0);
static void sub_02010ED0(CustomHBlankWindowParam *param0);
static UnkStruct_02010FC0 *sub_02010EE0(CustomHBlankWindowParam *param0, int param1);
static void sub_02010F00(SysTask *param0, void *param1);
static void sub_020110C4(UnkStruct_0201076C *param0);
static void sub_020110DC(ScreenFadeHBlanks *param0, UnkStruct_0201076C *param1, enum HeapID heapID);
static void sub_020110F4(ScreenFadeHBlanks *param0, UnkStruct_0201076C *param1, enum HeapID param2);
static void sub_02011104(SysTask *param0, void *param1);
static void sub_02011130(void *param0);
static void BeginFade_Brightness(ScreenFade *fade, int param1);
static BOOL RunFade_Brightness(ScreenFade *fade);
static BOOL sub_02010BF4(UnkStruct_02010318 *param0);
static void sub_0201164C(ScreenFade *fade, const UnkStruct_0200F980 *param1);
static BOOL sub_0201169C(ScreenFade *fade);
static void sub_020116EC(ScreenFade *fade, const UnkStruct_0200F980 *param1, const UnkStruct_0200F980 *param2);
static BOOL sub_02011744(ScreenFade *fade);
static void sub_020117A0(UnkStruct_02010EA4 *param0, const UnkStruct_0200F980 *param1, int param2, int param3, enum GFScreen screen, HardwareWindowSettings *param5);
static BOOL sub_020117FC(UnkStruct_02010EA4 *param0);
static void sub_02011884(ScreenFade *fade, const UnkStruct_0200FB7C *param1);
static BOOL sub_020118BC(ScreenFade *fade);
static void sub_02011918(UnkStruct_0201109C *param0, const UnkStruct_0200FB7C *param1, int param2, int param3, enum GFScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
static BOOL sub_020119F4(UnkStruct_0201109C *param0);
static void sub_02011AD8(UnkStruct_0201109C *param0);
static void sub_02011B5C(ScreenFade *fade, const UnkStruct_0200FC2C *param1);
static BOOL sub_02011B94(ScreenFade *fade);
static void sub_02011BF0(UnkStruct_02011360 *param0, const UnkStruct_0200FC2C *param1, int param2, int param3, enum GFScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
static BOOL sub_02011CB8(UnkStruct_02011360 *param0);
static void sub_02011D08(UnkStruct_02011360 *param0);
static void sub_02011D60(ScreenFade *fade, const UnkStruct_0200FD34 *param1);
static BOOL sub_02011D98(ScreenFade *fade);
static void sub_02011DEC(UnkStruct_02011568 *param0, const UnkStruct_0200FD34 *param1, int param2, int param3, enum GFScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
static BOOL sub_02011EC0(UnkStruct_02011568 *param0);
static void sub_02011F10(UnkStruct_02011568 *param0);
static void sub_02011FF8(ScreenFade *fade, const UnkStruct_02011738 *param1);
static BOOL sub_02012030(ScreenFade *fade);
static BOOL sub_020121A4(UnkStruct_0201184C *param0);
static void sub_02012090(UnkStruct_0201184C *param0, const UnkStruct_02011738 *param1, int param2, int param3, enum GFScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
static void sub_020121F4(UnkStruct_0201184C *param0);
static void sub_02012204(UnkStruct_0201184C *param0);
static void sub_02012290(UnkStruct_0201184C *param0);
static void sub_02012238(CustomHBlankWindowParam *param0, UnkStruct_020101B0 *param1);
static void sub_020122B8(ScreenFade *fade, UnkStruct_0200FEA4 *param1);
static BOOL sub_020122F8(ScreenFade *fade);
static void sub_02012358(UnkStruct_02011AFC *param0, UnkStruct_0200FEA4 *param1, int param2, int param3, enum GFScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
static BOOL sub_02012454(UnkStruct_02011AFC *param0);
static void sub_020124AC(UnkStruct_02011AFC *param0);
static void sub_020124B0(UnkStruct_02011AFC *param0);
static void sub_020125D4(UnkStruct_02011C7C *param0, int param1, int param2);
static void sub_020125EC(ScreenFade *fade, UnkStruct_0200FF30 *param1);
static BOOL sub_0201262C(ScreenFade *fade);
static void sub_0201268C(UnkStruct_02011E04 *param0, UnkStruct_0200FF30 *param1, int param2, int param3, enum GFScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
static BOOL sub_0201275C(UnkStruct_02011E04 *param0);
static void sub_020127B4(UnkStruct_02011E04 *param0);
static void sub_020127B8(UnkStruct_02011E04 *param0);
static void sub_02012884(UnkStruct_02011F2C *param0, int param1, int param2);
static void BeginFade_SimpleWipeInDirection(ScreenFade *fade, FadeTemplate_SimpleWipeInDirection *param1);
static BOOL RunFade_SimpleWipeInDirection(ScreenFade *fade);
static void InitFadeStruct_SimpleWipeInDirection(FadeStruct_SimpleWipeInDirection *data, FadeTemplate_SimpleWipeInDirection *tmplate, int steps, int framesPerStep, enum GFScreen screen, HardwareWindowSettings *hwSettings, ScreenFadeHBlanks *hblanks, enum HeapID heapID);
static BOOL FadeStep_SimpleWipeInDirection(FadeStruct_SimpleWipeInDirection *param0);
static void FadeCleanup_SimpleWipeInDirection(FadeStruct_SimpleWipeInDirection *param0);
static void sub_02012A90(FadeStruct_SimpleWipeInDirection *param0);
static void sub_02012ACC(const UnkStruct_0200F898 *param0, UnkStruct_02012174 *param1, int param2, int param3);
static void sub_02012B1C(ScreenFade *fade, UnkStruct_0201006C *param1);
static BOOL sub_02012B80(ScreenFade *fade);
static void sub_02012BE8(UnkStruct_02012290 *param0, UnkStruct_0201006C *param1, int param2, int param3, enum GFScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, int param7);
static BOOL sub_02012C68(UnkStruct_02012290 *param0, ScreenFade *param1);
static void sub_02012CDC(UnkStruct_02012290 *param0, UnkStruct_0201006C *param1, int param2, int param3, enum GFScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID);
static BOOL sub_02012D4C(UnkStruct_02012290 *param0, ScreenFade *param1);
static void sub_02012DD8(ScreenFade *fade, const UnkStruct_02012DD8 *a1);
static void sub_02012E6C(UnkHeapStruct_02012DD8 *a0, const UnkStruct_02012DD8 *a1, int steps, int framesPerStep, enum GFScreen screen, HardwareWindowSettings *hwSettings, ScreenFadeHBlanks *hblanks, enum HeapID heapID);
static BOOL sub_02012E10(ScreenFade *fade);
static BOOL sub_02012F54(UnkHeapStruct_02012DD8 *a0);
static void sub_020131AC(UnkHeapStruct_02012DD8 *a0);

BOOL FadeFunc_BrightnessOut(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        fade->direction = FADE_OUT;
        fade->method = FADE_BY_BRIGHTNESS;

        BeginFade_Brightness(fade, 1);
        return FALSE;
    }

    return RunFade_Brightness(fade);
}

BOOL FadeFunc_BrightnessIn(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        fade->direction = FADE_IN;
        fade->method = FADE_BY_BRIGHTNESS;

        BeginFade_Brightness(fade, 0);
        return FALSE;
    }

    return RunFade_Brightness(fade);
}

BOOL FadeFunc_DownwardOut(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F898 v0 = {
            0, 192, 1
        };
        static FadeTemplate_SimpleWipeInDirection v1 = {
            NULL, 1, 1
        };

        v1.param = &v0;

        SetScreenBackgroundColor(fade->color);
        BeginFade_SimpleWipeInDirection(fade, &v1);

        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return RunFade_SimpleWipeInDirection(fade);
}

BOOL FadeFunc_DownwardIn(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F898 v0 = {
            0, 192, 0
        };
        static FadeTemplate_SimpleWipeInDirection v1 = {
            NULL, 1, 0
        };

        v1.param = &v0;

        SetScreenBackgroundColor(fade->color);
        BeginFade_SimpleWipeInDirection(fade, &v1);

        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return RunFade_SimpleWipeInDirection(fade);
}

BOOL FadeFunc_UpwardOut(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F898 v0 = {
            192,
            0,
            1
        };
        static FadeTemplate_SimpleWipeInDirection v1 = {
            NULL,
            1,
            1
        };

        v1.param = &v0;

        SetScreenBackgroundColor(fade->color);
        BeginFade_SimpleWipeInDirection(fade, &v1);

        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return RunFade_SimpleWipeInDirection(fade);
}

BOOL FadeFunc_UpwardIn(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F898 v0 = {
            192,
            0,
            0
        };
        static FadeTemplate_SimpleWipeInDirection v1 = {
            NULL,
            1,
            0
        };

        v1.param = &v0;

        SetScreenBackgroundColor(fade->color);
        BeginFade_SimpleWipeInDirection(fade, &v1);

        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return RunFade_SimpleWipeInDirection(fade);
}

BOOL FadeFunc_06(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F980 v0 = {
            { 0, 0, 255, 192 },
            { 0, 0, 0,   192 },
            0,
            GX_BLEND_ALL,
            GX_BLEND_PLANEMASK_BD,
            1
        };

        SetScreenBackgroundColor(fade->color);
        sub_0201164C(fade, &v0);

        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;
        return FALSE;
    }

    return sub_0201169C(fade);
}

BOOL FadeFunc_07(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F980 v0 = {
            { 0, 0, 0,   192 },
            { 0, 0, 255, 192 },
            0,
            GX_BLEND_ALL,
            GX_BLEND_PLANEMASK_BD,
            0
        };

        SetScreenBackgroundColor(fade->color);
        sub_0201164C(fade, &v0);

        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return sub_0201169C(fade);
}

BOOL FadeFunc_08(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F898 v0[2] = {
            { 0,   96, 1 },
            { 192, 96, 1 }
        };
        static FadeTemplate_SimpleWipeInDirection v1 = {
            NULL,
            2,
            1
        };

        v1.param = v0;
        SetScreenBackgroundColor(fade->color);
        BeginFade_SimpleWipeInDirection(fade, &v1);

        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return RunFade_SimpleWipeInDirection(fade);
}

BOOL FadeFunc_09(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F898 v0[2] = {
            { 96, 0,   0 },
            { 96, 192, 0 }
        };
        static FadeTemplate_SimpleWipeInDirection v1 = {
            NULL,
            2,
            0
        };

        v1.param = v0;

        SetScreenBackgroundColor(fade->color);
        BeginFade_SimpleWipeInDirection(fade, &v1);

        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return RunFade_SimpleWipeInDirection(fade);
}

BOOL FadeFunc_10(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F898 v0[2] = {
            { 96, 0,   1 },
            { 96, 192, 1 }
        };
        static FadeTemplate_SimpleWipeInDirection v1 = {
            NULL,
            2,
            1
        };

        v1.param = v0;

        SetScreenBackgroundColor(fade->color);
        BeginFade_SimpleWipeInDirection(fade, &v1);

        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return RunFade_SimpleWipeInDirection(fade);
}

BOOL FadeFunc_11(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F898 v0[2] = {
            { 0,   96, 0 },
            { 192, 96, 0 }
        };
        static FadeTemplate_SimpleWipeInDirection v1 = {
            NULL,
            2,
            0
        };

        v1.param = v0;

        SetScreenBackgroundColor(fade->color);
        BeginFade_SimpleWipeInDirection(fade, &v1);

        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return RunFade_SimpleWipeInDirection(fade);
}

BOOL FadeFunc_12(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F980 v0 = {
            { 0,   0, 255, 192 },
            { 128, 0, 128, 192 },
            0,
            GX_BLEND_ALL,
            GX_BLEND_PLANEMASK_BD,
            1
        };

        SetScreenBackgroundColor(fade->color);
        sub_0201164C(fade, &v0);

        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return sub_0201169C(fade);
}

BOOL FadeFunc_13(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F980 v0 = {
            { 128, 0, 128, 192 },
            { 0,   0, 255, 192 },
            0,
            GX_BLEND_ALL,
            GX_BLEND_PLANEMASK_BD,
            0
        };

        SetScreenBackgroundColor(fade->color);
        sub_0201164C(fade, &v0);

        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;
        return FALSE;
    }

    return sub_0201169C(fade);
}

BOOL FadeFunc_14(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F980 v0 = {
            { 128, 0, 128, 192 },
            { 0,   0, 128, 192 },
            0,
            GX_BLEND_PLANEMASK_BD,
            GX_BLEND_ALL,
            1
        };
        static const UnkStruct_0200F980 v1 = {
            { 128, 0, 128, 192 },
            { 128, 0, 255, 192 },
            1,
            GX_BLEND_PLANEMASK_BD,
            GX_BLEND_ALL,
            1
        };

        SetScreenBackgroundColor(fade->color);
        sub_020116EC(fade, &v0, &v1);

        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return sub_02011744(fade);
}

BOOL FadeFunc_15(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F980 v0 = {
            { 0,   0, 128, 192 },
            { 128, 0, 128, 192 },
            0,
            GX_BLEND_PLANEMASK_BD,
            GX_BLEND_ALL,
            0
        };
        static const UnkStruct_0200F980 v1 = {
            { 128, 0, 255, 192 },
            { 128, 0, 128, 192 },
            1,
            GX_BLEND_PLANEMASK_BD,
            GX_BLEND_ALL,
            0
        };

        SetScreenBackgroundColor(fade->color);
        sub_020116EC(fade, &v0, &v1);

        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return sub_02011744(fade);
}

BOOL FadeFunc_16(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200FB7C v0 = {
            256,
            0,
            128,
            96,
            0,
            GX_BLEND_ALL,
            GX_BLEND_PLANEMASK_BD,
            1
        };

        SetScreenBackgroundColor(fade->color);
        sub_02011884(fade, &v0);

        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return sub_020118BC(fade);
}

BOOL FadeFunc_17(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200FB7C v0 = {
            0,
            256,
            128,
            96,
            0,
            GX_BLEND_ALL,
            GX_BLEND_PLANEMASK_BD,
            0
        };

        SetScreenBackgroundColor(fade->color);
        sub_02011884(fade, &v0);

        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return sub_020118BC(fade);
}

BOOL FadeFunc_18(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200FB7C v0 = {
            512,
            0,
            128,
            288,
            0,
            GX_BLEND_ALL,
            GX_BLEND_PLANEMASK_BD,
            1
        };

        SetScreenBackgroundColor(fade->color);
        sub_02011884(fade, &v0);

        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return sub_020118BC(fade);
}

BOOL FadeFunc_19(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200FB7C v0 = {
            0,
            512,
            128,
            288,
            0,
            GX_BLEND_ALL,
            GX_BLEND_PLANEMASK_BD,
            0
        };

        SetScreenBackgroundColor(fade->color);
        sub_02011884(fade, &v0);

        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return sub_020118BC(fade);
}

BOOL FadeFunc_20(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200FC2C v0 = {
            ((0xffff * 90) / 360),
            0,
            0,
            GX_BLEND_ALL,
            GX_BLEND_PLANEMASK_BD,
            1
        };

        SetScreenBackgroundColor(fade->color);
        sub_02011B5C(fade, &v0);

        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return sub_02011B94(fade);
}

BOOL FadeFunc_21(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200FC2C v0 = {
            0,
            (0xffff * 90) / 360,
            0,
            GX_BLEND_ALL,
            GX_BLEND_PLANEMASK_BD,
            0
        };

        SetScreenBackgroundColor(fade->color);
        sub_02011B5C(fade, &v0);

        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return sub_02011B94(fade);
}

BOOL FadeFunc_22(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F980 v0 = {
            { 0,   0,  255, 192 },
            { 128, 96, 128, 96  },
            0,
            GX_BLEND_ALL,
            GX_BLEND_PLANEMASK_BD,
            1
        };

        SetScreenBackgroundColor(fade->color);
        sub_0201164C(fade, &v0);

        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return sub_0201169C(fade);
}

BOOL FadeFunc_23(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F980 v0 = {
            { 128, 96, 128, 96  },
            { 0,   0,  255, 192 },
            0,
            GX_BLEND_ALL,
            GX_BLEND_PLANEMASK_BD,
            0
        };

        SetScreenBackgroundColor(fade->color);
        sub_0201164C(fade, &v0);

        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return sub_0201169C(fade);
}

BOOL FadeFunc_24(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F980 v0 = {
            { 128, 96, 128, 96  },
            { 0,   0,  255, 192 },
            0,
            GX_BLEND_PLANEMASK_BD,
            GX_BLEND_ALL,
            1
        };

        SetScreenBackgroundColor(fade->color);
        sub_0201164C(fade, &v0);

        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return sub_0201169C(fade);
}

BOOL FadeFunc_25(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F980 v0 = {
            { 0,   0,  255, 192 },
            { 128, 96, 128, 96  },
            0,
            GX_BLEND_PLANEMASK_BD,
            GX_BLEND_ALL,
            0
        };

        SetScreenBackgroundColor(fade->color);
        sub_0201164C(fade, &v0);

        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return sub_0201169C(fade);
}

BOOL FadeFunc_26(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200FD34 v0 = {
            ((0xffff * 90) / 360),
            (0xffff * 0) / 360,
            0,
            GX_BLEND_ALL,
            GX_BLEND_PLANEMASK_BD,
            1
        };

        SetScreenBackgroundColor(fade->color);
        sub_02011D60(fade, &v0);

        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;
        return FALSE;
    }

    return sub_02011D98(fade);
}

BOOL FadeFunc_27(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200FD34 v0 = {
            ((0xffff * 0) / 360),
            (0xffff * 90) / 360,
            0,
            GX_BLEND_ALL,
            GX_BLEND_PLANEMASK_BD,
            0
        };

        SetScreenBackgroundColor(fade->color);
        sub_02011D60(fade, &v0);

        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return sub_02011D98(fade);
}

BOOL FadeFunc_28(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200FD8C v0[] = {
            { 0, 0,   255, 48  },
            { 0, 47,  255, 96  },
            { 0, 96,  255, 144 },
            { 0, 144, 255, 192 }
        };
        static const UnkStruct_0200FD8C v1[] = {
            { 0,   0,   0,   48  },
            { 255, 47,  255, 96  },
            { 0,   96,  0,   144 },
            { 255, 144, 255, 192 }
        };
        UnkStruct_02011738 v2;

        v2.unk_00 = v0;
        v2.unk_04 = v1;
        v2.unk_08 = 4;
        v2.windowID = 0;
        v2.wndInside = GX_BLEND_ALL;
        v2.wndOutside = GX_BLEND_PLANEMASK_BD;
        v2.unk_0E = 1;

        SetScreenBackgroundColor(fade->color);
        sub_02011FF8(fade, &v2);

        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;
        return FALSE;
    }

    return sub_02012030(fade);
}

BOOL FadeFunc_29(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200FD8C v0[] = {
            { 255, 0,   255, 48  },
            { 0,   47,  0,   96  },
            { 255, 96,  255, 144 },
            { 0,   144, 0,   192 }
        };
        static const UnkStruct_0200FD8C v1[] = {
            { 0, 0,   255, 48  },
            { 0, 47,  255, 96  },
            { 0, 96,  255, 144 },
            { 0, 144, 255, 192 }
        };
        UnkStruct_02011738 v2;

        v2.unk_00 = v0;
        v2.unk_04 = v1;
        v2.unk_08 = 4;
        v2.windowID = 0;
        v2.wndInside = GX_BLEND_ALL;
        v2.wndOutside = GX_BLEND_PLANEMASK_BD;
        v2.unk_0E = 0;

        SetScreenBackgroundColor(fade->color);
        sub_02011FF8(fade, &v2);

        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;
        return FALSE;
    }

    return sub_02012030(fade);
}

BOOL FadeFunc_30(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F898 v0[3] = {
            { 0,   64,  1 },
            { 64,  128, 1 },
            { 128, 192, 1 },
        };
        static FadeTemplate_SimpleWipeInDirection v1 = {
            NULL, 3, 1
        };

        v1.param = v0;
        SetScreenBackgroundColor(fade->color);
        BeginFade_SimpleWipeInDirection(fade, &v1);

        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return RunFade_SimpleWipeInDirection(fade);
}

BOOL FadeFunc_31(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F898 v0[3] = {
            { 64,  0,   0 },
            { 128, 64,  0 },
            { 192, 128, 0 },
        };
        static FadeTemplate_SimpleWipeInDirection v1 = {
            NULL, 3, 0
        };

        v1.param = v0;
        SetScreenBackgroundColor(fade->color);
        BeginFade_SimpleWipeInDirection(fade, &v1);

        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return RunFade_SimpleWipeInDirection(fade);
}

BOOL FadeFunc_32(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        UnkStruct_0200FEA4 v0 = {
            ((0 * 0xffff) / 360), (179 * 0xffff) / 360, GX_BLEND_PLANEMASK_BD, GX_BLEND_ALL, 1
        };

        SetScreenBackgroundColor(fade->color);
        sub_020122B8(fade, &v0);

        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;
        return FALSE;
    }

    return sub_020122F8(fade);
}

BOOL FadeFunc_33(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        UnkStruct_0200FEA4 v0 = {
            ((0 * 0xffff) / 360), (179 * 0xffff) / 360, GX_BLEND_ALL, GX_BLEND_PLANEMASK_BD, 0
        };

        SetScreenBackgroundColor(fade->color);
        sub_020122B8(fade, &v0);

        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;
        return FALSE;
    }

    return sub_020122F8(fade);
}

BOOL FadeFunc_34(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        UnkStruct_0200FF30 v0 = {
            ((0 * 0xffff) / 360), (45 * 0xffff) / 360, GX_BLEND_ALL, GX_BLEND_PLANEMASK_BD, 1
        };

        SetScreenBackgroundColor(fade->color);
        sub_020125EC(fade, &v0);

        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;
        return FALSE;
    }

    return sub_0201262C(fade);
}

BOOL FadeFunc_35(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        UnkStruct_0200FF30 v0 = {
            ((0 * 0xffff) / 360), (45 * 0xffff) / 360, GX_BLEND_PLANEMASK_BD, GX_BLEND_ALL, 0
        };

        SetScreenBackgroundColor(fade->color);
        sub_020125EC(fade, &v0);

        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;
        return FALSE;
    }

    return sub_0201262C(fade);
}

BOOL FadeFunc_36(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200FB7C v0 = {
            512, 0, 128, -80, 0, GX_BLEND_ALL, GX_BLEND_PLANEMASK_BD, 1
        };

        SetScreenBackgroundColor(fade->color);
        sub_02011884(fade, &v0);

        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;
        return FALSE;
    }

    return sub_020118BC(fade);
}

BOOL FadeFunc_37(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200FB7C v0 = {
            0, 512, 128, -80, 0, GX_BLEND_ALL, GX_BLEND_PLANEMASK_BD, 0
        };

        SetScreenBackgroundColor(fade->color);
        sub_02011884(fade, &v0);

        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;
        return FALSE;
    }

    return sub_020118BC(fade);
}

BOOL FadeFunc_38(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F980 v0 = {
            { 0, 0, 0,   192 },
            { 0, 0, 255, 192 },
            0,
            GX_BLEND_PLANEMASK_BD,
            GX_BLEND_ALL,
            1
        };

        SetScreenBackgroundColor(fade->color);
        sub_0201164C(fade, &v0);

        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;
        return FALSE;
    }

    return sub_0201169C(fade);
}

BOOL FadeFunc_39(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F980 v0 = {
            { 0, 0, 255, 192 },
            { 0, 0, 0,   192 },
            0,
            GX_BLEND_PLANEMASK_BD,
            GX_BLEND_ALL,
            0
        };

        SetScreenBackgroundColor(fade->color);
        sub_0201164C(fade, &v0);

        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;
        return FALSE;
    }

    return sub_0201169C(fade);
}

BOOL FadeFunc_40(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F898 v0[2] = {
            { 0,   94, 1 },
            { 192, 98, 1 },
        };
        static UnkStruct_0201006C v1 = {
            {
             { 0, 94, 255, 98 },
             { 128, 96, 128, 96 },
             0,
             GX_BLEND_ALL,
             GX_BLEND_PLANEMASK_BD,
             1,
             },
            {
             NULL,
             2,
             1,
             },
            FX32_CONST(0.70f),
        };

        v1.unk_0C.param = v0;

        SetScreenBackgroundColor(fade->color);
        sub_02012B1C(fade, &v1);

        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;
        return FALSE;
    }

    return sub_02012B80(fade);
}

BOOL FadeFunc_41(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_0200F898 v0[2] = {
            { 94, 0,   0 },
            { 98, 192, 0 },
        };
        static UnkStruct_0201006C v1 = {
            {
             { 128, 96, 128, 96 },
             { 0, 94, 255, 98 },
             0,
             GX_BLEND_ALL,
             GX_BLEND_PLANEMASK_BD,
             0,
             },
            {
             NULL,
             2,
             0,
             },
            FX32_CONST(0.70f),
        };

        v1.unk_0C.param = v0;

        SetScreenBackgroundColor(fade->color);
        sub_02012B1C(fade, &v1);

        fade->direction = FADE_IN;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return sub_02012B80(fade);
}

BOOL FadeFunc_42(ScreenFade *fade) {
    if (fade->state == FADE_IDLE) {
        static const UnkStruct_02012DD8 v0 = {
            0x80,
            0x60,
            0x8E38,
            HW_WINDOW_WND0,
            0x20,
            0x3F,
            0x01,
        };

        SetScreenBackgroundColor(fade->color);
        sub_02012DD8(fade, &v0);
        fade->direction = FADE_OUT;
        fade->method = FADE_BY_WINDOW;

        return FALSE;
    }

    return sub_02012E10(fade);
}

static fx32 Fade_FXTanIdx(int idx) {
    return FX_Div(FX_SinIdx(idx), FX_CosIdx(idx));
}

static int sub_020109D8(int param0, int param1) {
    fx32 v0;
    fx32 v1;

    v0 = Fade_FXTanIdx(param0);

    v1 = FX_Mul(v0, param1 << FX32_SHIFT);
    v1 >>= FX32_SHIFT;

    return v1;
}

static void sub_02010A00(int param0, int *param1, int param2, int param3) {
    int v0;
    fx32 v1;
    fx32 v2, v3;

    v1 = Fade_FXTanIdx(param0);

    for (v0 = param3; v0 < param2; v0++) {
        v3 = v0 << FX32_SHIFT;
        v2 = FX_Mul(v1, v3);
        v2 >>= FX32_SHIFT;
        *(param1 + v0) = v2;
    }
}

static fx32 sub_02010A54(int idx, int param1) {
    fx32 denom;
    fx32 numer;
    fx32 quot;

    denom = Fade_FXTanIdx(idx);
    numer = (param1 / 2) << FX32_SHIFT;
    quot = FX_Div(numer, denom);

    return quot;
}

static int sub_02010A6C(int lo, int hi, int denom) {
    int diff = hi - lo;
    diff *= 128;
    diff /= denom;

    return diff;
}

static int sub_02010A7C(int param0, int param1) {
    int v0 = param0 + param1;

    if (v0 < 0) {
        v0 = 0;
    }

    if (v0 > 255) {
        v0 = 255;
    }

    return v0;
}

static void sub_02010A8C(UnkStruct_020101B0 *param0, UnkStruct_020101B0 *param1) {
    param0->x0 += param1->x0;
    param0->y0 += param1->y0;
    param0->x1 += param1->x1;
    param0->y1 += param1->y1;
}

static void sub_02010AB0(UnkStruct_020101B0 *param0, UnkStruct_020101B0 *param1, UnkStruct_020101B0 *param2, const UnkStruct_0200FD8C *param3, const UnkStruct_0200FD8C *param4, int param5) {
    param0->x0 = param3->x0 * 128;
    param0->y0 = param3->y0 * 128;
    param0->x1 = param3->x1 * 128;
    param0->y1 = param3->y1 * 128;

    param1->x0 = param4->x0;
    param1->y0 = param4->y0;
    param1->x1 = param4->x1;
    param1->y1 = param4->y1;

    param2->x0 = sub_02010A6C(param3->x0, param4->x0, param5);
    param2->y0 = sub_02010A6C(param3->y0, param4->y0, param5);
    param2->x1 = sub_02010A6C(param3->x1, param4->x1, param5);
    param2->y1 = sub_02010A6C(param3->y1, param4->y1, param5);
}

static void BeginFade_Brightness(ScreenFade *fade, int param1) {
    int v0, v1;
    UnkStruct_02010318 *v2;

    fade->data = Heap_Alloc(fade->heapID, sizeof(UnkStruct_02010318));
    memset(fade->data, 0, sizeof(UnkStruct_02010318));
    v2 = fade->data;

    if (param1 == 0) {
        if (fade->color == RGB_WHITE) {
            v0 = 16;
            v1 = 0;
        } else if (fade->color == RGB_BLACK) {
            v0 = -16;
            v1 = 0;
        } else {
            v0 = -16;
            v1 = 0;

            GF_ASSERT(FALSE);
        }
    } else {
        if (fade->color == RGB_WHITE) {
            v0 = 0;
            v1 = 16;
        } else if (fade->color == RGB_BLACK) {
            v0 = 0;
            v1 = -16;
        } else {
            v0 = 0;
            v1 = -16;

            GF_ASSERT(FALSE);
        }
    }

    SetMasterBrightness(fade->screen, v0);

    v2->unk_00 = fade->steps;
    v2->unk_04 = fade->framesPerStep;
    v2->unk_08 = 0;
    v2->unk_0C = v0 * 128;
    v2->unk_10 = v1 * 128;
    v2->unk_14 = sub_02010A6C(v0, v1, fade->steps);
    v2->screen = fade->screen;

    fade->state++;
}

static BOOL RunFade_Brightness(ScreenFade *fade) {
    UnkStruct_02010318 *v0 = fade->data;
    BOOL v1;
    BOOL v2 = 0;

    switch (fade->state) {
    case 1:
        v1 = sub_02010BF4(v0);

        if (v1 == 1) {
            fade->state++;
        }
        break;
    case 2:
        Heap_Free(fade->data);
        fade->data = NULL;
        fade->state++;
        v2 = 1;
        break;
    case 3:
        v2 = 1;
        break;
    default:
        break;
    }

    return v2;
}

static BOOL sub_02010BF4(UnkStruct_02010318 *param0) {
    BOOL v0 = 0;

    param0->unk_08++;

    if (param0->unk_08 >= param0->unk_04) {
        param0->unk_08 = 0;

        if ((param0->unk_00 - 1) > 0) {
            param0->unk_00--;

            param0->unk_0C += param0->unk_14;
        } else {
            param0->unk_0C = param0->unk_10;
            v0 = 1;
        }

        SetMasterBrightness(param0->screen, param0->unk_0C / 128);
    }

    return v0;
}

static inline void inline_0201035C_sub(int param0, int param1, int param2, int param3, int param4, enum GFScreen screen) {
    if (param4 == 0) {
        if (screen == SCREEN_MAIN) {
            if (GX_IsHBlank()) {
                G2_SetWnd0Position(param0, param1, param2, param3);
            }
        } else {
            if (GX_IsHBlank()) {
                G2S_SetWnd0Position(param0, param1, param2, param3);
            }
        }
    } else {
        if (screen == SCREEN_MAIN) {
            if (GX_IsHBlank()) {
                G2_SetWnd1Position(param0, param1, param2, param3);
            }
        } else {
            if (GX_IsHBlank()) {
                G2S_SetWnd1Position(param0, param1, param2, param3);
            }
        }
    }
}

static inline void inline_0201035C(CustomHBlankWindowParam *param0, int param1, int param2) {
    UnkStruct_02010FC0 *v0 = sub_02010EE0(param0, param2);
    inline_0201035C_sub(v0->unk_00[0][param1], 0, v0->unk_00[1][param1], 192, v0->unk_600, param0->screen);
}

static void sub_02010C38(void *param0) {
    CustomHBlankWindowParam *v0 = (CustomHBlankWindowParam *)param0;
    int v1;

    GF_ASSERT(param0);

    v1 = GX_GetVCount();

    if (v1 < 192) {
        v1++;

        if (v1 > 191) {
            v1 -= 192;
        }

        if (v0->unk_04 == 1) {
            inline_0201035C(v0, v1, 0);
        } else {
            inline_0201035C(v0, v1, 0);
            inline_0201035C(v0, v1, 1);
        }
    }
}

static void sub_02010E64(CustomHBlankWindowParam *param0, int param1, enum GFScreen screen, enum HeapID heapID) {
    switch (param1) {
    case 0:
    case 1:
        param0->unk_00 = Heap_Alloc(heapID, sizeof(UnkStruct_02010FC0));
        param0->unk_04 = 1;
        param0->screen = screen;
        param0->unk_00->unk_600 = param1;
        break;
    case 2: {
        int v0;

        param0->unk_00 = Heap_Alloc(heapID, sizeof(UnkStruct_02010FC0) * 2);
        param0->unk_04 = 2;
        param0->screen = screen;

        for (v0 = 0; v0 < 2; v0++) {
            param0->unk_00[v0].unk_600 = v0;
        }
    } break;
    default:
        break;
    }
}

static void sub_02010EC8(CustomHBlankWindowParam *param0) {
    sub_02010ED0(param0);
}

static void sub_02010ED0(CustomHBlankWindowParam *param0) {
    Heap_Free(param0->unk_00);
    param0->unk_00 = NULL;
}

static UnkStruct_02010FC0 *sub_02010EE0(CustomHBlankWindowParam *param0, int param1) {
    GF_ASSERT(param0->unk_04 > param1);
    return param0->unk_00 + param1;
}

static void sub_02010F00(SysTask *param0, void *param1) {
    CustomHBlankWindowParam *v0 = (CustomHBlankWindowParam *)param1;
    UnkStruct_02010FC0 *v1;
    int v2;

    for (v2 = 0; v2 < v0->unk_04; v2++) {
        v1 = sub_02010EE0(v0, v2);
        memcpy(v1->unk_00, v1->wndX, sizeof(short) * 2 * 192);
    }

    SysTask_Destroy(param0);
}

static void FadeFinish_SimpleWipeInDirection(int param0, HardwareWindowSettings *param1, enum GFScreen screen) {
    if (param0 == 0) {
        RequestVisibleHardwareWindows(param1, GX_WNDMASK_NONE, screen);
    } else {
        RequestVisibleHardwareWindows(param1, GX_WNDMASK_W0, screen);
        RequestHardwareWindowMaskInsidePlane(param1, GX_BLEND_ALL, 0, HW_WINDOW_WND0, screen);
        RequestHardwareWindowDimensions(param1, 0, 0, 0, 0, HW_WINDOW_WND0, screen);
        RequestHardwareWindowMaskOutsidePlane(param1, GX_BLEND_PLANEMASK_BD, 0, screen);
    }
}

static void sub_02010F84(HardwareWindowSettings *hwSettings, GXBlendPlaneMask wndInside, GXBlendPlaneMask wndOutside, enum HardwareWindow windowID, enum GFScreen screen, int x0, int y0, int x1, int y1, int deferToVBlank) {
    if (deferToVBlank == 0) {
        SetHardwareWindowMaskInsidePlane(wndInside, FALSE, windowID, screen);
        SetHardwareWindowMaskOutsidePlane(wndOutside, FALSE, screen);
        SetHardwareWindowDimensions(x0, y0, x1, y1, windowID, screen);
    } else {
        RequestHardwareWindowMaskInsidePlane(hwSettings, wndInside, FALSE, windowID, screen);
        RequestHardwareWindowMaskOutsidePlane(hwSettings, wndOutside, FALSE, screen);
        RequestHardwareWindowDimensions(hwSettings, x0, y0, x1, y1, windowID, screen);
    }
}

static void sub_02010FEC(HardwareWindowSettings *hwSettings, enum HardwareWindow windowID, enum GFScreen screen, int deferToVBlank) {
    GXWndPlane insidePlane;
    GXWndPlane outsidePlane;

    insidePlane = GetHardwareWindowInsidePlane(windowID, screen);
    outsidePlane = GetHardwareWindowOutsidePlane(screen);

    if (deferToVBlank == 0) {
        SetHardwareWindowMaskInsidePlane(outsidePlane.planeMask, FALSE, windowID, screen);
        SetHardwareWindowMaskOutsidePlane(insidePlane.planeMask, FALSE, screen);
    } else {
        RequestHardwareWindowMaskInsidePlane(hwSettings, outsidePlane.planeMask, FALSE, windowID, screen);
        RequestHardwareWindowMaskOutsidePlane(hwSettings, insidePlane.planeMask, FALSE, screen);
    }
}

static void sub_02011068(HardwareWindowSettings *param0, GXWndMask param1, enum GFScreen screen, int param3) {
    if (param3 == 0) {
        SetVisibleHardwareWindows(param1, screen);
    } else {
        RequestVisibleHardwareWindows(param0, param1, screen);
    }
}

static void Fade_InitHBlankWindowPositionsBuffer(UnkStruct_0201076C *param0, enum GFScreen screen, int param2, int param3, int param4) {
    memset(param0, 0, sizeof(UnkStruct_0201076C));

    if (param2 == 1) {
        param0->unk_00[0].unk_180 = param3;
        param0->unk_308 = param2;
        param0->screen = screen;
    } else {
        param0->unk_00[0].unk_180 = param3;
        param0->unk_00[1].unk_180 = param4;
        param0->unk_308 = param2;
        param0->screen = screen;
    }
}

static void sub_020110C4(UnkStruct_0201076C *param0) {
    SysTask_CreateOnVWaitQueue(sub_02011104, param0, LOCAL_TASK_PRIORITY);
}

static void sub_020110DC(ScreenFadeHBlanks *param0, UnkStruct_0201076C *param1, enum HeapID heapID) {
    RequestEnableScreenHBlank(param0, param1, sub_02011130, (enum GFScreen)param1->screen, heapID);
}

static void sub_020110F4(ScreenFadeHBlanks *param0, UnkStruct_0201076C *param1, enum HeapID heapID) {
    RequestDisableScreenHBlank(param0, (enum GFScreen)param1->screen, heapID);
}

static void sub_02011104(SysTask *param0, void *param1) {
    UnkStruct_0201076C *v0 = param1;
    int v1;

    for (v1 = 0; v1 < 2; v1++) {
        memcpy(v0->unk_00[v1].unk_C0, v0->unk_00[v1].unk_00, sizeof(u8) * 192);
    }

    SysTask_Destroy(param0);
}

static inline void inline_020107D8_sub(int param0, BOOL param1, enum GFScreen screen) {
    if (screen == SCREEN_MAIN) {
        if (GX_IsHBlank()) {
            G2_SetWndOutsidePlane(param0, param1);
        }
    } else {
        if (GX_IsHBlank()) {
            G2S_SetWndOutsidePlane(param0, param1);
        }
    }
}

static inline void inline_020107D8_sub_1(int param0, BOOL param1, int param4, enum GFScreen screen) {
    if (param4 == 0) {
        if (screen == SCREEN_MAIN) {
            if (GX_IsHBlank()) {
                G2_SetWnd0InsidePlane(param0, param1);
            }
        } else {
            if (GX_IsHBlank()) {
                G2S_SetWnd0InsidePlane(param0, param1);
            }
        }
    } else {
        if (screen == SCREEN_MAIN) {
            if (GX_IsHBlank()) {
                G2_SetWnd1InsidePlane(param0, param1);
            }
        } else {
            if (GX_IsHBlank()) {
                G2S_SetWnd1InsidePlane(param0, param1);
            }
        }
    }
}

static inline void inline_020107D8(UnkStruct_0201076C *param0, int param1, int param2) {
    UnkStruct_02012174 *v0 = &param0->unk_00[param2];

    if (v0->unk_C0[param1] == 0) {
        inline_020107D8_sub(GX_BLEND_ALL, 1, (enum GFScreen)param0->screen);
        inline_020107D8_sub_1(GX_BLEND_PLANEMASK_BD, 1, v0->unk_180, (enum GFScreen)param0->screen);
    } else {
        inline_020107D8_sub(GX_BLEND_PLANEMASK_BD, 1, (enum GFScreen)param0->screen);
        inline_020107D8_sub_1(GX_BLEND_ALL, 1, v0->unk_180, (enum GFScreen)param0->screen);
    }
}

static void sub_02011130(void *param0) {
    UnkStruct_0201076C *v0 = (UnkStruct_0201076C *)param0;
    int v1;

    GF_ASSERT(param0);

    v1 = GX_GetVCount();

    if (v1 < 192) {
        v1++;

        if (v1 > 191) {
            v1 -= 192;
        }

        if (v0->unk_308 == 1) {
            inline_020107D8(v0, v1, 0);
        } else {
            inline_020107D8(v0, v1, 0);
            inline_020107D8(v0, v1, 1);
        }
    }
}

static void sub_0201164C(ScreenFade *fade, const UnkStruct_0200F980 *param1) {
    UnkStruct_02010EA4 *v0;

    fade->data = Heap_Alloc(fade->heapID, sizeof(UnkStruct_02010EA4));

    v0 = (UnkStruct_02010EA4 *)fade->data;

    sub_020117A0(v0, param1, fade->steps, fade->framesPerStep, fade->screen, fade->hwSettings);

    if (param1->windowID == 0) {
        sub_02011068(fade->hwSettings, GX_WNDMASK_W0, v0->screen, v0->deferToVBlank);
    } else {
        sub_02011068(fade->hwSettings, GX_WNDMASK_W1, v0->screen, v0->deferToVBlank);
    }

    fade->state++;
}

static BOOL sub_0201169C(ScreenFade *fade) {
    UnkStruct_02010EA4 *v0;
    BOOL v1;
    BOOL v2 = 0;

    v0 = (UnkStruct_02010EA4 *)fade->data;

    switch (fade->state) {
    case 1:
        v1 = sub_020117FC(v0);

        if (v1 == 1) {
            FadeFinish_SimpleWipeInDirection(v0->deferToVBlank, fade->hwSettings, fade->screen);
            fade->state++;
        }
        break;
    case 2:
        Heap_Free(fade->data);
        fade->data = NULL;
        fade->state++;
        v2 = 1;
        break;

    case 3:
        v2 = 1;
        break;

    default:
        break;
    }

    return v2;
}

static void sub_020116EC(ScreenFade *fade, const UnkStruct_0200F980 *param1, const UnkStruct_0200F980 *param2) {
    UnkStruct_02010D94 *v0;

    fade->data = Heap_Alloc(fade->heapID, sizeof(UnkStruct_02010D94));
    v0 = (UnkStruct_02010D94 *)fade->data;

    sub_020117A0(&v0->unk_00, param1, fade->steps, fade->framesPerStep, fade->screen, fade->hwSettings);
    sub_020117A0(&v0->unk_4C, param2, fade->steps, fade->framesPerStep, fade->screen, fade->hwSettings);
    sub_02011068(fade->hwSettings, (GXWndMask)(GX_WNDMASK_W0 | GX_WNDMASK_W1), fade->screen, v0->unk_00.deferToVBlank);

    fade->state++;
}

static BOOL sub_02011744(ScreenFade *fade) {
    UnkStruct_02010D94 *v0;
    BOOL v1;
    BOOL v2 = 0;

    v0 = (UnkStruct_02010D94 *)fade->data;

    switch (fade->state) {
    case FADE_ACTIVE:
        v1 = sub_020117FC(&v0->unk_00);
        v1 += sub_020117FC(&v0->unk_4C);

        if (v1 == 2) {
            FadeFinish_SimpleWipeInDirection(v0->unk_00.deferToVBlank, fade->hwSettings, fade->screen);

            fade->state++;
        }
        break;
    case FADE_CLEANUP:
        Heap_Free(fade->data);
        fade->data = NULL;
        fade->state++;
        v2 = 1;
        break;
    case FADE_DONE:
        v2 = 1;
        break;
    }

    return v2;
}

static void sub_020117A0(UnkStruct_02010EA4 *param0, const UnkStruct_0200F980 *param1, int param2, int param3, enum GFScreen screen, HardwareWindowSettings *hwSettings) {
    sub_02010AB0(&param0->unk_00, &param0->unk_20, &param0->unk_10, &param1->unk_00, &param1->unk_04, param2);

    param0->screen = screen;
    param0->windowID = param1->windowID;
    param0->unk_38 = param2;
    param0->unk_3C = param3;
    param0->unk_40 = 0;
    param0->unk_48 = hwSettings;
    param0->deferToVBlank = param1->deferToVBlank;

    sub_02010F84(hwSettings, (GXBlendPlaneMask)param1->wndInside, (GXBlendPlaneMask)param1->wndOutside, (enum HardwareWindow)param1->windowID, (enum GFScreen)screen, param1->unk_00.x0, param1->unk_00.y0, param1->unk_00.x1, param1->unk_00.y1, param0->deferToVBlank);
}

static BOOL sub_020117FC(UnkStruct_02010EA4 *param0) {
    param0->unk_40++;

    if (param0->unk_40 >= param0->unk_3C) {
        param0->unk_40 = 0;

        if ((param0->unk_38 - 1) > 0) {
            param0->unk_38--;
            sub_02010A8C(&param0->unk_00, &param0->unk_10);
        } else {
            RequestHardwareWindowDimensions(param0->unk_48, param0->unk_20.x0, param0->unk_20.y0, param0->unk_20.x1, param0->unk_20.y1, (enum HardwareWindow)param0->windowID, (enum GFScreen)param0->screen);
            return TRUE;
        }

        RequestHardwareWindowDimensions(param0->unk_48, param0->unk_00.x0 / 128, param0->unk_00.y0 / 128, param0->unk_00.x1 / 128, param0->unk_00.y1 / 128, (enum HardwareWindow)param0->windowID, (enum GFScreen)param0->screen);
    }

    return FALSE;
}

static void sub_02011884(ScreenFade *fade, const UnkStruct_0200FB7C *param1) {
    UnkStruct_0201109C *v0;

    fade->data = Heap_Alloc(fade->heapID, sizeof(UnkStruct_0201109C));
    v0 = (UnkStruct_0201109C *)fade->data;

    sub_02011918(v0, param1, fade->steps, fade->framesPerStep, fade->screen, fade->hwSettings, fade->hblanks, fade->heapID);

    fade->state++;
}

static BOOL sub_020118BC(ScreenFade *fade) {
    UnkStruct_0201109C *v0;
    BOOL v1;
    BOOL v2 = 0;

    v0 = (UnkStruct_0201109C *)fade->data;

    switch (fade->state) {
    case 1:
        v1 = sub_020119F4(v0);

        if (v1 == 1) {
            FadeFinish_SimpleWipeInDirection(v0->unk_2C, v0->hwSettings, fade->screen);
            fade->state++;
        }
        break;
    case 2:
        sub_02010EC8(&v0->unk_00);
        Heap_Free(fade->data);
        fade->data = NULL;
        fade->state++;
        v2 = 1;
        break;
    case 3:
        v2 = 1;
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return v2;
}

static void sub_02011918(UnkStruct_0201109C *param0, const UnkStruct_0200FB7C *param1, int param2, int param3, enum GFScreen screen, HardwareWindowSettings *hwSettings, ScreenFadeHBlanks *param6, enum HeapID heapID) {
    int v0;
    UnkStruct_02010FC0 *v1;

    v0 = sub_02010A6C(param1->unk_00, param1->unk_02, param2);
    sub_02010E64(&param0->unk_00, param1->windowID, screen, heapID);

    param0->unk_0C = param1->unk_00 * 128;
    param0->unk_10 = param1->unk_04;
    param0->unk_14 = param1->unk_06;
    param0->unk_18 = v0;
    param0->unk_1C = param2;
    param0->unk_20 = param3;
    param0->unk_24 = 0;
    param0->hwSettings = hwSettings;
    param0->unk_34 = param6;
    param0->heapID = heapID;
    param0->unk_2C = param1->unk_0B;

    sub_02011AD8(param0);
    SysTask_CreateOnVWaitQueue(sub_02010F00, &param0->unk_00, LOCAL_TASK_PRIORITY);

    v1 = sub_02010EE0(&param0->unk_00, 0);
    sub_02010F84(hwSettings, (GXBlendPlaneMask)param1->wndInside, (GXBlendPlaneMask)param1->wndOutside, (enum HardwareWindow)param1->windowID, (enum GFScreen)screen, v1->wndX[0][0], 0, v1->wndX[1][0], 192, param0->unk_2C);

    if (param1->windowID == HW_WINDOW_WND0) {
        sub_02011068(hwSettings, GX_WNDMASK_W0, screen, param0->unk_2C);
    } else {
        sub_02011068(hwSettings, GX_WNDMASK_W1, screen, param0->unk_2C);
    }

    RequestEnableScreenHBlank(param0->unk_34, &param0->unk_00, sub_02010C38, screen, heapID);
}

static BOOL sub_020119F4(UnkStruct_0201109C *param0) {
    param0->unk_24++;

    if (param0->unk_24 >= param0->unk_20) {
        param0->unk_24 = 0;

        if ((param0->unk_1C - 1) > 0) {
            param0->unk_1C--;
            param0->unk_0C += param0->unk_18;
            sub_02011AD8(param0);
            SysTask_CreateOnVWaitQueue(sub_02010F00, &param0->unk_00, LOCAL_TASK_PRIORITY);
        } else {
            RequestDisableScreenHBlank(param0->unk_34, param0->unk_00.screen, param0->heapID);
            return TRUE;
        }
    }

    return FALSE;
}

static void sub_02011A44(int param0, int param1, int param2, int param3, int *param4, int *param5) {
    fx32 v0;
    fx32 v1;
    fx32 v2;

    v0 = param0 / 128;
    v1 = param3 - param2;

    if (v1 < 0) {
        v1 = -v1;
    }

    if (v1 >= v0) {
        *param4 = 0;
        *param5 = 0;
    } else {
        v1 <<= FX32_SHIFT;
        v0 <<= FX32_SHIFT;
        v2 = FX_Sqrt(FX_Mul(v0, v0) - FX_Mul(v1, v1));
        v2 >>= FX32_SHIFT;

        *param4 = param1 - v2;

        if (*param4 < 0) {
            *param4 = 0;
        }

        *param5 = *param4 + (v2 * 2);

        if (*param5 > 255) {
            *param5 = 255;
        }
    }
}

static void sub_02011AD8(UnkStruct_0201109C *param0) {
    CustomHBlankWindowParam *v0 = &param0->unk_00;
    int v1;
    int v2;
    int v3;
    UnkStruct_02010FC0 *v5 = sub_02010EE0(v0, 0);

    for (v1 = 0; v1 < 192; v1++) {
        if (v1 <= param0->unk_14) {
            sub_02011A44(param0->unk_0C, param0->unk_10, param0->unk_14, v1, &v2, &v3);
        } else {
            if (v1 <= (param0->unk_14 * 2)) {
                v2 = v5->wndX[0][(param0->unk_14 * 2) - v1];
                v3 = v5->wndX[1][(param0->unk_14 * 2) - v1];
            } else {
                sub_02011A44(param0->unk_0C, param0->unk_10, param0->unk_14, v1, &v2, &v3);
            }
        }

        v5->wndX[0][v1] = v2;
        v5->wndX[1][v1] = v3;
    }
}

static void sub_02011B5C(ScreenFade *fade, const UnkStruct_0200FC2C *param1) {
    UnkStruct_02011360 *v0;

    fade->data = Heap_Alloc(fade->heapID, sizeof(UnkStruct_02011360));
    v0 = (UnkStruct_02011360 *)fade->data;

    sub_02011BF0(v0, param1, fade->steps, fade->framesPerStep, fade->screen, fade->hwSettings, fade->hblanks, fade->heapID);
    fade->state++;
}

static BOOL sub_02011B94(ScreenFade *fade) {
    UnkStruct_02011360 *v0;
    BOOL v1;
    BOOL v2 = 0;

    v0 = (UnkStruct_02011360 *)fade->data;

    switch (fade->state) {
    case 1:
        v1 = sub_02011CB8(v0);

        if (v1 == 1) {
            FadeFinish_SimpleWipeInDirection(v0->deferToVBlank, v0->unk_24, fade->screen);
            fade->state++;
        }
        break;
    case 2:
        sub_02010EC8(&v0->hblankWndParam);
        Heap_Free(fade->data);
        fade->data = NULL;
        fade->state++;
        v2 = 1;
        break;
    case 3:
        v2 = 1;
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return v2;
}

static void sub_02011BF0(UnkStruct_02011360 *param0, const UnkStruct_0200FC2C *param1, int param2, int param3, enum GFScreen screen, HardwareWindowSettings *hwSettings, ScreenFadeHBlanks *param6, enum HeapID heapID) {
    UnkStruct_02010FC0 *v0;

    param0->unk_10 = sub_02010A6C(param1->unk_00, param1->unk_02, param2);
    sub_02010E64(&param0->hblankWndParam, param1->windowID, screen, heapID);

    param0->unk_0C = param1->unk_00 * 128;
    param0->unk_14 = param2;
    param0->unk_18 = param3;
    param0->unk_1C = 0;
    param0->unk_24 = hwSettings;
    param0->hblanks = param6;
    param0->heapID = heapID;
    param0->deferToVBlank = param1->unk_07;

    sub_02011D08(param0);
    SysTask_CreateOnVWaitQueue(sub_02010F00, &param0->hblankWndParam, LOCAL_TASK_PRIORITY);

    v0 = sub_02010EE0(&param0->hblankWndParam, 0);
    sub_02010F84(hwSettings, (GXBlendPlaneMask)param1->wndInside, (GXBlendPlaneMask)param1->wndOutside, (enum HardwareWindow)param1->windowID, (enum GFScreen)screen, v0->wndX[0][0], 0, v0->wndX[1][0], 192, param0->deferToVBlank);

    if (param1->windowID == HW_WINDOW_WND0) {
        sub_02011068(hwSettings, GX_WNDMASK_W0, screen, param0->deferToVBlank);
    } else {
        sub_02011068(hwSettings, GX_WNDMASK_W1, screen, param0->deferToVBlank);
    }

    RequestEnableScreenHBlank(param0->hblanks, &param0->hblankWndParam, sub_02010C38, screen, heapID);
}

static BOOL sub_02011CB8(UnkStruct_02011360 *param0) {
    param0->unk_1C++;

    if (param0->unk_1C >= param0->unk_18) {
        param0->unk_1C = 0;

        if ((param0->unk_14 - 1) > 0) {
            param0->unk_14--;
            param0->unk_0C += param0->unk_10;
            sub_02011D08(param0);
            SysTask_CreateOnVWaitQueue(sub_02010F00, &param0->hblankWndParam, LOCAL_TASK_PRIORITY);
        } else {
            RequestDisableScreenHBlank(param0->hblanks, param0->hblankWndParam.screen, param0->heapID);
            return TRUE;
        }
    }

    return FALSE;
}

static void sub_02011D08(UnkStruct_02011360 *param0) {
    int v0;
    int v3[192];
    UnkStruct_02010FC0 *v4 = sub_02010EE0(&param0->hblankWndParam, 0);
    sub_02010A00(param0->unk_0C / 128, v3, 192, 0);

    for (v0 = 0; v0 < 192; v0++) {
        v4->wndX[0][v0] = sub_02010A7C(128, -v3[v0]);
        v4->wndX[1][v0] = sub_02010A7C(128, v3[v0]);
    }
}

static void sub_02011D60(ScreenFade *fade, const UnkStruct_0200FD34 *param1) {
    UnkStruct_02011568 *v0;

    fade->data = Heap_Alloc(fade->heapID, sizeof(UnkStruct_02011568));
    v0 = (UnkStruct_02011568 *)fade->data;

    sub_02011DEC(v0, param1, fade->steps, fade->framesPerStep, fade->screen, fade->hwSettings, fade->hblanks, fade->heapID);
    fade->state++;
}

static BOOL sub_02011D98(ScreenFade *fade) {
    UnkStruct_02011568 *v0;
    BOOL v1;
    BOOL v2 = 0;

    v0 = (UnkStruct_02011568 *)fade->data;

    switch (fade->state) {
    case 1:
        v1 = sub_02011EC0(v0);

        if (v1 == 1) {
            FadeFinish_SimpleWipeInDirection(v0->unk_24, v0->unk_28, fade->screen);
            fade->state++;
        }
        break;
    case 2:
        sub_02010EC8(&v0->unk_00);
        Heap_Free(fade->data);
        fade->data = NULL;
        fade->state++;
        v2 = 1;
        break;
    case 3:
        v2 = 1;
        break;
    }

    return v2;
}

static void sub_02011DEC(UnkStruct_02011568 *param0, const UnkStruct_0200FD34 *param1, int param2, int param3, enum GFScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID) {
    int v0;
    UnkStruct_02010FC0 *v1;

    v0 = (param1->unk_02 - param1->unk_00);
    v0 /= param2;

    sub_02010E64(&param0->unk_00, param1->windowID, screen, heapID);

    param0->unk_0C = 128 * FX32_ONE;
    param0->unk_10 = param1->unk_00;
    param0->unk_14 = v0;
    param0->unk_18 = param2;
    param0->unk_1C = param3;
    param0->unk_20 = 0;
    param0->unk_28 = param5;
    param0->unk_2C = param6;
    param0->heapID = heapID;
    param0->unk_24 = param1->unk_07;

    sub_02011F10(param0);
    SysTask_CreateOnVWaitQueue(sub_02010F00, &param0->unk_00, LOCAL_TASK_PRIORITY);

    v1 = sub_02010EE0(&param0->unk_00, 0);
    sub_02010F84(param5, (GXBlendPlaneMask)param1->wndInside, (GXBlendPlaneMask)param1->wndOutside, (enum HardwareWindow)param1->windowID, (enum GFScreen)screen, v1->wndX[0][96], 0, v1->wndX[1][96], 192, param0->unk_24);

    if (param1->windowID == 0) {
        sub_02011068(param5, GX_WNDMASK_W0, screen, param0->unk_24);
    } else {
        sub_02011068(param5, GX_WNDMASK_W1, screen, param0->unk_24);
    }

    RequestEnableScreenHBlank(param0->unk_2C, &param0->unk_00, sub_02010C38, screen, heapID);
}

static BOOL sub_02011EC0(UnkStruct_02011568 *param0) {
    param0->unk_20++;

    if (param0->unk_20 >= param0->unk_1C) {
        param0->unk_20 = 0;

        if ((param0->unk_18 - 1) > 0) {
            param0->unk_18--;
            param0->unk_10 += param0->unk_14;
            sub_02011F10(param0);
            SysTask_CreateOnVWaitQueue(sub_02010F00, &param0->unk_00, LOCAL_TASK_PRIORITY);
        } else {
            RequestDisableScreenHBlank(param0->unk_2C, param0->unk_00.screen, param0->heapID);
            return TRUE;
        }
    }

    return FALSE;
}

static void sub_02011F10(UnkStruct_02011568 *param0) {
    int v0;
    fx32 v1;
    int v2;
    int v3[192];
    int v4;
    int v5;
    int v6;
    int v7, v8;
    UnkStruct_02010FC0 *v9 = sub_02010EE0(&param0->unk_00, 0);
    v5 = FX_Mul(FX_SinIdx(param0->unk_10), param0->unk_0C);

    v5 >>= FX32_SHIFT;

    v2 = v5 * 2;
    v2 = v2 / 21;
    v2 += 1;
    v2 = 180 - (v2 * 2);
    v2 = ((0xffff * (v2)) / 360);
    v2 /= 2;
    v1 = sub_02010A54(v2, 256);
    v1 >>= FX32_SHIFT;

    GF_ASSERT(v1 < 192);

    sub_02010A00(v2, v3, v1, 0);

    for (v0 = 0; v0 < 96; v0++) {
        v4 = v1 - (v0 + 1);
        v6 = v5;

        if (v4 > 0) {
            if (v3[v4] > v6) {
                v6 = v3[v4];
            }
        }

        v7 = sub_02010A7C(128, -v6);
        v8 = sub_02010A7C(128, v6);

        v9->wndX[0][v0] = v7;
        v9->wndX[1][v0] = v8;
        v9->wndX[0][191 - v0] = v7;
        v9->wndX[1][191 - v0] = v8;
    }
}

static void sub_02011FF8(ScreenFade *fade, const UnkStruct_02011738 *param1) {
    UnkStruct_0201184C *v0;

    fade->data = Heap_Alloc(fade->heapID, sizeof(UnkStruct_0201184C));
    v0 = (UnkStruct_0201184C *)fade->data;

    sub_02012090(v0, param1, fade->steps, fade->framesPerStep, fade->screen, fade->hwSettings, fade->hblanks, fade->heapID);
    fade->state++;
}

static BOOL sub_02012030(ScreenFade *fade) {
    UnkStruct_0201184C *v0;
    BOOL v1;
    BOOL v2 = 0;

    v0 = (UnkStruct_0201184C *)fade->data;

    switch (fade->state) {
    case 1:
        v1 = sub_020121A4(v0);

        if (v1 == 1) {
            FadeFinish_SimpleWipeInDirection(v0->unk_20, v0->unk_24, fade->screen);
            fade->state++;
        }
        break;
    case 2:
        sub_020121F4(v0);
        sub_02010EC8(&v0->unk_00);
        Heap_Free(fade->data);
        fade->data = NULL;
        fade->state++;
        v2 = 1;
        break;
    case 3:
        v2 = 1;
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return v2;
}

static void sub_02012090(UnkStruct_0201184C *param0, const UnkStruct_02011738 *param1, int param2, int param3, enum GFScreen screen, HardwareWindowSettings *hwSettings, ScreenFadeHBlanks *param6, enum HeapID heapID) {
    int v0;
    UnkStruct_02010FC0 *v1;

    param0->unk_0C = Heap_Alloc(heapID, sizeof(UnkStruct_0201184C_sub1) * param1->unk_08);
    GF_ASSERT(param0->unk_0C != NULL);
    param0->unk_10 = param1->unk_08;

    for (v0 = 0; v0 < param1->unk_08; v0++) {
        sub_02010AB0(&param0->unk_0C[v0].unk_00, &param0->unk_0C[v0].unk_20, &param0->unk_0C[v0].unk_10, param1->unk_00 + v0, param1->unk_04 + v0, param2);
    }

    sub_02010E64(&param0->unk_00, param1->windowID, screen, heapID);

    param0->unk_14 = param2;
    param0->unk_18 = param3;
    param0->unk_1C = 0;
    param0->unk_24 = hwSettings;
    param0->unk_28 = param6;
    param0->heapID = heapID;
    param0->unk_20 = param1->unk_0E;

    sub_02012204(param0);
    SysTask_CreateOnVWaitQueue(sub_02010F00, &param0->unk_00, LOCAL_TASK_PRIORITY);

    v1 = sub_02010EE0(&param0->unk_00, 0);
    sub_02010F84(hwSettings, (GXBlendPlaneMask)param1->wndInside, (GXBlendPlaneMask)param1->wndOutside, (enum HardwareWindow)param1->windowID, screen, v1->wndX[0][0], 0, v1->wndX[1][0], 192, param0->unk_20);

    if (param1->windowID == 0) {
        sub_02011068(param0->unk_24, GX_WNDMASK_W0, screen, param0->unk_20);
    } else {
        sub_02011068(param0->unk_24, GX_WNDMASK_W1, screen, param0->unk_20);
    }

    RequestEnableScreenHBlank(param0->unk_28, &param0->unk_00, sub_02010C38, screen, heapID);
}

static BOOL sub_020121A4(UnkStruct_0201184C *param0) {
    param0->unk_1C++;

    if (param0->unk_1C >= param0->unk_18) {
        param0->unk_1C = 0;

        if ((param0->unk_14 - 1) > 0) {
            param0->unk_14--;
            sub_02012290(param0);
            sub_02012204(param0);
            SysTask_CreateOnVWaitQueue(sub_02010F00, &param0->unk_00, LOCAL_TASK_PRIORITY);
        } else {
            RequestDisableScreenHBlank(param0->unk_28, param0->unk_00.screen, param0->heapID);
            return TRUE;
        }
    }

    return FALSE;
}

static void sub_020121F4(UnkStruct_0201184C *param0) {
    Heap_Free(param0->unk_0C);
    param0->unk_0C = NULL;
}

static void sub_02012204(UnkStruct_0201184C *param0) {
    int v0;
    UnkStruct_02010FC0 *v1 = sub_02010EE0(&param0->unk_00, 0);
    memset(v1->wndX, 0, 768);

    for (v0 = (param0->unk_10 - 1); v0 >= 0; v0--) {
        sub_02012238(&param0->unk_00, &param0->unk_0C[v0].unk_00);
    }
}

static void sub_02012238(CustomHBlankWindowParam *param0, UnkStruct_020101B0 *param1) {
    int v0;
    UnkStruct_02010FC0 *v1;
    UnkStruct_020101B0 v2;

    v1 = sub_02010EE0(param0, 0);

    v2.x0 = param1->x0 / 128;
    v2.y0 = param1->y0 / 128;
    v2.x1 = param1->x1 / 128;
    v2.y1 = param1->y1 / 128;

    for (v0 = v2.y0; v0 < v2.y1; v0++) {
        v1->wndX[0][v0] = v2.x0;
        v1->wndX[1][v0] = v2.x1;
    }
}

static void sub_02012290(UnkStruct_0201184C *param0) {
    int v0;

    for (v0 = 0; v0 < param0->unk_10; v0++) {
        sub_02010A8C(&param0->unk_0C[v0].unk_00, &param0->unk_0C[v0].unk_10);
    }
}

static void sub_020122B8(ScreenFade *fade, UnkStruct_0200FEA4 *param1) {
    UnkStruct_02011AFC *v0;

    fade->data = Heap_Alloc(fade->heapID, sizeof(UnkStruct_02011AFC));
    memset(fade->data, 0, sizeof(UnkStruct_02011AFC));

    v0 = fade->data;
    sub_02012358(v0, param1, fade->steps, fade->framesPerStep, fade->screen, fade->hwSettings, fade->hblanks, fade->heapID);

    fade->state++;
}

static BOOL sub_020122F8(ScreenFade *fade) {
    UnkStruct_02011AFC *v0;
    BOOL v1;
    BOOL v2 = 0;

    v0 = (UnkStruct_02011AFC *)fade->data;

    switch (fade->state) {
    case 1:
        v1 = sub_02012454(v0);

        if (v1 == 1) {
            FadeFinish_SimpleWipeInDirection(v0->deferToVBlank, v0->hwSettings, fade->screen);
            fade->state++;
        }
        break;
    case 2:
        sub_020124AC(v0);
        sub_02010EC8(&v0->unk_00);
        Heap_Free(fade->data);
        fade->data = NULL;
        fade->state++;
        v2 = 1;
        break;
    case 3:
        v2 = 1;
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return v2;
}

static void sub_02012358(UnkStruct_02011AFC *param0, UnkStruct_0200FEA4 *param1, int param2, int param3, enum GFScreen screen, HardwareWindowSettings *hwSettings, ScreenFadeHBlanks *param6, enum HeapID heapID) {
    UnkStruct_02010FC0 *v0;
    UnkStruct_02010FC0 *v1;

    param0->unk_0C.unk_00 = 0;
    param0->unk_0C.unk_04 = param1->unk_00;
    param0->unk_0C.unk_08 = param1->unk_02 - param1->unk_00;

    sub_02010E64(&param0->unk_00, 2, screen, heapID);

    param0->unk_18 = param2;
    param0->unk_1C = 0;
    param0->unk_20 = param3;
    param0->unk_24 = 0;
    param0->hwSettings = hwSettings;
    param0->hblanks = param6;
    param0->heapID = heapID;
    param0->deferToVBlank = param1->deferToVBlank;

    sub_020125D4(&param0->unk_0C, param0->unk_1C, param0->unk_18);
    sub_020124B0(param0);
    SysTask_CreateOnVWaitQueue(sub_02010F00, &param0->unk_00, LOCAL_TASK_PRIORITY);

    v0 = sub_02010EE0(&param0->unk_00, 0);
    v1 = sub_02010EE0(&param0->unk_00, 1);

    sub_02010F84(hwSettings, (GXBlendPlaneMask)param1->wndInside, (GXBlendPlaneMask)param1->wndOutside, HW_WINDOW_WND0, (enum GFScreen)screen, v0->wndX[0][0], 0, v0->wndX[1][0], 192, param0->deferToVBlank);
    sub_02010F84(hwSettings, (GXBlendPlaneMask)param1->wndInside, (GXBlendPlaneMask)param1->wndOutside, HW_WINDOW_WND1, (enum GFScreen)screen, v1->wndX[0][0], 0, v1->wndX[1][0], 192, param0->deferToVBlank);
    sub_02011068(hwSettings, (GXWndMask)(GX_WNDMASK_W0 | GX_WNDMASK_W1), screen, param0->deferToVBlank);
    RequestEnableScreenHBlank(param0->hblanks, &param0->unk_00, sub_02010C38, screen, heapID);
}

static BOOL sub_02012454(UnkStruct_02011AFC *param0) {
    param0->unk_24++;

    if (param0->unk_24 >= param0->unk_20) {
        param0->unk_24 = 0;

        if ((param0->unk_1C + 1) <= param0->unk_18) {
            param0->unk_1C++;

            sub_020125D4(&param0->unk_0C, param0->unk_1C, param0->unk_18);
            sub_020124B0(param0);
            SysTask_CreateOnVWaitQueue(sub_02010F00, &param0->unk_00, LOCAL_TASK_PRIORITY);
        } else {
            RequestDisableScreenHBlank(param0->hblanks, param0->unk_00.screen, param0->heapID);
            return TRUE;
        }
    }

    return FALSE;
}

static void sub_020124AC(UnkStruct_02011AFC *param0) {
    return;
}

static void sub_020124B0(UnkStruct_02011AFC *param0) {
    UnkStruct_02010FC0 *v0;
    UnkStruct_02010FC0 *v1;
    u16 v2;
    int v3, v4;
    int v5;

    v2 = param0->unk_0C.unk_00 % ((90 * 0xffff) / 360);
    v0 = sub_02010EE0(&param0->unk_00, 0);
    v1 = sub_02010EE0(&param0->unk_00, 1);

    for (v5 = 0; v5 < 96; v5++) {
        if (param0->unk_0C.unk_00 < ((90 * 0xffff) / 360)) {
            v3 = 128;
            v4 = sub_020109D8(v2, 96 - v5);

            if (v4 > 127) {
                v4 = 127;
            }

            v0->wndX[0][191 - v5] = v3 - v4;
            v0->wndX[1][191 - v5] = v3;

            v1->wndX[0][v5] = v3;
            v1->wndX[1][v5] = v3 + v4;
        } else {
            v0->wndX[0][191 - v5] = 0;
            v0->wndX[1][191 - v5] = 128;

            v1->wndX[0][v5] = 128;
            v1->wndX[1][v5] = 255;
        }
    }

    for (v5 = 96; v5 < 192; v5++) {
        if (param0->unk_0C.unk_00 < ((90 * 0xffff) / 360)) {
            v0->wndX[0][191 - v5] = 128;
            v0->wndX[1][191 - v5] = 128;

            v1->wndX[0][v5] = 128;
            v1->wndX[1][v5] = 128;
        } else {
            v3 = sub_020109D8(((90 * 0xffff) / 360) - v2, v5 - 96);

            if (v3 > 127) {
                v3 = 127;
            }

            v0->wndX[0][191 - v5] = 0;
            v0->wndX[1][191 - v5] = 128 - v3;

            v1->wndX[0][v5] = 128 + v3;
            v1->wndX[1][v5] = 255;
        }
    }
}

static void sub_020125D4(UnkStruct_02011C7C *param0, int param1, int param2) {
    int v0 = param0->unk_08 * param1;
    v0 = v0 / param2;

    param0->unk_00 = v0 + param0->unk_04;
}

static void sub_020125EC(ScreenFade *fade, UnkStruct_0200FF30 *param1) {
    UnkStruct_02011E04 *v0;

    fade->data = Heap_Alloc(fade->heapID, sizeof(UnkStruct_02011E04));
    memset(fade->data, 0, sizeof(UnkStruct_02011E04));

    v0 = fade->data;
    sub_0201268C(v0, param1, fade->steps, fade->framesPerStep, fade->screen, fade->hwSettings, fade->hblanks, fade->heapID);

    fade->state++;
}

static BOOL sub_0201262C(ScreenFade *fade) {
    UnkStruct_02011E04 *v0;
    BOOL v1;
    BOOL v2 = 0;

    v0 = (UnkStruct_02011E04 *)fade->data;

    switch (fade->state) {
    case 1:
        v1 = sub_0201275C(v0);

        if (v1 == 1) {
            FadeFinish_SimpleWipeInDirection(v0->deferToVBlank, v0->hwSettings, fade->screen);
            fade->state++;
        }
        break;
    case 2:
        sub_020127B4(v0);
        sub_02010EC8(&v0->unk_00);
        Heap_Free(fade->data);
        fade->data = NULL;
        fade->state++;
        v2 = 1;
        break;
    case 3:
        v2 = 1;
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return v2;
}

static void sub_0201268C(UnkStruct_02011E04 *param0, UnkStruct_0200FF30 *param1, int param2, int param3, enum GFScreen screen, HardwareWindowSettings *hwSettings, ScreenFadeHBlanks *param6, enum HeapID heapID) {
    UnkStruct_02010FC0 *v0;
    UnkStruct_02010FC0 *v1;

    param0->unk_0C.unk_00 = param1->unk_00;
    param0->unk_0C.unk_04 = param1->unk_00;
    param0->unk_0C.unk_08 = param1->unk_02 - param1->unk_00;

    sub_02010E64(&param0->unk_00, 2, screen, heapID);

    param0->unk_18 = param2;
    param0->unk_1C = 0;
    param0->unk_20 = param3;
    param0->unk_24 = 0;
    param0->hwSettings = hwSettings;
    param0->hblanks = param6;
    param0->heapID = heapID;
    param0->deferToVBlank = param1->deferToVBlank;

    sub_020127B8(param0);
    SysTask_CreateOnVWaitQueue(sub_02010F00, &param0->unk_00, LOCAL_TASK_PRIORITY);

    v0 = sub_02010EE0(&param0->unk_00, 0);
    v1 = sub_02010EE0(&param0->unk_00, 1);

    sub_02010F84(hwSettings, (GXBlendPlaneMask)param1->wndInside, (GXBlendPlaneMask)param1->wndOutside, HW_WINDOW_WND0, (enum GFScreen)screen, 0, 0, 255, 192, param0->deferToVBlank);
    sub_02010F84(hwSettings, (GXBlendPlaneMask)param1->wndInside, (GXBlendPlaneMask)param1->wndOutside, HW_WINDOW_WND1, (enum GFScreen)screen, 0, 0, 255, 192, param0->deferToVBlank);
    sub_02011068(hwSettings, (GXWndMask)(GX_WNDMASK_W0 | GX_WNDMASK_W1), screen, param0->deferToVBlank);
    RequestEnableScreenHBlank(param0->hblanks, &param0->unk_00, sub_02010C38, screen, heapID);
}

static BOOL sub_0201275C(UnkStruct_02011E04 *param0) {
    param0->unk_24++;

    if (param0->unk_24 >= param0->unk_20) {
        param0->unk_24 = 0;

        if ((param0->unk_1C + 1) <= param0->unk_18) {
            param0->unk_1C++;

            sub_02012884(&param0->unk_0C, param0->unk_1C, param0->unk_18);
            sub_020127B8(param0);
            SysTask_CreateOnVWaitQueue(sub_02010F00, &param0->unk_00, LOCAL_TASK_PRIORITY);
        } else {
            RequestDisableScreenHBlank(param0->hblanks, param0->unk_00.screen, param0->heapID);
            return TRUE;
        }
    }

    return FALSE;
}

static void sub_020127B4(UnkStruct_02011E04 *param0) {
    return;
}

static void sub_020127B8(UnkStruct_02011E04 *param0) {
    UnkStruct_02010FC0 *v0;
    UnkStruct_02010FC0 *v1;
    u16 v2;
    int v3, v4;
    int v5;

    v2 = param0->unk_0C.unk_00;
    v0 = sub_02010EE0(&param0->unk_00, 0);
    v1 = sub_02010EE0(&param0->unk_00, 1);

    for (v5 = 0; v5 < 96; v5++) {
        v3 = sub_020109D8(v2, 96 - v5);
        v4 = sub_020109D8(((90 * 0xffff) / 360) - v2, 96 - v5);

        if (v3 > 127) {
            v3 = 127;
        }

        if (v4 > 127) {
            v4 = 127;
        }

        v0->wndX[0][v5] = 128 - v4;
        v0->wndX[1][v5] = 128 - v3;

        v0->wndX[0][191 - v5] = 128 - v4;
        v0->wndX[1][191 - v5] = 128 - v3;

        v1->wndX[0][v5] = 128 + v3;
        v1->wndX[1][v5] = 128 + v4;

        v1->wndX[0][191 - v5] = 128 + v3;
        v1->wndX[1][191 - v5] = 128 + v4;
    }
}

static void sub_02012884(UnkStruct_02011F2C *param0, int param1, int param2) {
    int v0 = param0->unk_08 * param1;
    v0 = v0 / param2;

    param0->unk_00 = v0 + param0->unk_04;
}

static void BeginFade_SimpleWipeInDirection(ScreenFade *fade, FadeTemplate_SimpleWipeInDirection *param1) {
    FadeStruct_SimpleWipeInDirection *data;

    fade->data = Heap_Alloc(fade->heapID, sizeof(FadeStruct_SimpleWipeInDirection));
    memset(fade->data, 0, sizeof(FadeStruct_SimpleWipeInDirection));

    data = fade->data;
    InitFadeStruct_SimpleWipeInDirection(data, param1, fade->steps, fade->framesPerStep, fade->screen, fade->hwSettings, fade->hblanks, fade->heapID);

    fade->state++;
}

static BOOL RunFade_SimpleWipeInDirection(ScreenFade *fade) {
    FadeStruct_SimpleWipeInDirection *data;
    BOOL stepFinished;
    BOOL ret = FALSE;

    data = (FadeStruct_SimpleWipeInDirection *)fade->data;

    switch (fade->state) {
    case FADE_ACTIVE:
        stepFinished = FadeStep_SimpleWipeInDirection(data);

        if (stepFinished == TRUE) {
            FadeFinish_SimpleWipeInDirection(data->unk_324, data->hwSettings, fade->screen);
            fade->state++;
        }
        break;
    case FADE_CLEANUP:
        FadeCleanup_SimpleWipeInDirection(data);
        Heap_Free(fade->data);
        fade->data = NULL;
        fade->state++;
        ret = TRUE;
        break;
    case FADE_DONE:
        ret = TRUE;
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return ret;
}

static void InitFadeStruct_SimpleWipeInDirection(FadeStruct_SimpleWipeInDirection *data, FadeTemplate_SimpleWipeInDirection *tmplate, int steps, int framesPerStep, enum GFScreen screen, HardwareWindowSettings *hwSettings, ScreenFadeHBlanks *hblanks, enum HeapID heapID) {
    Fade_InitHBlankWindowPositionsBuffer(&data->unk_00, screen, 1, 0, 0);

    if (tmplate->unk_06 == 0) {
        memset(data->unk_00.unk_00[0].unk_00, 1, sizeof(u8) * 192);
        memset(data->unk_00.unk_00[0].unk_C0, 1, sizeof(u8) * 192);
    } else {
        memset(data->unk_00.unk_00[0].unk_00, 0, sizeof(u8) * 192);
        memset(data->unk_00.unk_00[0].unk_C0, 0, sizeof(u8) * 192);
    }

    data->param = tmplate->param;
    data->num = tmplate->num;
    data->unk_324 = tmplate->unk_06;
    data->heapID = heapID;
    data->steps = steps;
    data->unk_318 = 0;
    data->framesPerStep = framesPerStep;
    data->unk_320 = 0;
    data->hwSettings = hwSettings;
    data->hblanks = hblanks;

    sub_020110DC(hblanks, &data->unk_00, heapID);

    if (tmplate->unk_06 == 1) {
        sub_02010F84(hwSettings, GX_BLEND_PLANEMASK_BD, (GXBlendPlaneMask)GX_BLEND_ALL, HW_WINDOW_WND0, (enum GFScreen)screen, 0, 0, 0, 0, tmplate->unk_06);
    } else {
        sub_02010F84(hwSettings, (GXBlendPlaneMask)GX_BLEND_ALL, GX_BLEND_PLANEMASK_BD, HW_WINDOW_WND0, (enum GFScreen)screen, 0, 0, 0, 0, tmplate->unk_06);
    }

    sub_02011068(hwSettings, GX_WNDMASK_W0, screen, data->unk_324);
}

static BOOL FadeStep_SimpleWipeInDirection(FadeStruct_SimpleWipeInDirection *param0) {
    param0->unk_320++;

    if (param0->unk_320 >= param0->framesPerStep) {
        param0->unk_320 = 0;

        if ((param0->unk_318 + 1) <= param0->steps) {
            param0->unk_318++;

            sub_02012A90(param0);
            sub_020110C4(&param0->unk_00);
        } else {
            sub_020110F4(param0->hblanks, &param0->unk_00, param0->heapID);
            return TRUE;
        }
    }

    return FALSE;
}

static void FadeCleanup_SimpleWipeInDirection(FadeStruct_SimpleWipeInDirection *param0) {
    return;
}

static void sub_02012A90(FadeStruct_SimpleWipeInDirection *param0) {
    int v0;
    UnkStruct_02012174 *v1;
    const UnkStruct_0200F898 *v2;

    v1 = &param0->unk_00.unk_00[0];

    for (v0 = 0; v0 < param0->num; v0++) {
        v2 = &param0->param[v0];
        sub_02012ACC(v2, v1, param0->unk_318, param0->steps);
    }
}

static void sub_02012ACC(const UnkStruct_0200F898 *param0, UnkStruct_02012174 *param1, int param2, int param3) {
    int v0;
    int v1;
    int v2;
    int v3;
    int v4;
    int v5;

    v1 = (param0->y1 - param0->y0) * param2;
    v2 = v1 / param3;

    v2 += param0->y0;

    if (param0->y0 <= param0->y1) {
        v3 = param0->y0;
        v4 = param0->y1;
        v5 = param0->direction;
    } else {
        v3 = param0->y1;
        v4 = param0->y0;

        if (param0->direction == 0) {
            v5 = 1;
        } else {
            v5 = 0;
        }
    }

    for (v0 = v3; v0 < v4; v0++) {
        if (v0 == v2) {
            if (v5 == 0) {
                v5 = 1;
            } else {
                v5 = 0;
            }
        }

        param1->unk_00[v0] = v5;
    }
}

static void sub_02012B1C(ScreenFade *fade, UnkStruct_0201006C *param1) {
    UnkStruct_02012290 *v0;

    fade->data = Heap_Alloc(fade->heapID, sizeof(UnkStruct_02012290));
    memset(fade->data, 0, sizeof(UnkStruct_02012290));

    v0 = fade->data;

    if (param1->unk_00.deferToVBlank == 0) {
        sub_02012BE8(v0, param1, fade->steps, fade->framesPerStep, fade->screen, fade->hwSettings, fade->hblanks, fade->heapID);
    } else {
        sub_02012CDC(v0, param1, fade->steps, fade->framesPerStep, fade->screen, fade->hwSettings, fade->hblanks, fade->heapID);
    }

    fade->state++;
}

static BOOL sub_02012B80(ScreenFade *fade) {
    UnkStruct_02012290 *v0;
    BOOL v1;
    BOOL v2 = 0;

    v0 = (UnkStruct_02012290 *)fade->data;

    switch (fade->state) {
    case 1:
        if (v0->unk_386 == 0) {
            v1 = sub_02012C68(v0, fade);
        } else {
            v1 = sub_02012D4C(v0, fade);
        }

        if (v1 == 1) {
            FadeFinish_SimpleWipeInDirection(fade->direction, fade->hwSettings, fade->screen);
            fade->state++;
        }
        break;
    case 2:
        Heap_Free(fade->data);
        fade->data = NULL;
        fade->state++;
        v2 = 1;
        break;
    case 3:
        v2 = 1;
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return v2;
}

static void sub_02012BE8(UnkStruct_02012290 *param0, UnkStruct_0201006C *param1, int param2, int param3, enum GFScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, int param7) {
    int v0 = FX_Mul(param2 * FX32_ONE, param1->unk_14) >> FX32_SHIFT;

    param0->unk_384 = param2 - v0;
    param0->unk_380 = param1;
    param0->unk_386 = param1->unk_00.deferToVBlank;

    sub_020117A0(&param0->unk_00, &param1->unk_00, v0, param3, screen, param5);

    if (param1->unk_00.windowID == 0) {
        sub_02011068(param5, GX_WNDMASK_W0, screen, param1->unk_00.deferToVBlank);
    } else {
        sub_02011068(param5, GX_WNDMASK_W1, screen, param1->unk_00.deferToVBlank);
    }

    param0->unk_385 = 0;
}

static BOOL sub_02012C68(UnkStruct_02012290 *param0, ScreenFade *param1) {
    BOOL v0;
    BOOL v1 = 0;

    switch (param0->unk_385) {
    case 0:
        v0 = sub_020117FC(&param0->unk_00);

        if (v0 == 1) {
            param0->unk_385++;

            InitFadeStruct_SimpleWipeInDirection(&param0->unk_4C, &param0->unk_380->unk_0C, param0->unk_384, param1->framesPerStep, param1->screen, param1->hwSettings, param1->hblanks, param1->heapID);
        }
        break;
    case 1:
        v0 = FadeStep_SimpleWipeInDirection(&param0->unk_4C);

        if (v0 == 1) {
            v1 = 1;
            param0->unk_385++;
        }
        break;
    case 2:
        v1 = 1;
        break;
    }

    return v1;
}

static void sub_02012CDC(UnkStruct_02012290 *param0, UnkStruct_0201006C *param1, int param2, int param3, enum GFScreen screen, HardwareWindowSettings *param5, ScreenFadeHBlanks *param6, enum HeapID heapID) {
    int v0;

    param0->unk_384 = FX_Mul(param2 * FX32_ONE, param1->unk_14) >> FX32_SHIFT;

    v0 = param2 - param0->unk_384;

    param0->unk_380 = param1;
    param0->unk_386 = param1->unk_00.deferToVBlank;

    InitFadeStruct_SimpleWipeInDirection(&param0->unk_4C, &param0->unk_380->unk_0C, v0, param3, screen, param5, param6, heapID);

    param0->unk_385 = 0;
}

static BOOL sub_02012D4C(UnkStruct_02012290 *param0, ScreenFade *param1) {
    BOOL v0;
    BOOL v1 = 0;

    switch (param0->unk_385) {
    case 0:
        v0 = FadeStep_SimpleWipeInDirection(&param0->unk_4C);

        if (v0 == 1) {
            param0->unk_385++;
            sub_020117A0(&param0->unk_00, &param0->unk_380->unk_00, param0->unk_384, param1->framesPerStep, param1->screen, param1->hwSettings);

            if (param0->unk_380->unk_00.windowID == 0) {
                sub_02011068(param1->hwSettings, GX_WNDMASK_W0, param1->screen, param0->unk_380->unk_00.deferToVBlank);
            } else {
                sub_02011068(param1->hwSettings, GX_WNDMASK_W1, param1->screen, param0->unk_380->unk_00.deferToVBlank);
            }
        }
        break;
    case 1:
        v0 = sub_020117FC(&param0->unk_00);

        if (v0 == 1) {
            v1 = 1;
            param0->unk_385++;
        }
        break;
    case 2:
        v1 = 1;
        break;
    }

    return v1;
}

static void sub_02012DD8(ScreenFade *fade, const UnkStruct_02012DD8 *a1) {
    fade->data = Heap_Alloc(fade->heapID, sizeof(UnkHeapStruct_02012DD8));
    sub_02012E6C(fade->data, a1, fade->steps, fade->framesPerStep, fade->screen, fade->hwSettings, fade->hblanks, fade->heapID);
    ++fade->state;
}

static BOOL sub_02012E10(ScreenFade *fade) {
    UnkHeapStruct_02012DD8 *data = fade->data;
    BOOL ret = FALSE;

    switch (fade->state) {
    case FADE_ACTIVE:
        if (sub_02012F54(data) == TRUE) {
            FadeFinish_SimpleWipeInDirection(data->deferToVBlank, data->hwSettings, fade->screen);
            ++fade->state;
        }
        break;
    case FADE_CLEANUP:
        sub_02010EC8(&data->hblankParam);
        Heap_Free(fade->data);
        fade->data = NULL;
        ret = TRUE;
        ++fade->state;
        break;
    case FADE_DONE:
        ret = TRUE;
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return ret;
}

static void sub_02012E6C(UnkHeapStruct_02012DD8 *a0, const UnkStruct_02012DD8 *a1, int steps, int framesPerStep, enum GFScreen screen, HardwareWindowSettings *hwSettings, ScreenFadeHBlanks *hblanks, enum HeapID heapID) {
    sub_02010E64(&a0->hblankParam, a1->windowId, screen, heapID);
    a0->unk_14 = 0x7FFF80;
    a0->x_center = a1->unk_00;
    a0->y_center = a1->unk_02;
    a0->angle_0 = a1->unk_04;
    a0->angle_1 = a1->unk_04;
    a0->angleRate = 0xFFFF / steps;
    a0->steps = steps;
    a0->framesPerStep = framesPerStep;
    a0->curStepFrames = 0;
    a0->hwSettings = hwSettings;
    a0->hblanks = hblanks;
    a0->heapID = heapID;
    a0->deferToVBlank = a1->deferToVBlank;
    a0->windowID = (enum HardwareWindow)a1->windowId;
    a0->screen = screen;
    a0->unk_40 = TRUE;

    sub_020131AC(a0);
    SysTask_CreateOnVWaitQueue(sub_02010F00, &a0->hblankParam, LOCAL_TASK_PRIORITY);
    UnkStruct_02010FC0 *r0 = sub_02010EE0(&a0->hblankParam, 0);
    sub_02010F84(hwSettings,
        (GXBlendPlaneMask)a1->wndInside,
        (GXBlendPlaneMask)a1->wndOutside,
        (enum HardwareWindow)a1->windowId,
        screen,
        r0->wndX[0][0],
        0,
        r0->wndX[1][0],
        192,
        a0->deferToVBlank);
    if (a1->windowId == 0) {
        sub_02011068(hwSettings, GX_WNDMASK_W0, screen, a0->deferToVBlank);
    } else {
        sub_02011068(hwSettings, GX_WNDMASK_W1, screen, a0->deferToVBlank);
    }
    RequestEnableScreenHBlank(a0->hblanks, &a0->hblankParam, sub_02010C38, screen, heapID);
}

static BOOL sub_02012F54(UnkHeapStruct_02012DD8 *a0) {
    ++a0->curStepFrames;
    if (a0->curStepFrames >= a0->framesPerStep) {
        a0->curStepFrames = 0;
        if (a0->steps - 1 > 0) {
            a0->angle_1 += a0->angleRate;
            --a0->steps;
            while (a0->angle_1 >= 0xFFFF) {
                a0->angle_1 -= 0xFFFF;
            }
            while (a0->angle_1 < 0) {
                a0->angle_1 += 0xFFFF;
            }
            if (a0->angle_1 >= 0x7FFF && a0->angle_1 < a0->angle_0 && a0->unk_40 == TRUE) {
                sub_02010FEC(a0->hwSettings, a0->windowID, a0->screen, a0->deferToVBlank);
                a0->unk_40 = FALSE;
            }
            sub_020131AC(a0);
            SysTask_CreateOnVWaitQueue(sub_02010F00, a0, LOCAL_TASK_PRIORITY);
        } else {
            RequestDisableScreenHBlank(a0->hblanks, a0->hblankParam.screen, a0->heapID);
            return TRUE;
        }
    }

    return FALSE;
}

static void sub_02013004(int unused, int x_center, int y_center, int y_cur, int angle_0, int angle_1, int *x0_out, int *x1_out) {
    int ymin, ymax;
    int r;
    int x1, y1;
    int x2, y2;

    r = 0xFFFF;
    x1 = x_center + ((r * FX_CosIdx(angle_0)) >> FX32_SHIFT);
    y1 = y_center + ((r * FX_SinIdx(angle_0)) >> FX32_SHIFT);
    x2 = x_center + ((r * FX_CosIdx(angle_1)) >> FX32_SHIFT);
    y2 = y_center + ((r * FX_SinIdx(angle_1)) >> FX32_SHIFT);
    if (angle_1 - angle_0 == 0x7FFF) {
        if (0 <= y_cur && y_cur < y_center) {
            *x0_out = 0;
            *x1_out = 255;
        }
    } else if (0 <= angle_1 && angle_1 < 0x7FFF) {
        ymin = y1 < y_center ? y1 : y_center;
        ymax = y1 > y_center ? y1 : y_center;

        if (ymin <= y_cur && y_cur <= ymax) {
            *x0_out = (x1 - x_center) * (y_cur - y1) / (y1 - y_center) + x1;
        } else {
            *x0_out = (x2 - x_center) * (y_cur - y2) / (y2 - y_center) + x2;
        }
        *x0_out = MATH_CLAMP(*x0_out, 0, 255);
        *x1_out = 255;
    } else {
        ymin = y1 < y_center ? y1 : y_center;
        ymax = y1 > y_center ? y1 : y_center;
        if (ymin <= y_cur && y_cur <= ymax) {
            *x0_out = (x1 - x_center) * (y_cur - y1) / (y1 - y_center) + x1;
            *x0_out = MATH_CLAMP(*x0_out, 0, 255);
        } else {
            *x0_out = 0;
        }

        ymin = y2 < y_center ? y2 : y_center;
        ymax = y2 > y_center ? y2 : y_center;
        if (ymin <= y_cur && y_cur <= ymax) {
            *x1_out = (x2 - x_center) * (y_cur - y2) / (y2 - y_center) + x2;
            *x1_out = MATH_CLAMP(*x1_out, 0, 255);
        } else {
            *x1_out = *x0_out;
        }

        if (*x0_out > *x1_out) {
            int tmp = *x0_out;
            *x0_out = *x1_out;
            *x1_out = tmp;
        }
    }
}

static void sub_020131AC(UnkHeapStruct_02012DD8 *a0) {
    UnkStruct_02010FC0 *r4 = sub_02010EE0(&a0->hblankParam, 0);
    int x0, x1;

    for (int i = 0; i < 192; ++i) {
        sub_02013004(a0->unk_14, a0->x_center, a0->y_center, i, a0->angle_0, a0->angle_1, &x0, &x1);
        r4->wndX[0][i] = x0;
        r4->wndX[1][i] = x1;
    }
}
