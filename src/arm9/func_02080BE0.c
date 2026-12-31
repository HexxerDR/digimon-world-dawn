#include "types.h"

/* DWDS struct Touch (engine/input/touch.c) */
typedef struct {
    u16 held;
    u16 pressed;
    u16 released;
    u16 fastRepeat;
    u16 longHeld;
    u16 repeat;
    u16 doubleTap;
    u16 tap;
    u16 flick;
    u16 prevHeld;
    u16 x;          /* 0x14 */
    u16 y;          /* 0x16 */
    s16 offsetX;    /* 0x18 */
    s16 offsetY;    /* 0x1a */
    u16 flickSpeed;
    u16 flickAngle;
    u16 prevX;      /* 0x20 */
    u16 prevY;      /* 0x22 */
    s16 xOffset;    /* 0x24 */
    s16 yOffset;    /* 0x26 */
    s32 holdFrames;
    s32 longHoldFrames;
    s32 repeatFrames;
    s32 doubleTapFrames;
    s32 doubleTapState;
    u16 doubleTapX;
    u16 doubleTapY;
    s32 tapFrames;
    s32 tapState;
    u16 tapX;
    u16 tapY;
    s16 tapOffsetX;
    s16 tapOffsetY;
} Touch;

/* The ROM reaches both from the one literal 0x021EDB1C. */
typedef struct {
    s32 disabled;
    Touch touch;
} TouchVars;

typedef struct {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
} TPData;

extern TouchVars data_021EDB1C;

void sub_0200cd50(void);
s32 sub_0200ccf8(TPData *);
void sub_0200c790(TPData *, TPData *);
void sub_02080da8(Touch *, u16);

/* The touch screen's task (DWDS tickTouch). */
void func_arm9_02080BE0(void)
{
    TPData raw;
    TPData point;

    do {
        sub_0200cd50();
    } while (sub_0200ccf8(&raw) != 0);
    sub_0200c790(&point, &raw);
    if (point.touch != 0) {
        switch (point.validity) {
        case 0:
            data_021EDB1C.touch.prevX = data_021EDB1C.touch.x;
            data_021EDB1C.touch.prevY = data_021EDB1C.touch.y;
            data_021EDB1C.touch.x = point.x;
            data_021EDB1C.touch.y = point.y;
            data_021EDB1C.touch.offsetX = point.x + data_021EDB1C.touch.xOffset;
            data_021EDB1C.touch.offsetY = point.y + data_021EDB1C.touch.yOffset;
            break;
        case 1:
            data_021EDB1C.touch.prevY = data_021EDB1C.touch.y;
            data_021EDB1C.touch.y = point.y;
            data_021EDB1C.touch.offsetY = point.y + data_021EDB1C.touch.yOffset;
            break;
        case 2:
            data_021EDB1C.touch.prevX = data_021EDB1C.touch.x;
            data_021EDB1C.touch.x = point.x;
            data_021EDB1C.touch.offsetX = point.x + data_021EDB1C.touch.xOffset;
            break;
        case 3:
            break;
        }
    }
    if (data_021EDB1C.disabled == 0) {
        sub_02080da8(&data_021EDB1C.touch, point.touch);
    }
}
