#include "types.h"
#include "nitro_oam.h"

typedef struct {
    u8 pad[0x30];
    GXOamAttr *oam;
    u8 pad2[0xe9];
    u8 mode;
} S_022303DC;

extern S_022303DC *data_02253A3C;
extern u8 data_022302FC[];
extern void sub_02230d20(s32, s32, s32);
extern void sub_0224cc74(s32, void *);

/* keyboard.c of the DWC utility (pokebw2 lib/dwcutilui): one row of keys leaves the screen */
void func_ov03_022303DC(s32 task)
{
    s32 x;
    s32 y;

    G2_GetOBJPosition(data_02253A3C->oam, (u32 *)&x, (u32 *)&y);
    y += 12;
    sub_02230d20(data_02253A3C->mode, 0, y);
    if (y >= 0xc0) {
        sub_0224cc74(task, data_022302FC);
    }
}
