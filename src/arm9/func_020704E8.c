#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0xa];
    s32 w0c;
    u8 pad10[4];
    s32 w14;
    u8 pad18[4];
    s32 w1c;
    u8 pad20[8];
    u16 h28;
    u8 pad2a[0x52];
} E_020704E8;

extern E_020704E8 g_arm9_0217EBE0[];
extern void sub_0207ad14(s32);
extern void sub_0207ac54(s32);

void func_arm9_020704E8(s16 a)
{
    E_020704E8 *e = &g_arm9_0217EBE0[a];
    if ((e->b1 & 1) == 0) return;
    if ((e->h28 & 1) != 0) {
        sub_0207ad14(e->w0c);
        sub_0207ad14(e->w14);
        sub_0207ad14(e->w1c);
    } else {
        sub_0207ac54(e->w0c);
        sub_0207ac54(e->w14);
        sub_0207ac54(e->w1c);
    }
}
