#include "screen_fade.h"

#include "brightness.h"
#include "screen_fade_funcs.h"
#include "sys_task_api.h"

#define LOCAL_TASK_PRIORIITY 1024

enum ScreenFadeOrder {
    ORDER_SIMULTANEOUS,
    ORDER_MAIN_FIRST,
    ORDER_SUB_FIRST
};

typedef struct EnableHBlankTemplate {
    ScreenFadeHBlanks *hblanks;
    void *data;
    GFIntrCB callback;
    enum GFScreen screen;
} EnableHBlankTemplate;

typedef struct DisableHBlankTemplate {
    ScreenFadeHBlanks *hblanks;
    enum GFScreen screen;
} DisableHBlankTemplate;

typedef struct ScreenFadeParams {
    enum ScreenFadeOrder order;
    BOOL activeMain;
    BOOL activeSub;
    BOOL existsMain;
    BOOL existsSub;
} ScreenFadeParams;

typedef struct ScreenFadeManager {
    ScreenFadeParams screen;
    ScreenFade mainScreenFade;
    ScreenFade subScreenFade;
    ScreenFadeHBlanks hblanks;
    HardwareWindowSettings hwSettings;
    u16 active;
    u8 dummy_14E;
    u8 dummy_14F;
    u16 savedColor;
} ScreenFadeManager;

typedef BOOL (*FadeFunc)(ScreenFade *);

void HandleEndFade(ScreenFadeManager *manager);
BOOL DoFadeUpdateFrame(ScreenFadeParams *params, ScreenFade *fadeMain, ScreenFade *fadeSub);
void FadeWork_UpdateFrame(BOOL *running, ScreenFade *fade);
BOOL CallFadeFunc(ScreenFade *fade);
void sub_0200FE14(enum FadeMode fadeMode, ScreenFadeParams *params);
void sub_0200FE78(ScreenFadeParams *params, enum ScreenFadeOrder order, BOOL fadeMain, BOOL fadeSub);
void sub_0200FE84(ScreenFade *fade, enum FadeType type, int steps, int framesPerStep, enum FadeState state, void *data, enum GFScreen screen, HardwareWindowSettings *hwSettings, ScreenFadeHBlanks *hblanks, enum HeapID heapID, u16 color);
void sub_0200FEB0(ScreenFadeHBlanks *hblanks);
void sub_0200FECC(void *data);
void sub_0200FEE4(ScreenFadeHBlanks *hblanks, void *data, GFIntrCB callback, enum GFScreen screen);
void sub_0200FF5C(ScreenFadeHBlanks *hblanks, enum GFScreen screen);
void sub_0200FFD8(SysTask *task, void *data);
void sub_0200FFF8(SysTask *task, void *data);
void sub_02010014(void *arg);
u16 sub_02010018(ScreenFadeManager *manager, u16 color);
u16 sub_0201002C(ScreenFadeManager *manager);
void sub_02010050(SysTask *task, void *data);
void sub_02010064(ScreenFade *fade);
void sub_02010094(ScreenFade *fade);
void sub_020100C4(ScreenFadeManager *manager);

static const FadeFunc sScreenFadeFuncs[] = {
    FadeFunc_00,
    FadeFunc_01,
    FadeFunc_02,
    FadeFunc_03,
    FadeFunc_04,
    FadeFunc_05,
    FadeFunc_06,
    FadeFunc_07,
    FadeFunc_08,
    FadeFunc_09,
    FadeFunc_10,
    FadeFunc_11,
    FadeFunc_12,
    FadeFunc_13,
    FadeFunc_14,
    FadeFunc_15,
    FadeFunc_16,
    FadeFunc_17,
    FadeFunc_18,
    FadeFunc_19,
    FadeFunc_20,
    FadeFunc_21,
    FadeFunc_22,
    FadeFunc_23,
    FadeFunc_24,
    FadeFunc_25,
    FadeFunc_26,
    FadeFunc_27,
    FadeFunc_28,
    FadeFunc_29,
    FadeFunc_30,
    FadeFunc_31,
    FadeFunc_32,
    FadeFunc_33,
    FadeFunc_34,
    FadeFunc_35,
    FadeFunc_36,
    FadeFunc_37,
    FadeFunc_38,
    FadeFunc_39,
    FadeFunc_40,
    FadeFunc_41,
    FadeFunc_42,
};

static ScreenFadeManager sScreenFadeManager;

void BeginNormalPaletteFade(enum FadeMode fadeMode, enum FadeType typeMain, enum FadeType typeSub, u16 color, int steps, int framesPerStep, enum HeapID heapID) {
    GF_ASSERT(steps != 0);
    GF_ASSERT(framesPerStep != 0);
    GF_ASSERT(!sScreenFadeManager.active);

    ScreenFadeManager *manager = &sScreenFadeManager;
    sub_020100C4(manager);
    sub_0200FE14(fadeMode, &manager->screen);
    sub_0200FEB0(&manager->hblanks);

    u16 fadeColor = sub_02010018(manager, color);
    sub_0200FE84(&manager->mainScreenFade, typeMain, steps, framesPerStep, FADE_IDLE, NULL, SCREEN_MAIN, &manager->hwSettings, &manager->hblanks, heapID, fadeColor);
    sub_0200FE84(&manager->subScreenFade, typeSub, steps, framesPerStep, FADE_IDLE, NULL, SCREEN_SUB, &manager->hwSettings, &manager->hblanks, heapID, fadeColor);

    manager->active = TRUE;
    FadeWork_UpdateFrame(&manager->screen.activeMain, &manager->mainScreenFade);
    FadeWork_UpdateFrame(&manager->screen.activeSub, &manager->subScreenFade);

    if (manager->screen.existsMain) {
        sub_02010064(&manager->mainScreenFade);
        manager->dummy_14E = 1;
    }

    if (manager->screen.existsSub) {
        sub_02010064(&manager->subScreenFade);
        manager->dummy_14F = 1;
    }
}

void HandleFadeUpdateFrame(void) {
    ScreenFadeManager *manager = &sScreenFadeManager;
    if (manager->active && DoFadeUpdateFrame(&manager->screen, &manager->mainScreenFade, &manager->subScreenFade) == TRUE) {
        HandleEndFade(manager);
    }
}

BOOL IsPaletteFadeFinished(void) {
    return !sScreenFadeManager.active;
}

void sub_0200FB70(void) {
    sub_0200FF5C(&sScreenFadeManager.hblanks, SCREEN_MAIN);
    sub_0200FF5C(&sScreenFadeManager.hblanks, SCREEN_SUB);

    if (sScreenFadeManager.screen.activeMain) {
        sScreenFadeManager.mainScreenFade.state = FADE_CLEANUP;
    }

    if (sScreenFadeManager.screen.activeSub) {
        sScreenFadeManager.subScreenFade.state = FADE_CLEANUP;
    }

    FadeWork_UpdateFrame(&sScreenFadeManager.screen.activeMain, &sScreenFadeManager.mainScreenFade);
    FadeWork_UpdateFrame(&sScreenFadeManager.screen.activeSub, &sScreenFadeManager.subScreenFade);

    sScreenFadeManager.active = 0;
    sScreenFadeManager.dummy_14E = 0;
    sScreenFadeManager.dummy_14F = 0;

    sub_020100C4(&sScreenFadeManager);
}

void ResetVisibleHardwareWindows(enum GFScreen screen) {
    SetVisibleHardwareWindows(GX_WNDMASK_NONE, screen);
}

void SetMasterBrightnessNeutral(enum GFScreen screen) {
    SetMasterBrightness(screen, BRIGHTNESS_NORMAL);
}

void sub_0200FBF4(enum GFScreen screen, u16 color) {
    if (color == RGB_SAVED) {
        color = sScreenFadeManager.savedColor;
    }

    int brightness;
    if (color == RGB_WHITE) {
        brightness = BRIGHTNESS_WHITE;
    } else {
        brightness = BRIGHTNESS_BLACK;
    }

    SetMasterBrightness(screen, brightness);
}

void sub_0200FC20(u16 color) {
    if (color == RGB_SAVED) {
        color = sScreenFadeManager.savedColor;
    }

    int brightness;
    if (color == RGB_WHITE) {
        brightness = BRIGHTNESS_WHITE;
    } else {
        brightness = BRIGHTNESS_BLACK;
    }

    SetMasterBrightness(SCREEN_MAIN, brightness);
    SetMasterBrightness(SCREEN_SUB, brightness);
    sScreenFadeManager.savedColor = color;
}

void sub_0200FC60(enum GFScreen screen, u16 color) {
    if (color == RGB_SAVED) {
        color = sScreenFadeManager.savedColor;
    }

    if (screen == SCREEN_MAIN) {
        GX_LoadBGPltt((void *)&color, 0, sizeof(u16));
    } else {
        GXS_LoadBGPltt((void *)&color, 0, sizeof(u16));
    }

    RequestVisibleHardwareWindows(&sScreenFadeManager.hwSettings, GX_WNDMASK_W0, screen);
    RequestHardwareWindowMaskInsidePlane(&sScreenFadeManager.hwSettings, (GXPlaneMask)(GX_BLEND_PLANEMASK_BD | GX_BLEND_PLANEMASK_OBJ | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG0), FALSE, HW_WINDOW_WND0, screen);
    RequestHardwareWindowDimensions(&sScreenFadeManager.hwSettings, 0, 0, 0, 0, HW_WINDOW_WND0, screen);
    RequestHardwareWindowMaskOutsidePlane(&sScreenFadeManager.hwSettings, GX_BLEND_PLANEMASK_BD, FALSE, screen);
}

void sub_0200FCDC(u16 color) {
    GX_LoadBGPltt((void *)&color, 0, sizeof(u16));
    GXS_LoadBGPltt((void *)&color, 0, sizeof(u16));
}

void SetMasterBrightness(enum GFScreen screen, int brightness) {
    if (screen == SCREEN_MAIN) {
        GX_SetMasterBrightness(brightness);
    } else {
        GXS_SetMasterBrightness(brightness);
    }
}

void HandleEndFade(ScreenFadeManager *manager) {
    manager->active = FALSE;
    manager->savedColor = sub_0201002C(manager);

    if (manager->screen.existsMain) {
        sub_02010094(&manager->mainScreenFade);
        if (manager->mainScreenFade.direction == FADE_IN) {
            sScreenFadeManager.dummy_14E = 0;
        }
    }

    if (manager->screen.existsSub) {
        sub_02010094(&manager->subScreenFade);
        if (manager->mainScreenFade.direction == FADE_IN) {
            sScreenFadeManager.dummy_14F = 0;
        }
    }

    sub_020100C4(manager);
}

BOOL DoFadeUpdateFrame(ScreenFadeParams *screen, ScreenFade *fadeMain, ScreenFade *fadeSub) {
    switch (screen->order) {
    case ORDER_SIMULTANEOUS:
        FadeWork_UpdateFrame(&screen->activeMain, fadeMain);
        FadeWork_UpdateFrame(&screen->activeSub, fadeSub);
        break;

    case ORDER_MAIN_FIRST:
        if (screen->activeMain) {
            FadeWork_UpdateFrame(&screen->activeMain, fadeMain);
        } else {
            FadeWork_UpdateFrame(&screen->activeSub, fadeSub);
        }
        break;

    case ORDER_SUB_FIRST:
        if (screen->activeSub) {
            FadeWork_UpdateFrame(&screen->activeSub, fadeSub);
        } else {
            FadeWork_UpdateFrame(&screen->activeMain, fadeMain);
        }
        break;
    }

    if (screen->activeMain == FALSE && screen->activeSub == FALSE) {
        return TRUE;
    }

    return FALSE;
}

void FadeWork_UpdateFrame(BOOL *running, ScreenFade *fade) {
    if (*running && CallFadeFunc(fade) == TRUE) {
        *running = FALSE;
    }
}

BOOL CallFadeFunc(ScreenFade *fade) {
    return sScreenFadeFuncs[fade->type](fade);
}

void sub_0200FE14(enum FadeMode mode, ScreenFadeParams *params) {
    switch (mode) {
    case FADE_BOTH_SCREENS:
        sub_0200FE78(params, ORDER_SIMULTANEOUS, TRUE, TRUE);
        break;

    case FADE_MAIN_THEN_SUB:
        sub_0200FE78(params, ORDER_MAIN_FIRST, TRUE, TRUE);
        break;

    case FADE_SUB_THEN_MAIN:
        sub_0200FE78(params, ORDER_SUB_FIRST, TRUE, TRUE);
        break;

    case FADE_MAIN_ONLY:
        sub_0200FE78(params, ORDER_MAIN_FIRST, TRUE, FALSE);
        break;

    case FADE_SUB_ONLY:
        sub_0200FE78(params, ORDER_SUB_FIRST, FALSE, TRUE);
        break;
    }
}

void sub_0200FE78(ScreenFadeParams *params, enum ScreenFadeOrder order, BOOL fadeMain, BOOL fadeSub) {
    params->order = order;
    params->activeMain = fadeMain;
    params->activeSub = fadeSub;
    params->existsMain = fadeMain;
    params->existsSub = fadeSub;
}

void sub_0200FE84(ScreenFade *fade, enum FadeType type, int steps, int framesPerStep, enum FadeState state, void *data, enum GFScreen screen, HardwareWindowSettings *hwSettings, ScreenFadeHBlanks *hblanks, enum HeapID heapID, u16 color) {
    fade->type = type;
    fade->steps = steps;
    fade->framesPerStep = framesPerStep;
    fade->state = state;
    fade->data = data;
    fade->screen = screen;
    fade->hwSettings = hwSettings;
    fade->hblanks = hblanks;
    fade->heapID = heapID;
    fade->color = color;
}

void sub_0200FEB0(ScreenFadeHBlanks *hblanks) {
    for (int screen = 0; screen < SCREEN_MAX; screen++) {
        hblanks->data[screen] = NULL;
        hblanks->callback[screen] = sub_02010014;
        hblanks->running[screen] = FALSE;
    }
}

void sub_0200FECC(void *data) {
    ScreenFadeHBlanks *hblanks = data;
    for (int screen = 0; screen < SCREEN_MAX; screen++) {
        hblanks->callback[screen](hblanks->data[screen]);
    }
}

void sub_0200FEE4(ScreenFadeHBlanks *hblanks, void *data, GFIntrCB callback, enum GFScreen screen) {
    u8 validCallback = TRUE;
    GF_ASSERT(hblanks->running[screen] == FALSE);
    GF_ASSERT(hblanks->callback[screen] != NULL);

    if (hblanks->running[SCREEN_MAIN] == FALSE && hblanks->running[SCREEN_SUB] == FALSE) {
        validCallback = Main_SetHBlankIntrCB(sub_0200FECC, hblanks);
    }

    GF_ASSERT(validCallback == TRUE);

    hblanks->data[screen] = data;

    if (callback) {
        hblanks->callback[screen] = callback;
    } else {
        hblanks->callback[screen] = sub_02010014;
    }

    hblanks->running[screen] = TRUE;
}

void sub_0200FF5C(ScreenFadeHBlanks *hblanks, enum GFScreen screen) {
    hblanks->running[screen] = FALSE;

    if (hblanks->running[SCREEN_MAIN] == FALSE && hblanks->running[SCREEN_SUB] == FALSE) {
        HBlankInterruptDisable();
    }

    hblanks->callback[screen] = sub_02010014;
    hblanks->data[screen] = NULL;
}

void sub_0200FF88(ScreenFadeHBlanks *hblanks, void *data, GFIntrCB callback, enum GFScreen screen, enum HeapID heapID) {
    EnableHBlankTemplate *template = Heap_AllocAtEnd(heapID, sizeof(EnableHBlankTemplate));
    template->hblanks = hblanks;
    template->data = data;
    template->callback = callback;
    template->screen = screen;

    SysTask_CreateOnVWaitQueue(sub_0200FFD8, template, LOCAL_TASK_PRIORIITY);
}

void sub_0200FFB4(ScreenFadeHBlanks *hblanks, enum GFScreen screen, enum HeapID heapID) {
    DisableHBlankTemplate *template = Heap_AllocAtEnd(heapID, sizeof(DisableHBlankTemplate));
    template->hblanks = hblanks;
    template->screen = screen;

    SysTask_CreateOnVWaitQueue(sub_0200FFF8, template, LOCAL_TASK_PRIORIITY);
}

void sub_0200FFD8(SysTask *task, void *data) {
    EnableHBlankTemplate *template = data;
    sub_0200FEE4(template->hblanks, template->data, template->callback, template->screen);
    SysTask_Destroy(task);
    Heap_Free(data);
}

void sub_0200FFF8(SysTask *task, void *data) {
    DisableHBlankTemplate *template = data;
    sub_0200FF5C(template->hblanks, template->screen);
    SysTask_Destroy(task);
    Heap_Free(data);
}

void sub_02010014(void *arg) {
}

u16 sub_02010018(ScreenFadeManager *manager, u16 color) {
    if (color == RGB_SAVED) {
        return manager->savedColor;
    }

    return color;
}

u16 sub_0201002C(ScreenFadeManager *manager) {
    const ScreenFade *fade;
    if (manager->screen.existsMain == TRUE) {
        fade = &manager->mainScreenFade;
    } else {
        fade = &manager->subScreenFade;
    }

    if (fade->direction == FADE_OUT) {
        return fade->color;
    }

    return manager->savedColor;
}

void sub_02010050(SysTask *task, void *data) {
    ScreenFade *fade = data;
    SetMasterBrightness(fade->screen, BRIGHTNESS_NORMAL);
    SysTask_Destroy(task);
}

void sub_02010064(ScreenFade *fade) {
    if (fade->direction == FADE_IN
        && (fade->color == RGB_WHITE || fade->color == RGB_BLACK)
        && fade->method == FADE_BY_WINDOW) {
        SysTask_CreateOnVWaitQueue(sub_02010050, fade, LOCAL_TASK_PRIORIITY);
    }
}

void sub_02010094(ScreenFade *fade) {
    if (fade->direction == FADE_OUT
        && (fade->color == RGB_WHITE || fade->color == RGB_BLACK)
        && fade->method == FADE_BY_WINDOW) {
        sub_0200FBF4(fade->screen, fade->color);
        ResetVisibleHardwareWindows(fade->screen);
    }
}

void sub_020100C4(ScreenFadeManager *manager) {
    memset(&manager->screen, 0, sizeof(ScreenFadeParams));
    memset(&manager->mainScreenFade, 0, sizeof(ScreenFade));
    memset(&manager->subScreenFade, 0, sizeof(ScreenFade));
    memset(&manager->hblanks, 0, sizeof(ScreenFadeHBlanks));
    memset(&manager->hwSettings, 0, sizeof(HardwareWindowSettings));
}
