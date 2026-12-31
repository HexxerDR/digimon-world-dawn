#include "types.h"
#include "nitro_oam.h"

typedef struct {
    u8 pad[0xfc];
    s32 cell;
    u8 pad2[0x1d];
    u8 mode;
} S_022305CC;

extern S_022305CC *data_02253A3C;
extern u8 data_02230550[];
extern GXOamAttr *sub_0224a620(s32, s32);
extern void sub_02230d20(s32, s32, s32);
extern void sub_0224cc74(s32, void *);

/* keyboard.c of the DWC utility (pokebw2 lib/dwcutilui): one row of keys leaves the screen */
void func_ov03_022305CC(s32 task)
{
    s32 x;
    s32 y;

    G2_GetOBJPosition(sub_0224a620(data_02253A3C->cell, 0), (u32 *)&x, (u32 *)&y);
    y += 12;
    sub_02230d20(data_02253A3C->mode, 4, y);
    if (y >= 0xc0) {
        sub_0224cc74(task, data_02230550);
    }
}
