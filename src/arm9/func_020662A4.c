#include "types.h"

typedef struct {
    void (*w0)(void);
    s32 w4;
    s32 w8;
    s32 wc;
} E020662A4;

extern u8 *sub_02062370(s32);
extern void sub_0204cbb4(u16, u16, s32);
extern void sub_0207d750(E020662A4 *);
extern void sub_020663e4(void);

void func_arm9_020662A4(s32 a)
{
    u8 *p = sub_02062370(a);
    s32 i;
    if (p == 0) return;
    for (i = 0; i < 3; i++) {
        if (((E020662A4 *)(p + 0x34))[i].w0 == sub_020663e4) break;
    }
    if (i == 3) return;
    sub_0204cbb4(*(u16 *)(p + 0x8c) * 0x10 + 0xa00, 0x10, ((E020662A4 *)(p + 0x34))[i].w8 + 4);
    sub_0207d750((E020662A4 *)(p + 0x34) + i);
}
