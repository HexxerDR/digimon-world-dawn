#include "types.h"
#include "nitro_oam.h"

typedef struct {
    u8 pad[0x10];
    GXOamAttr *oam;
} S_02232214;

extern S_02232214 *data_02253A40;
extern u8 data_02232150[];
extern void sub_022326b0(s32, s32);
extern void sub_0224cc74(s32, void *);

/* keyboard.c of the DWC utility (pokebw2 lib/dwcutilui): one row of keys leaves the screen */
void func_ov03_02232214(s32 task)
{
    s32 x;
    s32 y;

    G2_GetOBJPosition(data_02253A40->oam, (u32 *)&x, (u32 *)&y);
    y += 12;
    sub_022326b0(0, y);
    if (y >= 0xc0) {
        sub_0224cc74(task, data_02232150);
    }
}
