#include "types.h"
#include "nitro_oam.h"

typedef struct {
    u8 pad[0xc0];
    GXOamAttr *oam;
    u8 pad2[0x59];
    u8 mode;
} S_02231A4C;

extern S_02231A4C *data_02253A3C;
extern u16 data_0224F898[];
extern u8 data_022319B0[];
extern void sub_02230d20(s32, s32, s32);
extern void sub_0224cc74(s32, void *);

/* keyboard.c of the DWC utility (pokebw2 lib/dwcutilui): one row of keys comes in, then the next one starts */
void func_ov03_02231A4C(s32 task)
{
    s32 x;
    s32 y;

    G2_GetOBJPosition(data_02253A3C->oam, (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > data_0224F898[0x49]) {
        sub_02230d20(data_02253A3C->mode, 3, y);
        return;
    }
    sub_02230d20(data_02253A3C->mode, 3, data_0224F898[0x49]);
    sub_02230d20(data_02253A3C->mode, 4, 0xc0);
    sub_0224cc74(task, data_022319B0);
}
