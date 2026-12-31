#include "types.h"

// disp (DWC utility UI button layout; pokebw2 button.c template, older version with a frame and a window)

typedef struct {
    u16 x;
    u16 y;
} Pos;

typedef struct {
    void *objects[2];
    void *objs[5];
    u8 variant;
} Ov03UiObject;

extern Ov03UiObject *data_02253B64;
extern Pos data_02250208[];
extern Pos data_02250194;
extern u8 data_022501A0[];
extern u8 data_022501B8[][2];
extern Pos data_02250238[][2];
extern Pos data_02250220[];
extern Pos data_02250222[];

void sub_0224a3cc(void *, s32, s32, s32);
void sub_02246470(void *, s32);
void sub_0224b6ec(s32, s32, s32, s32, void *);
void sub_0224b87c(s32, s32, void *);

void func_ov03_022464FC(s32 y)
{
    s32 i;
    s32 top;
    s32 bottom;
    u8 buf[8];

    sub_0224a3cc(data_02253B64->objects[0], -1, data_02250208[data_02253B64->variant].x, y);
    sub_0224a3cc(data_02253B64->objects[1], -1, data_02250194.x + data_02250208[data_02253B64->variant].x,
                 y + data_02250194.y);
    sub_02246470(data_02253B64->objects[0], y);
    sub_02246470(data_02253B64->objects[1], y);
    for (i = 0; i < data_022501A0[data_02253B64->variant]; i++) {
        sub_0224a3cc(data_02253B64->objs[i], -1,
                     data_02250238[data_02253B64->variant][data_022501B8[data_02253B64->variant][i]].x,
                     y + data_02250238[data_02253B64->variant][data_022501B8[data_02253B64->variant][i]].y -
                         data_02250208[data_02253B64->variant].y);
        sub_02246470(data_02253B64->objs[i], y);
    }
    top = y & 0xff;
    if (top >= 0xc0) {
        bottom = 0;
        top = 0;
    } else {
        bottom = top + data_02250222[data_02253B64->variant].x;
    }
    if (bottom > 0xc0) {
        bottom = 0xc0;
    }
    sub_0224b6ec(data_02250208[data_02253B64->variant].x, top,
                 data_02250208[data_02253B64->variant].x + data_02250220[data_02253B64->variant].x, bottom, buf);
    sub_0224b87c(0, 0, buf);
}
