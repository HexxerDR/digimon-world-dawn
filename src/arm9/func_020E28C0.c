#include "types.h"
#include "arm9_cb.h"

extern s32 *sub_020d9d14(void);
extern s32 *sub_020d9b24_r(void);

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
    s32 w24;
    s32 w28;
    u8 pad2c[4];
    s32 w30;
    s32 w34;
    u8 *w38;
    s32 w3c;
} O020E28C0;

void func_arm9_020E28C0(O020E28C0 *o)
{
    o->w30 = 0;
    if (sub_020d9b24_r()[0] == 1) {
        o->w30 = (s32)(sub_020d9b24_r() + 1);
    }
    {
        o->w34 = (s32)(sub_020d9d14() + 1);
        o->w38 = (u8 *)sub_020d9d14() + 0x37a4;
        o->w3c = (s32)((u8 *)sub_020d9d14() + 0x3984);
        o->w20 = 0;
        o->w24 = 0;
        while (o->w24 < 4) {
            if (*(s32 *)(o->w38 + o->w24 * 0x78) == 0) {
                break;
            }
            o->w24 = o->w24 + 1;
        }
        o->w28 = -1;
    }
    o->w1c = 0;
}

