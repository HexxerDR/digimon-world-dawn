#include "types.h"
#include "ov06_s.h"

typedef struct {
    u8 pad0[0x2e];
    u16 text;
    u8 window;
    u8 pad31;
    u16 cursor;
} Obj02284E60;

typedef struct {
    u8 pad0[0xe];
    s16 x;
    s16 y;
} Window02284E60;

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect02284E60;

extern Window02284E60 *sub_0204fbdc(u8);
extern void sub_02050a04(Rect02284E60 *, u16, u16);
extern u16 sub_0207aaa8(u16, s16, s16, u16, u16);
extern void sub_0207c078(u16, s32, s32);
extern void sub_0207d298(s32, u16);
extern void sub_0207d358(s32, u16);

void func_ov06_02284E60(Obj02284E60 *o)
{
    Window02284E60 *win;
    Rect02284E60 r;
    s16 top;
    s16 left;
    s32 row;
    s16 py;
    s16 px;
    s32 flag;

    win = sub_0204fbdc(o->window);
    sub_02050a04(&r, o->text, 0);
    top = r.y << 3;
    left = r.x << 3;
    row = win->y;
    if (r.h < top) {
        flag = 0;
    } else {
        row += 6;
        flag = 1;
    }
    py = row << 3;
    if (r.w - left < 0x40) {
        px = win->x * 8 + 0x29;
    } else if (r.w - left > 0x77) {
        px = win->x * 8 + 0x6f;
    } else {
        px = r.w - 8;
    }
    o->cursor = sub_0207aaa8(0x15b, px, py, 0xb, 0);
    sub_0207c078(o->cursor, flag, -1);
    sub_0207d298(o->cursor, 0);
    sub_0207d358(o->cursor, 0x80);
}
