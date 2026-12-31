#include "types.h"
#include "nitro_oam.h"

typedef struct {
    u8 pad[0xc0];
    GXOamAttr *oam;
    u8 pad2[0x59];
    u8 mode;
} S_02230550;

extern S_02230550 *data_02253A3C;
extern void sub_02230d20(s32, s32, s32);
extern void sub_0224cc74(s32, void *);
void func_ov03_022304D4(s32);

/* keyboard.c of the DWC utility (pokebw2 lib/dwcutilui): one row of keys leaves the screen */
void func_ov03_02230550(s32 task)
{
    s32 x;
    s32 y;

    G2_GetOBJPosition(data_02253A3C->oam, (u32 *)&x, (u32 *)&y);
    y += 12;
    sub_02230d20(data_02253A3C->mode, 3, y);
    if (y >= 0xc0) {
        sub_0224cc74(task, (void *)func_ov03_022304D4);
    }
}
