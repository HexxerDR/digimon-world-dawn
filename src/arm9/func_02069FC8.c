#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0xe];
    s32 w10[4];
    u8 pad20[0x1a];
    u16 h3a;
    u8 pad3c[0x2f4 - 0x3c];
} P2069FC8;

extern P2069FC8 g_arm9_0218099C[];
extern void sub_0207ad14(s32);
extern void sub_0207ac54(s32);

void func_arm9_02069FC8(s16 idx)
{
    s32 i;
    P2069FC8 *p = &g_arm9_0218099C[idx];
    if ((p->b1 & 1) == 0) return;
    i = 0;
    if ((p->h3a & 1) != 0) {
        do {
            sub_0207ad14(p->w10[i]);
            i++;
        } while (i < 4);
    } else {
        do {
            sub_0207ac54(p->w10[i]);
            i++;
        } while (i < 4);
    }
}
