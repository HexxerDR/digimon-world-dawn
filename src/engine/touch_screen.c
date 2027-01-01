/* arm9 0x02080BAC-0x02081D00, 25 functions: touch screen and debug text.
 * The text layer (DebugText_...) shows plain ASCII with the formats of printf on one background: made for testing. The
 * game's own texts have another font; only ov02 uses it and writes "Encount No: %d" with it. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/nitro_sdk.h"
#include "shared/runtime.h"

/* lengths in frames, the first three as in keys.c */
enum {
    HOLD_FRAMES = 16,               /* a touch that lasts so long begins to repeat */
    LONG_HOLD_FRAMES = 60,          /* counted from there on */
    REPEAT_FRAMES = 4,
    TAP_FRAMES = 20                 /* the longest tap, and the longest time between the two presses of a double tap */
};

enum {
    TAP_DISTANCE = 8,               /* so many pixels may the pen move in a tap or a double tap */
    FLICK_SPEED = 10                /* more pixels than this in the last frame of a touch are a flick */
};

/* TouchState.tapState and doubleTapState */
enum {
    TAP_WAIT_START = 0,
    TAP_WAIT_END = 1,
    TAP_FOUND = 2
};

/* TPData.validity, names of the SDK: which of x and y are not valid */
enum {
    TP_VALIDITY_VALID = 0,
    TP_VALIDITY_INVALID_X = 1,
    TP_VALIDITY_INVALID_Y = 2,
    TP_VALIDITY_INVALID_XY = 3
};

/* the text layer */
enum {
    TEXT_COLOR_BLINK = 0x100,       /* added to the number of the palette */
    BLINK_FRAMES = 30,
    TEXT_TASK_PRIORITY = 0xf00a
};

#define PI 3.141592653589793

/* the SDK's answer: a point, whether the screen is touched, and which of x and y are not valid */
typedef struct {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
} TPData;

double atan2(double, double); /* atan2 of the C library */
/* The float versions in the C library's math header are inline: atan2f calls atan2, sqrtf the runtime's _fsqrt. */
static inline float atan2f(float y, float x) { return atan2(y, x); }
static inline float sqrtf(float x) { return _fsqrt(x); }

/* request of 0x02049F5C: a copy to video memory (the whole struct stands in display.c) */
typedef struct {
    u16 flags;
    u8 pad2[2];
    void *src;
    void *dst;
    u8 padC[8];
    s16 size;
    u8 pad16[2];
} VramRequest;
extern s32 vsnprintf(char *, u32, const char *, char *);

/* what the text layer is drawn with */
typedef struct {
    u16 color;       /* palette number, + TEXT_COLOR_BLINK */
    s16 fixedColor;  /* DebugText_SetColor always takes this one; -1 = it takes its argument */
    s32 layer;       /* LAYER_... */
} DebugTextSettings;

#include "../src/engine/touch_screen_data.inc" /* gDebugTextColors and gDebugTextFont */
/* 0x02126F94 */
DebugTextSettings gDebugTextSettings = { 7, -1, LAYER_SUB_BG3 };

/* The compiler gives uninitialised variables their places from the last one up: the first one here has the highest address */
/* 0x021EDB70 tile map of the text layer: tile = character, upper 4 bits = palette */
u16 gDebugTextScreen[SCREEN_TILES_Y][SCREEN_TILES_X];
/* 0x021EDB1C */
TouchVars gTouch;

s32 Touch_IsDoubleTap(TouchState *state);
s32 Touch_IsTap(TouchState *state);
void Touch_Update(TouchState *state, u16 held);
void DebugText_ClearVideo(void);
void DebugText_Clear(void);
void DebugText_Task(void);
u16 DebugText_GetColor(void);
void DebugText_Draw(s32 x, s32 y, u8 *string);

/* 0x02080BAC Starts the SDK's touch screen with the calibration of the console's user settings */
void Touch_Init(void)
{
    u32 calibration[2];

    TP_Init();
    if (TP_GetUserInfo(calibration) == 0) {
        OS_Terminate();
    }
    TP_SetCalibrateParam(calibration);
    Touch_Reset();
}

/* 0x02080BE0 The task that reads the touch screen once per frame (DWDS tickTouch) */
void Touch_Task(void)
{
    TPData raw;
    TPData point;

    do {
        TP_RequestSamplingAsync();
    } while (TP_WaitRawResult(&raw) != 0);
    TP_GetCalibratedPoint(&point, &raw);
    if (point.touch != 0) {
        switch (point.validity) {
        case TP_VALIDITY_VALID:
            gTouch.touch.prevX = gTouch.touch.x;
            gTouch.touch.prevY = gTouch.touch.y;
            gTouch.touch.x = point.x;
            gTouch.touch.y = point.y;
            gTouch.touch.offsetX = point.x + gTouch.touch.xOffset;
            gTouch.touch.offsetY = point.y + gTouch.touch.yOffset;
            break;
        case TP_VALIDITY_INVALID_X:
            gTouch.touch.prevY = gTouch.touch.y;
            gTouch.touch.y = point.y;
            gTouch.touch.offsetY = point.y + gTouch.touch.yOffset;
            break;
        case TP_VALIDITY_INVALID_Y:
            gTouch.touch.prevX = gTouch.touch.x;
            gTouch.touch.x = point.x;
            gTouch.touch.offsetX = point.x + gTouch.touch.xOffset;
            break;
        case TP_VALIDITY_INVALID_XY:
            break;
        }
    }

    if (gTouch.disabled == 0) {
        Touch_Update(&gTouch.touch, point.touch);
    }
}

/* 0x02080CE8 Is this the second press of a double tap: at most 8 pixels away from the first one? */
s32 Touch_IsDoubleTap(TouchState *state)
{
    s32 dx;
    s32 dy;
    s32 isNear;

    if (state->pressed != 0) {
        dx = (s16)(state->x - state->doubleTapX);
        dy = (s16)(state->y - state->doubleTapY);
        isNear = 0;
        if (dx < 0) {
            dx = -dx;
        }
        if (dx <= TAP_DISTANCE) {
            if (dy < 0) {
                dy = -dy;
            }
            if (dy <= TAP_DISTANCE) {
                isNear = 1;
            }
        }
        return isNear;
    }
    return 0;
}

/* 0x02080D48 Is this the end of a tap: the stylus was let go at most 8 pixels away from where it came down? */
s32 Touch_IsTap(TouchState *state)
{
    s32 dx;
    s32 dy;
    s32 isNear;

    if (state->released != 0) {
        dx = (s16)(state->x - state->tapX);
        dy = (s16)(state->y - state->tapY);
        isNear = 0;
        if (dx < 0) {
            dx = -dx;
        }
        if (dx <= TAP_DISTANCE) {
            if (dy < 0) {
                dy = -dy;
            }
            if (dy <= TAP_DISTANCE) {
                isNear = 1;
            }
        }
        return isNear;
    }
    return 0;
}

/* 0x02080DA8 Works out all fields from whether the screen is touched now: the first part as Keys_Update, then double tap (second
 * press within 20 frames), tap (let go within 20 frames) and flick (fast movement at the end of a touch) */
void Touch_Update(TouchState *state, u16 held)
{
    float radians;
    u16 angle;

    state->prevHeld = state->held;
    state->held = held;
    state->pressed = ~state->prevHeld & state->held;
    state->released = ~state->held & state->prevHeld;

    if (state->held != state->prevHeld) {
        state->holdFrames = 0;
    } else if (state->holdFrames < HOLD_FRAMES) {
        state->holdFrames++;
    }
    state->fastRepeat = (state->holdFrames >= HOLD_FRAMES) ? state->held : state->pressed;

    if (state->held != state->prevHeld) {
        state->longHoldFrames = 0;
    } else if (state->holdFrames >= HOLD_FRAMES) {
        if (state->longHoldFrames < LONG_HOLD_FRAMES) {
            state->longHoldFrames++;
        }
    }
    state->longHeld = (state->longHoldFrames >= LONG_HOLD_FRAMES) ? state->held : 0;

    if (state->held != state->prevHeld) {
        state->repeatFrames = 0;
    } else if (state->holdFrames >= HOLD_FRAMES) {
        state->repeatFrames++;
    }
    state->repeat = (state->repeatFrames >= REPEAT_FRAMES) ? state->held : state->pressed;
    if (state->repeatFrames >= REPEAT_FRAMES) {
        state->repeatFrames = 0;
    }

    switch (state->doubleTapState) {
    case TAP_WAIT_START:
        if (state->pressed != 0) {
            state->doubleTapX = state->x;
            state->doubleTapY = state->y;
            state->doubleTapFrames = 0;
            state->doubleTapState = TAP_WAIT_END;
        }
        break;
    case TAP_WAIT_END:
        state->doubleTapFrames++;
        if (state->doubleTapFrames > TAP_FRAMES) {
            state->doubleTapFrames = 0;
            state->doubleTapState = TAP_WAIT_START;
        } else if (Touch_IsDoubleTap(state) != 0) {
            state->doubleTap = state->pressed;
            state->doubleTapFrames = 0;
            state->doubleTapState = TAP_FOUND;
        }
        break;
    case TAP_FOUND:
        state->doubleTap = 0;
        state->doubleTapFrames = 0;
        state->doubleTapState = TAP_WAIT_START;
        break;
    }

    switch (state->tapState) {
    case TAP_WAIT_START:
        if (state->pressed != 0) {
            state->tapX = state->x;
            state->tapY = state->y;
            state->tapOffsetX = state->offsetX;
            state->tapOffsetY = state->offsetY;
            state->tapFrames = 0;
            state->tapState = TAP_WAIT_END;
        }
        break;
    case TAP_WAIT_END:
        state->tapFrames++;
        if (state->tapFrames > TAP_FRAMES) {
            state->tapFrames = 0;
            state->tapState = TAP_WAIT_START;
        } else if (Touch_IsTap(state) != 0) {
            state->tap = state->released;
            state->tapFrames = 0;
            state->tapState = TAP_FOUND;
        }
        break;
    case TAP_FOUND:
        state->tap = 0;
        state->tapFrames = 0;
        state->tapState = TAP_WAIT_START;
        break;
    }

    if (state->released != 0) {
        radians = atan2f(state->y - state->prevY, state->x - state->prevX);
        angle = Angle_Add(radians * (180.0 / PI), 0);
        state->flickSpeed = sqrtf((state->prevX - state->x) * (state->prevX - state->x)
                                  + (state->prevY - state->y) * (state->prevY - state->y));
        state->flickAngle = angle;
        state->flick = state->flickSpeed > FLICK_SPEED;
    } else {
        state->flick = 0;
    }
}

/* 0x02081110 Forgets the current touch and tap; menus call it so that one tap does not count twice */
void Touch_Reset(void)
{
    MI_CpuFill8(&gTouch.touch, 0, sizeof(gTouch.touch));
}

/* 0x0208112C 1 = held, pressed, tap and the like stand still (the point does not), 0 = they work again */
void Touch_SetDisabled(s32 disabled)
{
    gTouch.disabled = disabled;
}

/* 0x0208113C Is the screen touched? */
u16 Touch_IsHeld(void)
{
    return gTouch.touch.held;
}

/* 0x0208114C Did the touch begin in this frame? */
u16 Touch_IsPressed(void)
{
    return gTouch.touch.pressed;
}

/* 0x0208115C Did the touch end in this frame? */
u16 Touch_IsReleased(void)
{
    return gTouch.touch.released;
}

/* 0x0208116C As Touch_IsPressed, and again in every fourth frame after 16 frames of touching: for arrow buttons */
u16 Touch_IsRepeated(void)
{
    return gTouch.touch.repeat;
}

/* 0x0208117C Did a tap end: touched and let go within 20 frames and 8 pixels? */
u16 Touch_IsTapped(void)
{
    return gTouch.touch.tap;
}

/* 0x0208118C Pixel where the screen is touched, or was touched last */
u16 Touch_GetX(void)
{
    return gTouch.touch.x;
}

/* 0x0208119C The same for the row */
u16 Touch_GetY(void)
{
    return gTouch.touch.y;
}

/* 0x020811AC Sets up the background that the text layer uses and copies its empty tile map, its font and its colours there. While the
 * queue of copies (gVramCopiesEnd) exists the copies go through it, else straight to video memory. The same block stands here once
 * for each of the eight backgrounds */
void DebugText_InitLayer(void)
{
    VramRequest copy = {0};
    u32 control;

    DebugText_Clear();
    if (gVramCopiesEnd != 0) {
        DC_FlushRange(gDebugTextScreen, sizeof(gDebugTextScreen));
    }

    if (gDebugTextSettings.layer == LAYER_MAIN_BG0) {
        GX_SetGraphicsMode(1, 0, 0);
        GX_SetBankForBG(GX_VRAM_G);
        control = reg_G2_BG0CNT;
        control = (control & BG_CONTROL_KEEP) | (4 << BG_CONTROL_MAP);
        reg_G2_BG0CNT = control;
        control = reg_G2_BG0CNT;
        control &= ~BG_CONTROL_PRIORITY;
        reg_G2_BG0CNT = control;
        reg_G2_BG0OFS = 0;
        if (gVramCopiesEnd != 0) {
            copy.src = gDebugTextFont;
            copy.dst = G2_GetBG0CharPtr();
            copy.size = sizeof(gDebugTextFont);
            Video_QueueCopy(&copy);
            copy.src = gDebugTextScreen;
            copy.dst = G2_GetBG0ScrPtr();
            copy.size = sizeof(gDebugTextScreen);
            Video_QueueCopy(&copy);
            Palette_LoadMain(COLORS_BG, sizeof(gDebugTextColors), gDebugTextColors);
        } else {
            GX_LoadBG0Scr(gDebugTextScreen, 0, sizeof(gDebugTextScreen));
            GX_LoadBG0Char(gDebugTextFont, 0, sizeof(gDebugTextFont));
            GX_LoadBGPltt(gDebugTextColors, 0, sizeof(gDebugTextColors));
        }
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_ALL) | DISPLAY_BG0;
    }

    if (gDebugTextSettings.layer == LAYER_MAIN_BG1) {
        GX_SetGraphicsMode(1, 0, 0);
        GX_SetBankForBG(GX_VRAM_G);
        control = reg_G2_BG1CNT;
        control = (control & BG_CONTROL_KEEP) | (4 << BG_CONTROL_MAP);
        reg_G2_BG1CNT = control;
        control = reg_G2_BG1CNT;
        control &= ~BG_CONTROL_PRIORITY;
        reg_G2_BG1CNT = control;
        reg_G2_BG1OFS = 0;
        if (gVramCopiesEnd != 0) {
            copy.src = gDebugTextFont;
            copy.dst = G2_GetBG1CharPtr();
            copy.size = sizeof(gDebugTextFont);
            Video_QueueCopy(&copy);
            copy.src = gDebugTextScreen;
            copy.dst = G2_GetBG1ScrPtr();
            copy.size = sizeof(gDebugTextScreen);
            Video_QueueCopy(&copy);
            Palette_LoadMain(COLORS_BG, sizeof(gDebugTextColors), gDebugTextColors);
        } else {
            GX_LoadBG1Scr(gDebugTextScreen, 0, sizeof(gDebugTextScreen));
            GX_LoadBG1Char(gDebugTextFont, 0, sizeof(gDebugTextFont));
            GX_LoadBGPltt(gDebugTextColors, 0, sizeof(gDebugTextColors));
        }
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_ALL) | DISPLAY_BG1;
    }

    if (gDebugTextSettings.layer == LAYER_MAIN_BG2) {
        GX_SetGraphicsMode(1, 0, 0);
        GX_SetBankForBG(GX_VRAM_G);
        control = reg_G2_BG2CNT;
        control = (control & BG_CONTROL_KEEP) | (4 << BG_CONTROL_MAP);
        reg_G2_BG2CNT = control;
        control = reg_G2_BG2CNT;
        control &= ~BG_CONTROL_PRIORITY;
        reg_G2_BG2CNT = control;
        reg_G2_BG2OFS = 0;
        if (gVramCopiesEnd != 0) {
            copy.src = gDebugTextFont;
            copy.dst = G2_GetBG2CharPtr();
            copy.size = sizeof(gDebugTextFont);
            Video_QueueCopy(&copy);
            copy.src = gDebugTextScreen;
            copy.dst = G2_GetBG2ScrPtr();
            copy.size = sizeof(gDebugTextScreen);
            Video_QueueCopy(&copy);
            Palette_LoadMain(COLORS_BG, sizeof(gDebugTextColors), gDebugTextColors);
        } else {
            GX_LoadBG2Scr(gDebugTextScreen, 0, sizeof(gDebugTextScreen));
            GX_LoadBG2Char(gDebugTextFont, 0, sizeof(gDebugTextFont));
            GX_LoadBGPltt(gDebugTextColors, 0, sizeof(gDebugTextColors));
        }
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_ALL) | DISPLAY_BG2;
    }

    if (gDebugTextSettings.layer == LAYER_MAIN_BG3) {
        GX_SetGraphicsMode(1, 0, 0);
        GX_SetBankForBG(GX_VRAM_G);
        control = reg_G2_BG3CNT;
        control = (control & BG_CONTROL_KEEP) | (4 << BG_CONTROL_MAP);
        reg_G2_BG3CNT = control;
        control = reg_G2_BG3CNT;
        control &= ~BG_CONTROL_PRIORITY;
        reg_G2_BG3CNT = control;
        reg_G2_BG3OFS = 0;
        if (gVramCopiesEnd != 0) {
            copy.src = gDebugTextFont;
            copy.dst = G2_GetBG3CharPtr();
            copy.size = sizeof(gDebugTextFont);
            Video_QueueCopy(&copy);
            copy.src = gDebugTextScreen;
            copy.dst = G2_GetBG3ScrPtr();
            copy.size = sizeof(gDebugTextScreen);
            Video_QueueCopy(&copy);
            Palette_LoadMain(COLORS_BG, sizeof(gDebugTextColors), gDebugTextColors);
        } else {
            GX_LoadBG3Scr(gDebugTextScreen, 0, sizeof(gDebugTextScreen));
            GX_LoadBG3Char(gDebugTextFont, 0, sizeof(gDebugTextFont));
            GX_LoadBGPltt(gDebugTextColors, 0, sizeof(gDebugTextColors));
        }
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~DISPLAY_ALL) | DISPLAY_BG3;
    }

    if (gDebugTextSettings.layer == LAYER_SUB_BG0) {
        GXS_SetGraphicsMode(0);
        GX_SetBankForSubBG(GX_VRAM_H);
        control = reg_G2S_DB_BG0CNT;
        control = (control & BG_CONTROL_KEEP) | (4 << BG_CONTROL_MAP);
        reg_G2S_DB_BG0CNT = control;
        control = reg_G2S_DB_BG0CNT;
        control &= ~BG_CONTROL_PRIORITY;
        reg_G2S_DB_BG0CNT = control;
        reg_G2S_DB_BG0OFS = 0;
        if (gVramCopiesEnd != 0) {
            copy.src = gDebugTextFont;
            copy.dst = G2S_GetBG0CharPtr();
            copy.size = sizeof(gDebugTextFont);
            Video_QueueCopy(&copy);
            copy.src = gDebugTextScreen;
            copy.dst = G2S_GetBG0ScrPtr();
            copy.size = sizeof(gDebugTextScreen);
            Video_QueueCopy(&copy);
            Palette_LoadSub(COLORS_BG, sizeof(gDebugTextColors), gDebugTextColors);
        } else {
            GXS_LoadBG0Scr(gDebugTextScreen, 0, sizeof(gDebugTextScreen));
            GXS_LoadBG0Char(gDebugTextFont, 0, sizeof(gDebugTextFont));
            GXS_LoadBGPltt(gDebugTextColors, 0, sizeof(gDebugTextColors));
        }
        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~DISPLAY_ALL) | DISPLAY_BG0;
    }

    if (gDebugTextSettings.layer == LAYER_SUB_BG1) {
        GXS_SetGraphicsMode(0);
        GX_SetBankForSubBG(GX_VRAM_H);
        control = reg_G2S_DB_BG1CNT;
        control = (control & BG_CONTROL_KEEP) | (4 << BG_CONTROL_MAP);
        reg_G2S_DB_BG1CNT = control;
        control = reg_G2S_DB_BG1CNT;
        control &= ~BG_CONTROL_PRIORITY;
        reg_G2S_DB_BG1CNT = control;
        reg_G2S_DB_BG1OFS = 0;
        if (gVramCopiesEnd != 0) {
            copy.src = gDebugTextFont;
            copy.dst = G2S_GetBG1CharPtr();
            copy.size = sizeof(gDebugTextFont);
            Video_QueueCopy(&copy);
            copy.src = gDebugTextScreen;
            copy.dst = G2S_GetBG1ScrPtr();
            copy.size = sizeof(gDebugTextScreen);
            Video_QueueCopy(&copy);
            Palette_LoadSub(COLORS_BG, sizeof(gDebugTextColors), gDebugTextColors);
        } else {
            GXS_LoadBG1Scr(gDebugTextScreen, 0, sizeof(gDebugTextScreen));
            GXS_LoadBG1Char(gDebugTextFont, 0, sizeof(gDebugTextFont));
            GXS_LoadBGPltt(gDebugTextColors, 0, sizeof(gDebugTextColors));
        }
        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~DISPLAY_ALL) | DISPLAY_BG1;
    }

    if (gDebugTextSettings.layer == LAYER_SUB_BG2) {
        GXS_SetGraphicsMode(0);
        GX_SetBankForSubBG(GX_VRAM_H);
        control = reg_G2S_DB_BG2CNT;
        control = (control & BG_CONTROL_KEEP) | (4 << BG_CONTROL_MAP);
        reg_G2S_DB_BG2CNT = control;
        control = reg_G2S_DB_BG2CNT;
        control &= ~BG_CONTROL_PRIORITY;
        reg_G2S_DB_BG2CNT = control;
        reg_G2S_DB_BG2OFS = 0;
        if (gVramCopiesEnd != 0) {
            copy.src = gDebugTextFont;
            copy.dst = G2S_GetBG2CharPtr();
            copy.size = sizeof(gDebugTextFont);
            Video_QueueCopy(&copy);
            copy.src = gDebugTextScreen;
            copy.dst = G2S_GetBG2ScrPtr();
            copy.size = sizeof(gDebugTextScreen);
            Video_QueueCopy(&copy);
            Palette_LoadSub(COLORS_BG, sizeof(gDebugTextColors), gDebugTextColors);
        } else {
            GXS_LoadBG2Scr(gDebugTextScreen, 0, sizeof(gDebugTextScreen));
            GXS_LoadBG2Char(gDebugTextFont, 0, sizeof(gDebugTextFont));
            GXS_LoadBGPltt(gDebugTextColors, 0, sizeof(gDebugTextColors));
        }
        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~DISPLAY_ALL) | DISPLAY_BG2;
    }

    if (gDebugTextSettings.layer != LAYER_SUB_BG3) {
        return;
    }
    GXS_SetGraphicsMode(0);
    GX_SetBankForSubBG(GX_VRAM_H);
    control = reg_G2S_DB_BG3CNT;
    control = (control & BG_CONTROL_KEEP) | (4 << BG_CONTROL_MAP);
    reg_G2S_DB_BG3CNT = control;
    control = reg_G2S_DB_BG3CNT;
    control &= ~BG_CONTROL_PRIORITY;
    reg_G2S_DB_BG3CNT = control;
    reg_G2S_DB_BG3OFS = 0;
    if (gVramCopiesEnd != 0) {
        copy.src = gDebugTextFont;
        copy.dst = G2S_GetBG3CharPtr();
        copy.size = sizeof(gDebugTextFont);
        Video_QueueCopy(&copy);
        copy.src = gDebugTextScreen;
        copy.dst = G2S_GetBG3ScrPtr();
        copy.size = sizeof(gDebugTextScreen);
        Video_QueueCopy(&copy);
        Palette_LoadSub(COLORS_BG, sizeof(gDebugTextColors), gDebugTextColors);
    } else {
        GXS_LoadBG3Scr(gDebugTextScreen, 0, sizeof(gDebugTextScreen));
        GXS_LoadBG3Char(gDebugTextFont, 0, sizeof(gDebugTextFont));
        GXS_LoadBGPltt(gDebugTextColors, 0, sizeof(gDebugTextColors));
    }
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~DISPLAY_ALL) | DISPLAY_BG3;
}

/* 0x020819B8 Clears the whole background memory of the screen that the text layer is on */
void DebugText_ClearVideo(void)
{
    s32 layer;

    layer = gDebugTextSettings.layer;
    if (layer >= LAYER_MAIN_BG0 && layer <= LAYER_MAIN_BG3) {
        MIi_CpuClearFast(0, (void *)HW_BG_VRAM, HW_BG_VRAM_SIZE);
    }
    layer = gDebugTextSettings.layer;
    if (layer >= LAYER_SUB_BG0 && layer <= LAYER_SUB_BG3) {
        MIi_CpuClearFast(0, (void *)HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    }
    GX_ResetBankForBG();
}

/* 0x02081A18 Clears the text layer in main memory */
void DebugText_Clear(void)
{
    MIi_CpuClearFast(0, gDebugTextScreen, sizeof(gDebugTextScreen));
}

/* 0x02081A34 The task that shows the text layer and clears it for the next frame: a text stays only as long as it is written
 * again in every frame */
void DebugText_Task(void)
{
    u32 layer;

    DC_FlushRange(gDebugTextScreen, sizeof(gDebugTextScreen));
    layer = gDebugTextSettings.layer;
    switch (layer) {
    case LAYER_MAIN_BG0:
        GX_LoadBG0Scr(gDebugTextScreen, 0, sizeof(gDebugTextScreen));
        break;
    case LAYER_MAIN_BG1:
        GX_LoadBG1Scr(gDebugTextScreen, 0, sizeof(gDebugTextScreen));
        break;
    case LAYER_MAIN_BG2:
        GX_LoadBG2Scr(gDebugTextScreen, 0, sizeof(gDebugTextScreen));
        break;
    case LAYER_MAIN_BG3:
        GX_LoadBG3Scr(gDebugTextScreen, 0, sizeof(gDebugTextScreen));
        break;
    case LAYER_SUB_BG0:
        GXS_LoadBG0Scr(gDebugTextScreen, 0, sizeof(gDebugTextScreen));
        break;
    case LAYER_SUB_BG1:
        GXS_LoadBG1Scr(gDebugTextScreen, 0, sizeof(gDebugTextScreen));
        break;
    case LAYER_SUB_BG2:
        GXS_LoadBG2Scr(gDebugTextScreen, 0, sizeof(gDebugTextScreen));
        break;
    case LAYER_SUB_BG3:
        GXS_LoadBG3Scr(gDebugTextScreen, 0, sizeof(gDebugTextScreen));
        break;
    }
    DebugText_Clear();
}

/* 0x02081B24 Colour of the next texts, + TEXT_COLOR_BLINK for blinking; while a fixed colour is set that one is taken */
void DebugText_SetColor(s16 color)
{
    s16 fixedColor = gDebugTextSettings.fixedColor;

    if (fixedColor >= 0) {
        gDebugTextSettings.color = fixedColor;
    } else {
        gDebugTextSettings.color = color;
    }
}

/* 0x02081B40 Colour of the next texts */
u16 DebugText_GetColor(void)
{
    return gDebugTextSettings.color;
}

/* 0x02081B50 Writes at a place in tiles as printf does, up to 32 characters. The entry is the push of r0-r3 in front of
 * 02081B54 */
void DebugText_Printf(s32 x, s32 y, const void *fmt, ...)
{
    char string[0x24];
    char *args;

    if (DebugText_GetColor() & TEXT_COLOR_BLINK) {
        if ((FrameCounter_Get() / BLINK_FRAMES) & 1) {
            return;
        }
    }
    args = (char *)(((u32)&fmt) & ~3) + 4;      /* va_start: the arguments stand behind fmt */
    vsnprintf(string, SCREEN_TILES_X + 1, fmt, args);
    DebugText_Draw(x, y, (u8 *)string);
}

/* 0x02081BDC Writes a string into the text layer, up to the right edge; a blinking one is left out every other half second */
void DebugText_Draw(s32 x, s32 y, u8 *string)
{
    u16 paletteBits;
    u8 character;

    if (x < 0 || x >= SCREEN_TILES_X || y < 0 || y >= SCREEN_TILES_Y) {
        return;
    }
    if (DebugText_GetColor() & TEXT_COLOR_BLINK) {
        if ((FrameCounter_Get() / BLINK_FRAMES) & 1) {
            return;
        }
    }

    character = *string;
    if (character == 0) {
        return;
    }
    paletteBits = ((u32)gDebugTextSettings.color << 24) >> 12;      /* without TEXT_COLOR_BLINK, in the upper 4 bits of the tile */
    do {
        gDebugTextScreen[y][x] = (u16)(character | paletteBits);
        x = (s16)(x + 1);
        if (x >= SCREEN_TILES_X) {
            return;
        }
        string++;
        character = *string;
    } while (character != 0);
}

/* 0x02081C98 Shows the text layer on one background */
void DebugText_Start(s32 layer)
{
    gDebugTextSettings.layer = layer;
    DebugText_InitLayer();
    Task_Create(DebugText_Task, TEXT_TASK_PRIORITY);
}

/* 0x02081CC4 Ends the text layer's task and clears the background memory of its screen */
void DebugText_StopAndClear(void)
{
    Task_EndByPriority(TEXT_TASK_PRIORITY);
    DebugText_ClearVideo();
}

/* 0x02081CDC Ends the text layer's task and takes back the fixed colour; what is on the screen stays */
void DebugText_Stop(void)
{
    Task_EndByPriority(TEXT_TASK_PRIORITY);
    gDebugTextSettings.fixedColor = -1;
}
