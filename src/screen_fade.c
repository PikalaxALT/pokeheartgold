#include "screen_fade.h"

#include "brightness.h"
#include "screen_fade_funcs.h"
#include "sys_task_api.h"

#define LOCAL_TASK_PRIORITY 1024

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
static void SetupScreenFadeParams(enum FadeMode fadeMode, ScreenFadeParams *params);
static void InitScreenFadeParams(ScreenFadeParams *params, enum ScreenFadeOrder order, BOOL fadeMain, BOOL fadeSub);
static void InitScreenFade(ScreenFade *fade, enum FadeType type, int steps, int framesPerStep, enum FadeState state, void *data, enum GFScreen screen, HardwareWindowSettings *hwSettings, ScreenFadeHBlanks *hblanks, enum HeapID heapID, u16 color);
static void ClearHBlanks(ScreenFadeHBlanks *hblanks);
static void RunHBlankCallbacks(void *data);
static void EnableScreenHBlank(ScreenFadeHBlanks *hblanks, void *data, GFIntrCB callback, enum GFScreen screen);
static void DisableScreenHBlank(ScreenFadeHBlanks *hblanks, enum GFScreen screen);
static void Task_EnableScreenHBlank(SysTask *task, void *data);
static void Task_DisableScreenHBlank(SysTask *task, void *data);
static void DummyHBlankCallback(void *arg);
static u16 GetFadeColor(ScreenFadeManager *manager, u16 color);
static u16 GetSavedFadeColor(ScreenFadeManager *manager);
static void Task_ResetScreenMasterBrightness(SysTask *task, void *data);
static void RequestResetScreenMasterBrightness(ScreenFade *fade);
static void ResetWindowScreenFade(ScreenFade *fade);
static void ZeroScreenFadeManager(ScreenFadeManager *manager);

static const FadeFunc sScreenFadeFuncs[] = {
    [FADE_TYPE_BRIGHTNESS_OUT] = FadeFunc_BrightnessOut,
    [FADE_TYPE_BRIGHTNESS_IN] = FadeFunc_BrightnessIn,
    [FADE_TYPE_DOWNWARD_OUT] = FadeFunc_DownwardOut,
    [FADE_TYPE_DOWNWARD_IN] = FadeFunc_DownwardIn,
    [FADE_TYPE_UPWARD_OUT] = FadeFunc_UpwardOut,
    [FADE_TYPE_UPWARD_IN] = FadeFunc_UpwardIn,
    [FADE_TYPE_RIGHT_TO_LEFT_OUT] = FadeFunc_RightToLeftOut,
    [FADE_TYPE_LEFT_TO_RIGHT_IN] = FadeFunc_LeftToRightIn,
    [FADE_TYPE_CAMERA_SHUTTER_CLOSE] = FadeFunc_CameraShutterClose,
    [FADE_TYPE_CAMERA_SHUTTER_OPEN] = FadeFunc_CameraShutterOpen,
    [FADE_TYPE_SEPARATE_FROM_MIDDLE_V] = FadeFunc_SeparateFromMiddleV,
    [FADE_TYPE_JOIN_IN_MIDDLE_V] = FadeFunc_JoinInMiddleV,
    [FADE_TYPE_SHUTTER_DOORS_CLOSE] = FadeFunc_ShutterDoorsClose,
    [FADE_TYPE_SHUTTER_DOORS_OPEN] = FadeFunc_ShutterDoorsOpen,
    [FADE_TYPE_SEPARATE_FROM_MIDDLE_H] = FadeFunc_SeparateFromMiddleH,
    [FADE_TYPE_JOIN_IN_MIDDLE_H] = FadeFunc_JoinInMiddleH,
    [FADE_TYPE_UNK_16] = FadeFunc_16,
    [FADE_TYPE_UNK_17] = FadeFunc_17,
    [FADE_TYPE_UNK_18] = FadeFunc_18,
    [FADE_TYPE_UNK_19] = FadeFunc_19,
    [FADE_TYPE_UNK_20] = FadeFunc_20,
    [FADE_TYPE_UNK_21] = FadeFunc_21,
    [FADE_TYPE_LINEAR_OUT_TO_CENTER] = FadeFunc_LinearOutToCenter,
    [FADE_TYPE_LINEAR_IN_FROM_CENTER] = FadeFunc_LinearInFromCenter,
    [FADE_TYPE_LINEAR_OUT_FROM_CENTER] = FadeFunc_LinearOutFromCenter,
    [FADE_TYPE_LINEAR_IN_TO_CENTER] = FadeFunc_LinearInToCenter,
    [FADE_TYPE_UNK_26] = FadeFunc_26,
    [FADE_TYPE_UNK_27] = FadeFunc_27,
    [FADE_TYPE_UNK_28] = FadeFunc_28,
    [FADE_TYPE_UNK_29] = FadeFunc_29,
    [FADE_TYPE_UNK_30] = FadeFunc_30,
    [FADE_TYPE_UNK_31] = FadeFunc_31,
    [FADE_TYPE_UNK_32] = FadeFunc_32,
    [FADE_TYPE_UNK_33] = FadeFunc_33,
    [FADE_TYPE_UNK_34] = FadeFunc_34,
    [FADE_TYPE_UNK_35] = FadeFunc_35,
    [FADE_TYPE_UNK_36] = FadeFunc_36,
    [FADE_TYPE_UNK_37] = FadeFunc_37,
    [FADE_TYPE_UNK_38] = FadeFunc_38,
    [FADE_TYPE_UNK_39] = FadeFunc_39,
    [FADE_TYPE_UNK_40] = FadeFunc_40,
    [FADE_TYPE_UNK_41] = FadeFunc_41,
    [FADE_TYPE_UNK_42] = FadeFunc_42,
};

static ScreenFadeManager sScreenFadeManager;

void BeginNormalPaletteFade(enum FadeMode fadeMode, enum FadeType typeMain, enum FadeType typeSub, u16 color, int steps, int framesPerStep, enum HeapID heapID) {
    GF_ASSERT(steps != 0);
    GF_ASSERT(framesPerStep != 0);
    GF_ASSERT(!sScreenFadeManager.active);

    ScreenFadeManager *manager = &sScreenFadeManager;
    ZeroScreenFadeManager(manager);
    SetupScreenFadeParams(fadeMode, &manager->screen);
    ClearHBlanks(&manager->hblanks);

    u16 fadeColor = GetFadeColor(manager, color);
    InitScreenFade(&manager->mainScreenFade, typeMain, steps, framesPerStep, FADE_IDLE, NULL, SCREEN_MAIN, &manager->hwSettings, &manager->hblanks, heapID, fadeColor);
    InitScreenFade(&manager->subScreenFade, typeSub, steps, framesPerStep, FADE_IDLE, NULL, SCREEN_SUB, &manager->hwSettings, &manager->hblanks, heapID, fadeColor);

    manager->active = TRUE;
    FadeWork_UpdateFrame(&manager->screen.activeMain, &manager->mainScreenFade);
    FadeWork_UpdateFrame(&manager->screen.activeSub, &manager->subScreenFade);

    if (manager->screen.existsMain) {
        RequestResetScreenMasterBrightness(&manager->mainScreenFade);
        manager->dummy_14E = 1;
    }

    if (manager->screen.existsSub) {
        RequestResetScreenMasterBrightness(&manager->subScreenFade);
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

void FinishScreenFade(void) {
    DisableScreenHBlank(&sScreenFadeManager.hblanks, SCREEN_MAIN);
    DisableScreenHBlank(&sScreenFadeManager.hblanks, SCREEN_SUB);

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

    ZeroScreenFadeManager(&sScreenFadeManager);
}

void ResetVisibleHardwareWindows(enum GFScreen screen) {
    SetVisibleHardwareWindows(GX_WNDMASK_NONE, screen);
}

void SetMasterBrightnessNeutral(enum GFScreen screen) {
    SetMasterBrightness(screen, BRIGHTNESS_NORMAL);
}

void SetScreenColorBrightness(enum GFScreen screen, u16 color) {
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

void SetColorBrightness(u16 color) {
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

void SetupScreenFadeRegisters(enum GFScreen screen, u16 color) {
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

void SetScreenBackgroundColor(u16 color) {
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
    manager->savedColor = GetSavedFadeColor(manager);

    if (manager->screen.existsMain) {
        ResetWindowScreenFade(&manager->mainScreenFade);
        if (manager->mainScreenFade.direction == FADE_IN) {
            sScreenFadeManager.dummy_14E = 0;
        }
    }

    if (manager->screen.existsSub) {
        ResetWindowScreenFade(&manager->subScreenFade);
        if (manager->mainScreenFade.direction == FADE_IN) {
            sScreenFadeManager.dummy_14F = 0;
        }
    }

    ZeroScreenFadeManager(manager);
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

static void SetupScreenFadeParams(enum FadeMode mode, ScreenFadeParams *params) {
    switch (mode) {
    case FADE_BOTH_SCREENS:
        InitScreenFadeParams(params, ORDER_SIMULTANEOUS, TRUE, TRUE);
        break;

    case FADE_MAIN_THEN_SUB:
        InitScreenFadeParams(params, ORDER_MAIN_FIRST, TRUE, TRUE);
        break;

    case FADE_SUB_THEN_MAIN:
        InitScreenFadeParams(params, ORDER_SUB_FIRST, TRUE, TRUE);
        break;

    case FADE_MAIN_ONLY:
        InitScreenFadeParams(params, ORDER_MAIN_FIRST, TRUE, FALSE);
        break;

    case FADE_SUB_ONLY:
        InitScreenFadeParams(params, ORDER_SUB_FIRST, FALSE, TRUE);
        break;
    }
}

static void InitScreenFadeParams(ScreenFadeParams *params, enum ScreenFadeOrder order, BOOL fadeMain, BOOL fadeSub) {
    params->order = order;
    params->activeMain = fadeMain;
    params->activeSub = fadeSub;
    params->existsMain = fadeMain;
    params->existsSub = fadeSub;
}

static void InitScreenFade(ScreenFade *fade, enum FadeType type, int steps, int framesPerStep, enum FadeState state, void *data, enum GFScreen screen, HardwareWindowSettings *hwSettings, ScreenFadeHBlanks *hblanks, enum HeapID heapID, u16 color) {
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

static void ClearHBlanks(ScreenFadeHBlanks *hblanks) {
    for (int screen = 0; screen < SCREEN_MAX; screen++) {
        hblanks->data[screen] = NULL;
        hblanks->callback[screen] = DummyHBlankCallback;
        hblanks->running[screen] = FALSE;
    }
}

static void RunHBlankCallbacks(void *data) {
    ScreenFadeHBlanks *hblanks = data;
    for (int screen = 0; screen < SCREEN_MAX; screen++) {
        hblanks->callback[screen](hblanks->data[screen]);
    }
}

static void EnableScreenHBlank(ScreenFadeHBlanks *hblanks, void *data, GFIntrCB callback, enum GFScreen screen) {
    u8 validCallback = TRUE;
    GF_ASSERT(hblanks->running[screen] == FALSE);
    GF_ASSERT(hblanks->callback[screen] != NULL);

    if (hblanks->running[SCREEN_MAIN] == FALSE && hblanks->running[SCREEN_SUB] == FALSE) {
        validCallback = Main_SetHBlankIntrCB(RunHBlankCallbacks, hblanks);
    }

    GF_ASSERT(validCallback == TRUE);

    hblanks->data[screen] = data;

    if (callback) {
        hblanks->callback[screen] = callback;
    } else {
        hblanks->callback[screen] = DummyHBlankCallback;
    }

    hblanks->running[screen] = TRUE;
}

static void DisableScreenHBlank(ScreenFadeHBlanks *hblanks, enum GFScreen screen) {
    hblanks->running[screen] = FALSE;

    if (hblanks->running[SCREEN_MAIN] == FALSE && hblanks->running[SCREEN_SUB] == FALSE) {
        HBlankInterruptDisable();
    }

    hblanks->callback[screen] = DummyHBlankCallback;
    hblanks->data[screen] = NULL;
}

void RequestEnableScreenHBlank(ScreenFadeHBlanks *hblanks, void *data, GFIntrCB callback, enum GFScreen screen, enum HeapID heapID) {
    EnableHBlankTemplate *template = Heap_AllocAtEnd(heapID, sizeof(EnableHBlankTemplate));
    template->hblanks = hblanks;
    template->data = data;
    template->callback = callback;
    template->screen = screen;

    SysTask_CreateOnVWaitQueue(Task_EnableScreenHBlank, template, LOCAL_TASK_PRIORITY);
}

void RequestDisableScreenHBlank(ScreenFadeHBlanks *hblanks, enum GFScreen screen, enum HeapID heapID) {
    DisableHBlankTemplate *template = Heap_AllocAtEnd(heapID, sizeof(DisableHBlankTemplate));
    template->hblanks = hblanks;
    template->screen = screen;

    SysTask_CreateOnVWaitQueue(Task_DisableScreenHBlank, template, LOCAL_TASK_PRIORITY);
}

static void Task_EnableScreenHBlank(SysTask *task, void *data) {
    EnableHBlankTemplate *template = data;
    EnableScreenHBlank(template->hblanks, template->data, template->callback, template->screen);
    SysTask_Destroy(task);
    Heap_Free(data);
}

static void Task_DisableScreenHBlank(SysTask *task, void *data) {
    DisableHBlankTemplate *template = data;
    DisableScreenHBlank(template->hblanks, template->screen);
    SysTask_Destroy(task);
    Heap_Free(data);
}

static void DummyHBlankCallback(void *arg) {
}

static u16 GetFadeColor(ScreenFadeManager *manager, u16 color) {
    if (color == RGB_SAVED) {
        return manager->savedColor;
    }

    return color;
}

static u16 GetSavedFadeColor(ScreenFadeManager *manager) {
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

static void Task_ResetScreenMasterBrightness(SysTask *task, void *data) {
    ScreenFade *fade = data;
    SetMasterBrightness(fade->screen, BRIGHTNESS_NORMAL);
    SysTask_Destroy(task);
}

static void RequestResetScreenMasterBrightness(ScreenFade *fade) {
    if (fade->direction == FADE_IN
        && (fade->color == RGB_WHITE || fade->color == RGB_BLACK)
        && fade->method == FADE_BY_WINDOW) {
        SysTask_CreateOnVWaitQueue(Task_ResetScreenMasterBrightness, fade, LOCAL_TASK_PRIORITY);
    }
}

static void ResetWindowScreenFade(ScreenFade *fade) {
    if (fade->direction == FADE_OUT
        && (fade->color == RGB_WHITE || fade->color == RGB_BLACK)
        && fade->method == FADE_BY_WINDOW) {
        SetScreenColorBrightness(fade->screen, fade->color);
        ResetVisibleHardwareWindows(fade->screen);
    }
}

static void ZeroScreenFadeManager(ScreenFadeManager *manager) {
    memset(&manager->screen, 0, sizeof(ScreenFadeParams));
    memset(&manager->mainScreenFade, 0, sizeof(ScreenFade));
    memset(&manager->subScreenFade, 0, sizeof(ScreenFade));
    memset(&manager->hblanks, 0, sizeof(ScreenFadeHBlanks));
    memset(&manager->hwSettings, 0, sizeof(HardwareWindowSettings));
}
