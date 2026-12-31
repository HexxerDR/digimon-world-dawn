#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[6];
    s32 w8;
    s32 wc;
    u8 pad10[4];
    s32 w14[3];
    s32 w20[3];
    u8 pad2c[8];
    u16 h34;
    u8 pad36[0x128 - 0x36];
} E_0206F5F4;

extern E_0206F5F4 g_arm9_cb_0217EFC0[];

void func_arm9_0206F5F4(s16 idx)
{
    E_0206F5F4 *e = &g_arm9_cb_0217EFC0[idx];
    s32 i;
    if ((e->b1 & 1) == 0) {
        return;
    }
    i = 0;
    if ((e->h34 & 1) != 0) {
        sub_0207ad14(e->wc);
        do {
            sub_0207ad14(e->w14[i]);
            sub_0207ad14(e->w20[i]);
            i++;
        } while (i < 3);
    } else {
        sub_0207ac54(e->wc);
        do {
            sub_0207ac54(e->w14[i]);
            sub_0207ac54(e->w20[i]);
            i++;
        } while (i < 3);
    }
}
