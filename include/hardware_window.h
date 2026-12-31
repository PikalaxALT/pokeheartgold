#ifndef POKEHEARTGOLD_HARDWARE_WINDOW_H
#define POKEHEARTGOLD_HARDWARE_WINDOW_H

#include "bg_window.h"

enum HardwareWindow {
    HW_WINDOW_WND0 = 0,
    HW_WINDOW_WND1,
    HW_WINDOW_MAX,
};

typedef struct HardwareWindowVisibility {
    GXWndMask windowMask;
    enum GFScreen screen;
} HardwareWindowVisibility;

typedef struct HardwareWindowInsidePlane {
    int wnd;
    BOOL applyColorEffect;
    enum HardwareWindow windowID;
    enum GFScreen screen;
} HardwareWindowInsidePlane;

typedef struct HardwareWindowOutsidePlane {
    int wnd;
    BOOL applyColorEffect;
    enum GFScreen screen;
} HardwareWindowOutsidePlane;

typedef struct HardwareWindowDimensions {
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;
    enum HardwareWindow windowID;
    enum GFScreen screen;
} HardwareWindowDimensions;

typedef struct HardwareWindowSettings {
    HardwareWindowVisibility visible[SCREEN_MAX];
    HardwareWindowInsidePlane inside[SCREEN_MAX][HW_WINDOW_MAX];

    u8 padding_50[24];

    HardwareWindowOutsidePlane outside[SCREEN_MAX];
    HardwareWindowDimensions dimensions[SCREEN_MAX][HW_WINDOW_MAX];
} HardwareWindowSettings;

void SetVisibleHardwareWindows(GXWndMask windowMask, enum GFScreen screen);
void SetHardwareWindowMaskInsidePlane(int wnd, BOOL applyColorEffect, enum HardwareWindow windowID, enum GFScreen screen);
void SetHardwareWindowMaskOutsidePlane(int wnd, BOOL applyColorEffect, enum GFScreen screen);
GXWndPlane GetHardwareWindowInsidePlane(enum HardwareWindow windowID, enum GFScreen screen);
GXWndPlane GetHardwareWindowOutsidePlane(enum GFScreen screen);
void SetHardwareWindowDimensions(int left, int top, int right, int bottom, enum HardwareWindow windowID, enum GFScreen screen);
void RequestVisibleHardwareWindows(HardwareWindowSettings *settings, GXWndMask windowMask, enum GFScreen screen);
void RequestHardwareWindowMaskInsidePlane(HardwareWindowSettings *settings, int wnd, BOOL applyColorEffect, enum HardwareWindow windowID, enum GFScreen screen);
void RequestHardwareWindowMaskOutsidePlane(HardwareWindowSettings *settings, int wnd, BOOL applyColorEffect, enum GFScreen screen);
void RequestHardwareWindowDimensions(HardwareWindowSettings *settings, int left, int top, int right, int bottom, enum HardwareWindow windowID, enum GFScreen screen);

#endif // POKEHEARTGOLD_HARDWARE_WINDOW_H
