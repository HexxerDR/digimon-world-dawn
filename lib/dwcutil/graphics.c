/* ov03_0224b710: the visible planes and the windows of a screen, for the Wi-Fi setup screen (graphics.c of Nintendo's DWC utility).
 * screen: 0 = main, 1 = sub. Our own C, except 0224B710 and 0224B87C: public code (pokebw2, lib/dwcutilui), no C of ours.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

/* nitro/gx/gx.h and g2.h of the SDK, only what is used here */
static inline s32 GX_GetVisiblePlane(void)
{
    return (reg_GX_DISPCNT & 0x1f00) >> 8;
}

static inline void GX_SetVisiblePlane(s32 planes)
{
    reg_GX_DISPCNT = (u32)((reg_GX_DISPCNT & ~0x1f00) | (planes << 8));
}

static inline s32 GXS_GetVisiblePlane(void)
{
    return (reg_GXS_DB_DISPCNT & 0x1f00) >> 8;
}

static inline void GXS_SetVisiblePlane(s32 planes)
{
    reg_GXS_DB_DISPCNT = (u32)((reg_GXS_DB_DISPCNT & ~0x1f00) | (planes << 8));
}

/* the same function for each window; shift: its byte of the register */
#define WINDOW_PLANES(name, reg, shift)                                    \
    static inline void name(s32 planes, BOOL effect)                       \
    {                                                                      \
        u32 value = (reg & ~(0x3f << shift)) | ((u32)planes << shift);     \
                                                                           \
        if (effect) {                                                      \
            value |= 0x20 << shift;                                        \
        }                                                                  \
        reg = (u16)value;                                                  \
    }

#define WINDOW_POSITION(name, regH, regV)                                  \
    static inline void name(s32 x1, s32 y1, s32 x2, s32 y2)                \
    {                                                                      \
        regH = (u16)(((x1 << 8) & 0xff00) | (x2 & 0xff));                  \
        regV = (u16)(((y1 << 8) & 0xff00) | (y2 & 0xff));                  \
    }

WINDOW_PLANES(G2_SetWnd0InsidePlane, reg_G2_WININ, 0)
WINDOW_PLANES(G2_SetWnd1InsidePlane, reg_G2_WININ, 8)
WINDOW_PLANES(G2_SetWndOutsidePlane, reg_G2_WINOUT, 0)
WINDOW_PLANES(G2_SetWndOBJInsidePlane, reg_G2_WINOUT, 8)
WINDOW_PLANES(G2S_SetWnd0InsidePlane, reg_G2S_DB_WININ, 0)
WINDOW_PLANES(G2S_SetWnd1InsidePlane, reg_G2S_DB_WININ, 8)
WINDOW_PLANES(G2S_SetWndOutsidePlane, reg_G2S_DB_WINOUT, 0)
WINDOW_PLANES(G2S_SetWndOBJInsidePlane, reg_G2S_DB_WINOUT, 8)
WINDOW_POSITION(G2_SetWnd0Position, reg_G2_WIN0H, reg_G2_WIN0V)
WINDOW_POSITION(G2_SetWnd1Position, reg_G2_WIN1H, reg_G2_WIN1V)
WINDOW_POSITION(G2S_SetWnd0Position, reg_G2S_DB_WIN0H, reg_G2S_DB_WIN0V)
WINDOW_POSITION(G2S_SetWnd1Position, reg_G2S_DB_WIN1H, reg_G2S_DB_WIN1V)

/* 0x0224BA38 DWCi_GXlVisible: shows the planes too */
void func_ov03_0224BA38(s32 screen, s32 planes)
{
    if (screen == 1) {
        GXS_SetVisiblePlane(planes | GXS_GetVisiblePlane());
    } else {
        GX_SetVisiblePlane(planes | GX_GetVisiblePlane());
    }
}

/* 0x0224B9DC DWCi_GXlInvisible: hides the planes */
void func_ov03_0224B9DC(s32 screen, s32 planes)
{
    if (screen == 1) {
        GXS_SetVisiblePlane(GXS_GetVisiblePlane() & ~planes);
    } else {
        GX_SetVisiblePlane(GX_GetVisiblePlane() & ~planes);
    }
}

/* 0x0224B87C DWCi_GXlSetWndPosition (public code) */
void func_ov03_0224B87C(s32 screen, s32 window, const Ov03Rect *rect)
{
    if (screen == 1) {
        if (window == 0) {
            G2S_SetWnd0Position(rect->left, rect->top, rect->right, rect->bottom);
        } else {
            G2S_SetWnd1Position(rect->left, rect->top, rect->right, rect->bottom);
        }
    } else {
        if (window == 0) {
            G2_SetWnd0Position(rect->left, rect->top, rect->right, rect->bottom);
        } else {
            G2_SetWnd1Position(rect->left, rect->top, rect->right, rect->bottom);
        }
    }
}

/* 0x0224B710 DWCi_GXlSetWndPlane (public code): the planes in window 0, window 1, the window of the sprites, or outside of all */
void func_ov03_0224B710(s32 screen, s32 window, s32 planes, s32 effect)
{
    switch (window) {
    case 0:
        if (screen == 1) {
            G2S_SetWnd0InsidePlane(planes, effect);
        } else {
            G2_SetWnd0InsidePlane(planes, effect);
        }
        break;
    case 1:
        if (screen == 1) {
            G2S_SetWnd1InsidePlane(planes, effect);
        } else {
            G2_SetWnd1InsidePlane(planes, effect);
        }
        break;
    case 2:
        if (screen == 1) {
            G2S_SetWndOBJInsidePlane(planes, effect);
        } else {
            G2_SetWndOBJInsidePlane(planes, effect);
        }
        break;
    case 3:
        if (screen == 1) {
            G2S_SetWndOutsidePlane(planes, effect);
        } else {
            G2_SetWndOutsidePlane(planes, effect);
        }
        break;
    }
}
