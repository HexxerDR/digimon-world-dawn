#include "types.h"
typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    s16 h6;
    s32 w8[6];
    u8 pad20[0x2e];
    u16 h4e;
    u8 pad50[0x574 - 0x50];
} Obj02072070;
extern Obj02072070 g_arm9_0217FE7C[];
extern void sub_0207ad14(s32);
extern void sub_0207ac54(s32);
void func_arm9_02072070(s16 idx)
{
    s32 i;
    Obj02072070 *p = &g_arm9_0217FE7C[idx];
    if ((p->b1 & 1) == 0) return;
    i = 0;
    if (p->h4e & 1) {
        for (; i < 6; i++) sub_0207ad14(p->w8[i]);
    } else {
        for (; i < 6; i++) sub_0207ac54(p->w8[i]);
    }
}
