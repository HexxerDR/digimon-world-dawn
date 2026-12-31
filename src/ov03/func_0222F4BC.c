#include "types.h"

// name in pokediamond's asm: ov13_0221E978 (template taskMain, dwcutilui button.c)

typedef struct UiObject {
    s32 objects[4];
    s32 selectTask;
    u8 pad14[2];
    s8 state;
    u8 variant;
    u8 locked;
} UiObject;

typedef struct Pos {
    u16 x;
    u16 y;
} Pos;

void func_0224B6B8(void *a, void *b, void *c);
s32 func_0224BDF8(void *a);
u32 *func_0224A620(s32 a, s32 b);
void func_0224A9D0(s32 a, s32 b, s32 c);
void func_0224A3CC(s32 a, s32 b, s32 c, s32 d);
void func_0224A358(s32 a, s32 b, s32 c);
s32 func_0224CD08(s32 a, void *b, s32 c, s32 d);
void func_ov03_0222F2D0(s32 a0);
extern UiObject *data_022539E8;
extern u8 data_0224F79C[];
extern u8 data_0224F798[];
extern Pos data_0224F7A4[];
extern u8 data_0224F7BC[][2];
extern u8 data_0224F7AC[][2];

void func_ov03_0222F4BC(void)
{
    s32 count = data_0224F79C[data_022539E8->variant];
    s32 i;
    u16 rect[4];
    s32 resource;

    if (!data_022539E8->locked) {
        if (data_022539E8->state != -1) {
            return;
        }
        for (i = 0; i < count; i++) {
            func_0224B6B8(&data_0224F7A4[data_0224F7BC[data_022539E8->variant][i]], data_0224F798, rect);
            if (!func_0224BDF8(rect)) {
                continue;
            }
            if (data_022539E8->selectTask != 0) {
                break;
            }
            resource = data_0224F7AC[data_022539E8->variant][i] + 1;
            func_0224A9D0(0, resource, (s32)func_0224A620(data_022539E8->objects[i], 0));
            func_0224A3CC(data_022539E8->objects[i], -1, data_0224F7A4[data_0224F7BC[data_022539E8->variant][i]].x,
                          data_0224F7A4[data_0224F7BC[data_022539E8->variant][i]].y);
            func_0224A358(data_022539E8->objects[i], -1, 1);
            data_022539E8->selectTask = func_0224CD08(0, (void *)func_ov03_0222F2D0, 0, 0x6E);
            data_022539E8->state = i;
            return;
        }
    }
    data_022539E8->state = -1;
}
