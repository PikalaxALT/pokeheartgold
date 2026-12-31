#include "hardware_window.h"

void SetVisibleHardwareWindows(GXWndMask windowMask, enum GFScreen screen) {
    if (screen == SCREEN_MAIN) {
        GX_SetVisibleWnd(windowMask);
    } else {
        GXS_SetVisibleWnd(windowMask);
    }
}

void SetHardwareWindowMaskInsidePlane(int wnd, BOOL applyColorEffect, enum HardwareWindow windowID, enum GFScreen screen) {
    if (windowID == HW_WINDOW_WND0) {
        if (screen == SCREEN_MAIN) {
            G2_SetWnd0InsidePlane(wnd, applyColorEffect);
        } else {
            G2S_SetWnd0InsidePlane(wnd, applyColorEffect);
        }
    } else {
        if (screen == SCREEN_MAIN) {
            G2_SetWnd1InsidePlane(wnd, applyColorEffect);
        } else {
            G2S_SetWnd1InsidePlane(wnd, applyColorEffect);
        }
    }
}

void SetHardwareWindowMaskOutsidePlane(int wnd, BOOL applyColorEffect, enum GFScreen screen) {
    if (screen == SCREEN_MAIN) {
        G2_SetWndOutsidePlane(wnd, applyColorEffect);
    } else {
        G2S_SetWndOutsidePlane(wnd, applyColorEffect);
    }
}

GXWndPlane GetHardwareWindowInsidePlane(enum HardwareWindow windowID, enum GFScreen screen) {
    volatile GXWndPlane sp0;

    if (windowID == HW_WINDOW_WND0) {
        if (screen == SCREEN_MAIN) {
            sp0 = G2_GetWnd0InsidePlane();
        } else {
            sp0 = G2S_GetWnd0InsidePlane();
        }
    } else {
        if (screen == SCREEN_MAIN) {
            sp0 = G2_GetWnd1InsidePlane();
        } else {
            sp0 = G2S_GetWnd1InsidePlane();
        }
    }

    return sp0;
}
