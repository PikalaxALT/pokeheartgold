#include "screen_fade.h"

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

void FadeWork_UpdateFrame(BOOL *active, ScreenFade *fade);
void sub_0200FE14(enum FadeMode fadeMode, ScreenFadeParams *params);
void sub_0200FE84(ScreenFade *fade, enum FadeType type, int steps, int framesPerStep, enum FadeState state, void *data, enum GFScreen screen, HardwareWindowSettings *hwSettings, ScreenFadeHBlanks *hblanks, enum HeapID heapID, u16 color);
void sub_0200FEB0(ScreenFadeHBlanks *hblanks);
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
