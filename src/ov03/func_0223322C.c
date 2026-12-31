#include "types.h"
#include "nitro_oam.h"

typedef struct {
    u8 pad[0x28];
    GXOamAttr *oam;
} S_0223322C;

extern S_0223322C *data_02253A40;
extern u16 data_0224FB7C[];
extern u8 data_02233190[];
extern void sub_022326b0(s32, s32);
extern void sub_0224cc74(s32, void *);

/* keyboard.c of the DWC utility (pokebw2 lib/dwcutilui): one row of keys comes in, then the next one starts */
void func_ov03_0223322C(s32 task)
{
    s32 x;
    s32 y;

    G2_GetOBJPosition(data_02253A40->oam, (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > data_0224FB7C[0xd]) {
        sub_022326b0(2, y);
        return;
    }
    sub_022326b0(2, data_0224FB7C[0xd]);
    sub_022326b0(3, 0xc0);
    sub_0224cc74(task, data_02233190);
}
