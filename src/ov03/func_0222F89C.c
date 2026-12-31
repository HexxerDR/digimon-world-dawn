#include "types.h"

/* DWCi_BTNlInit (DWC utility UI button.c; pokebw2 lib/dwcutilui template written literally). */
typedef struct DWCUtilUiObject {
    void *objects[3];
    void *task;
    void *selectTask;
    u16 counter;
    s8 state;
    u8 variant;
    u8 locked;
    u8 exiting;
} DWCUtilUiObject;

extern DWCUtilUiObject *data_022539E8;
extern const u8 data_0224F79C[];
extern const u8 data_0224F7AC[][2];
extern u8 data_0222F6A8[];
extern void *sub_0224bb24(u32 size, s32 align);
extern void *sub_0224a950(s32 a, s32 res, s32 c);
extern void sub_0224a358(void *obj, s32 prio, s32 c);
extern void sub_0222f71c(int y);
extern void *sub_0224cd08(s32 a, void *func, void *arg, s32 prio);

void func_ov03_0222F89C(int variant)
{
    int count = data_0224F79C[variant];
    int i;

    data_022539E8 = sub_0224bb24(sizeof(DWCUtilUiObject), 4);
    data_022539E8->state = -2;
    data_022539E8->variant = variant;
    for (i = 0; i < count; i++) {
        data_022539E8->objects[i] = sub_0224a950(0, data_0224F7AC[variant][i], 1);
        sub_0224a358(data_022539E8->objects[i], -1, 1);
    }
    data_022539E8->objects[2] = sub_0224a950(0, 1, 1);
    sub_0224a358(data_022539E8->objects[2], -1, 1);
    sub_0222f71c(0xc0);
    data_022539E8->task = sub_0224cd08(0, data_0222F6A8, NULL, 0x78);
}
