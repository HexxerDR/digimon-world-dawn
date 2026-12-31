#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[6];
    s32 w8;
    u8 pad[0x128 - 0xc];
} E_0206F680;

extern E_0206F680 g_arm9_cb_0217EFC0[];

void func_arm9_0206F680(s16 idx, s32 v)
{
    E_0206F680 *e = &g_arm9_cb_0217EFC0[idx];
    if ((e->b1 & 1) != 0) {
        e->b1 = e->b1 | 2;
        e->w8 = v;
    }
}
