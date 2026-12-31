#include "types.h"
#include "nitro_oam.h"

typedef struct {
    u8 pad[0x34];
    GXOamAttr *oam;
} S_0223237C;

extern S_0223237C *data_02253A40;
extern void sub_022326b0(s32, s32);
extern void sub_0224cc74(s32, void *);
extern void func_ov03_02232304(s32);

/* keyboard.c of the DWC utility (pokebw2 lib/dwcutilui): one row of keys leaves the screen */
void func_ov03_0223237C(s32 task)
{
    s32 x;
    s32 y;

    G2_GetOBJPosition(data_02253A40->oam, (u32 *)&x, (u32 *)&y);
    y += 12;
    sub_022326b0(3, y);
    if (y >= 0xc0) {
        sub_0224cc74(task, (void *)func_ov03_02232304);
    }
}
