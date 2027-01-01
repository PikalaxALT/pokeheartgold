#ifndef POKEHEARTGOLD_SCREEN_FADE_H
#define POKEHEARTGOLD_SCREEN_FADE_H

#include "hardware_window.h"
#include "heap.h"

enum FadeMode {
    FADE_BOTH_SCREENS = 0,
    FADE_MAIN_THEN_SUB,
    FADE_SUB_THEN_MAIN,
    FADE_MAIN_ONLY,
    FADE_SUB_ONLY,
};

enum FadeDirection {
    FADE_IN = 0,
    FADE_OUT,
};

enum FadeMethod {
    FADE_BY_WINDOW = 0,
    FADE_BY_BRIGHTNESS,
};

enum FadeState {
    FADE_IDLE,
    FADE_ACTIVE,
    FADE_CLEANUP,
    FADE_DONE,
};

enum FadeType {
    FADE_TYPE_BRIGHTNESS_OUT = 0,
    FADE_TYPE_BRIGHTNESS_IN,
    FADE_TYPE_DOWNWARD_OUT,
    FADE_TYPE_DOWNWARD_IN,
    FADE_TYPE_UPWARD_OUT,
    FADE_TYPE_UPWARD_IN,
    FADE_TYPE_RIGHT_TO_LEFT_OUT,
    FADE_TYPE_LEFT_TO_RIGHT_IN,
    FADE_TYPE_CAMERA_SHUTTER_CLOSE, // Used for camera shutter out.
    FADE_TYPE_CAMERA_SHUTTER_OPEN,  // Used for camera shutter in.
    FADE_TYPE_SEPARATE_FROM_MIDDLE_V,
    FADE_TYPE_JOIN_IN_MIDDLE_V,
    FADE_TYPE_SHUTTER_DOORS_CLOSE,
    FADE_TYPE_SHUTTER_DOORS_OPEN,
    FADE_TYPE_SEPARATE_FROM_MIDDLE_H,
    FADE_TYPE_JOIN_IN_MIDDLE_H,
    FADE_TYPE_UNK_16,
    FADE_TYPE_UNK_17,
    FADE_TYPE_UNK_18,
    FADE_TYPE_UNK_19,
    FADE_TYPE_UNK_20, // Used in Voltorb Flip.
    FADE_TYPE_UNK_21,
    FADE_TYPE_LINEAR_OUT_TO_CENTER,
    FADE_TYPE_LINEAR_IN_FROM_CENTER,
    FADE_TYPE_LINEAR_OUT_FROM_CENTER,
    FADE_TYPE_LINEAR_IN_TO_CENTER,
    FADE_TYPE_UNK_26,
    FADE_TYPE_UNK_27,
    FADE_TYPE_UNK_28,
    FADE_TYPE_UNK_29,
    FADE_TYPE_UNK_30,
    FADE_TYPE_UNK_31,
    FADE_TYPE_UNK_32,
    FADE_TYPE_UNK_33,
    FADE_TYPE_UNK_34,
    FADE_TYPE_UNK_35,
    FADE_TYPE_UNK_36,
    FADE_TYPE_UNK_37,
    FADE_TYPE_UNK_38,
    FADE_TYPE_UNK_39,
    FADE_TYPE_UNK_40,
    FADE_TYPE_UNK_41,
    FADE_TYPE_UNK_42,

    FADE_TYPE_MAX,
};

typedef struct ScreenFadeHBlanks {
    void *data[SCREEN_MAX];
    GFIntrCB callback[SCREEN_MAX];
    BOOL running[SCREEN_MAX];
} ScreenFadeHBlanks;

typedef struct ScreenFade {
    enum FadeType type;
    int steps;
    int framesPerStep;
    enum FadeState state;
    enum GFScreen screen;
    void *data;
    HardwareWindowSettings *hwSettings;
    ScreenFadeHBlanks *hblanks;
    enum HeapID heapID;
    u16 color;
    // u8 padding_26[2];

    enum FadeDirection direction;
    enum FadeMethod method;
} ScreenFade;

void BeginNormalPaletteFade(enum FadeMode fadeMode, enum FadeType typeMain, enum FadeType typeSub, u16 color, int steps, int framesPerStep, enum HeapID heapID);
void HandleFadeUpdateFrame(void);
BOOL IsPaletteFadeFinished(void);
void FinishScreenFade(void);
void ResetVisibleHardwareWindows(enum GFScreen screen);
void SetMasterBrightnessNeutral(enum GFScreen screen);
void SetScreenColorBrightness(enum GFScreen screen, u16 color);
void SetColorBrightness(u16 color);
void SetupScreenFadeRegisters(enum GFScreen screen, u16 color);
void SetScreenBackgroundColor(u16 color);
void SetMasterBrightness(enum GFScreen screen, int brightness);
void RequestEnableScreenHBlank(ScreenFadeHBlanks *hblanks, void *data, GFIntrCB callback, enum GFScreen screen, enum HeapID heapID);
void RequestDisableScreenHBlank(ScreenFadeHBlanks *hblanks, enum GFScreen screen, enum HeapID heapID);

#endif // POKEHEARTGOLD_SCREEN_FADE_H
