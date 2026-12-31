#include "screen_fade.h"

#include "brightness.h"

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

BOOL DoFadeUpdateFrame(ScreenFadeParams *params, ScreenFade *fadeMain, ScreenFade *fadeSub);
void HandleEndFade(ScreenFadeManager *manager);
void FadeWork_UpdateFrame(BOOL *active, ScreenFade *fade);
void sub_0200FE14(enum FadeMode fadeMode, ScreenFadeParams *params);
void sub_0200FE84(ScreenFade *fade, enum FadeType type, int steps, int framesPerStep, enum FadeState state, void *data, enum GFScreen screen, HardwareWindowSettings *hwSettings, ScreenFadeHBlanks *hblanks, enum HeapID heapID, u16 color);
void sub_0200FEB0(ScreenFadeHBlanks *hblanks);
void sub_0200FF5C(ScreenFadeHBlanks *hblanks, enum GFScreen screen);
u16 sub_02010018(ScreenFadeManager *manager, u16 color);
void sub_02010064(ScreenFade *fade);
void sub_020100C4(ScreenFadeManager *manager);

ScreenFadeManager sScreenFadeManager;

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
