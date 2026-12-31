#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[6];
    s32 w8[2];
    u8 pad10[0xa];
    u16 h1a;
    u8 pad1c[0x98 - 0x1c];
} P206EB8C;

extern P206EB8C g_arm9_0217ECDC[];
extern void sub_0207ad14(s32);
extern void sub_0207ac54(s32);

void func_arm9_0206EB8C(s16 idx)
{
    s32 i;
    P206EB8C *p = &g_arm9_0217ECDC[idx];
    if ((p->b1 & 1) == 0) return;
    i = 0;
    if ((p->h1a & 1) != 0) {
        do {
            sub_0207ad14(p->w8[i]);
            i++;
        } while (i < 2);
    } else {
        do {
            sub_0207ac54(p->w8[i]);
            i++;
        } while (i < 2);
    }
}
