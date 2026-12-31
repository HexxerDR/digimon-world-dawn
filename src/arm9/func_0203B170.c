#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 pad0[1];
    u8 b1;
    u8 pad2[0xa];
    s32 w0c;
    u8 pad10[4];
    s32 w14;
    u8 pad18[4];
    s32 w1c;
    u8 pad20[0xa];
    u16 h2a;
    u8 pad2c[0x1ec];
} E_0203B170;

extern E_0203B170 g_arm9_0213DC58[];
extern void sub_0207ad14(s32);
extern void sub_0207ac54(s32);

void func_arm9_0203B170(s16 idx)
{
    E_0203B170 *e = &g_arm9_0213DC58[idx];
    if ((e->b1 & 1) == 0) {
        return;
    }
    if ((e->h2a & 1) != 0) {
        sub_0207ad14(e->w0c);
        sub_0207ad14(e->w1c);
        sub_0207ad14(e->w14);
        return;
    }
    sub_0207ac54(e->w0c);
    sub_0207ac54(e->w1c);
    sub_0207ac54(e->w14);
}
