#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0xa];
    s32 wc;
    u8 pad10[4];
    s32 w14;
    u8 pad18[8];
    u16 h20;
    u8 pad22[0x1c2];
} Ent020728C0;

extern Ent020728C0 g_arm9_cb_021803F0[];
extern void sub_0207ad14(s32);
extern void sub_0207ac54(s32);

void func_arm9_020728C0(s16 idx)
{
    Ent020728C0 *p = &g_arm9_cb_021803F0[idx];
    if ((p->b1 & 1) == 0) {
        return;
    }
    if ((p->h20 & 1) != 0) {
        sub_0207ad14(p->wc);
        sub_0207ad14(p->w14);
    } else {
        sub_0207ac54(p->wc);
        sub_0207ac54(p->w14);
    }
}
