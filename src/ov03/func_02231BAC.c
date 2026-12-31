#include "types.h"
#include "nitro_oam.h"

typedef struct {
    u8 pad[0x60];
    GXOamAttr *oam;
    u8 pad2[0xb9];
    u8 mode;
} S_02231BAC;

extern S_02231BAC *data_02253A3C;
extern u16 data_0224F898[];
extern void sub_02230d20(s32, s32, s32);
extern void sub_0224cc74(s32, void *);
extern void func_ov03_02231AFC(s32);

/* keyboard.c of the DWC utility (pokebw2 lib/dwcutilui): one row of keys comes in, then the next one starts */
void func_ov03_02231BAC(s32 task)
{
    s32 x;
    s32 y;

    G2_GetOBJPosition(data_02253A3C->oam, (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > data_0224F898[0x19]) {
        sub_02230d20(data_02253A3C->mode, 1, y);
        return;
    }
    sub_02230d20(data_02253A3C->mode, 1, data_0224F898[0x19]);
    sub_02230d20(data_02253A3C->mode, 2, 0xc0);
    sub_0224cc74(task, (void *)func_ov03_02231AFC);
}
