#include "types.h"
#include "nitro_oam.h"

typedef struct {
    u8 pad[0x1c];
    GXOamAttr *oam;
} S_022332C8;

extern S_022332C8 *data_02253A40;
extern u16 data_0224FB7C[];
extern void sub_022326b0(s32, s32);
extern void sub_0224cc74(s32, void *);
extern void func_ov03_0223322C(s32);

/* keyboard.c of the DWC utility (pokebw2 lib/dwcutilui): one row of keys comes in, then the next one starts */
void func_ov03_022332C8(s32 task)
{
    s32 x;
    s32 y;

    G2_GetOBJPosition(data_02253A40->oam, (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > data_0224FB7C[7]) {
        sub_022326b0(1, y);
        return;
    }
    sub_022326b0(1, data_0224FB7C[7]);
    sub_022326b0(2, 0xc0);
    sub_0224cc74(task, (void *)func_ov03_0223322C);
}
