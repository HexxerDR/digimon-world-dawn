#include "types.h"
#include "nitro_oam.h"

typedef struct {
    u8 pad[0x60];
    GXOamAttr *oam;
    u8 pad2[0xb9];
    u8 mode;
} S_02230458;

extern S_02230458 *data_02253A3C;
extern u8 data_022303DC[];
extern void sub_02230d20(s32, s32, s32);
extern void sub_0224cc74(s32, void *);

/* keyboard.c of the DWC utility (pokebw2 lib/dwcutilui): one row of keys leaves the screen */
void func_ov03_02230458(s32 task)
{
    s32 x;
    s32 y;

    G2_GetOBJPosition(data_02253A3C->oam, (u32 *)&x, (u32 *)&y);
    y += 12;
    sub_02230d20(data_02253A3C->mode, 1, y);
    if (y >= 0xc0) {
        sub_0224cc74(task, data_022303DC);
    }
}
