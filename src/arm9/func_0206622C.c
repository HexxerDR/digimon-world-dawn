#include "types.h"

typedef struct {
    void (*w0)(void);
    s32 w4;
    s32 w8;
    s32 wc;
} E0206622C;

extern u8 *sub_02062338(void);
extern void sub_0204cba0(u16, u16, s32);
extern void sub_0207d750(E0206622C *);
extern void sub_0206631c(void);

void func_arm9_0206622C(void)
{
    u8 *p = sub_02062338();
    s32 i;
    if (p == 0) return;
    for (i = 0; i < 3; i++) {
        if (((E0206622C *)(p + 0x34))[i].w0 == sub_0206631c) break;
    }
    if (i == 3) return;
    sub_0204cba0(*(u16 *)(p + 0x8c) * 0x10 + 0xa00, 0x10, ((E0206622C *)(p + 0x34))[i].w8 + 4);
    sub_0207d750((E0206622C *)(p + 0x34) + i);
}
