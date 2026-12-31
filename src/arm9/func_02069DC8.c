#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 buf[0x12];
    s16 flag;
    s16 val;
    u8 pad16[0x12];
} Slot2069DC8;

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0x3e];
    u8 b40[0x188 - 0x40];
    Slot2069DC8 s[9];
    u8 b2f0;
    u8 pad2f1[3];
} P2069DC8;

extern P2069DC8 g_arm9_0218099C[];
extern void sub_0206afcc(s16);
extern void sub_0205335c(u8 *);
extern void sub_02051BC4(u8 *);
extern void sub_0201A154(u8 *, s32, s32);

void func_arm9_02069DC8(s16 idx)
{
    P2069DC8 *p = &g_arm9_0218099C[idx];

    if ((p->b1 & 1) == 0) return;
    if (p->b2f0 != 0) {
        sub_0206afcc(idx);
    }
    sub_0205335c((u8 *)p + 0x40);
    sub_0205335c((u8 *)p + 0xe4);
    if (p->s[0].flag != 0 && p->s[0].val != 0) {
        sub_02051BC4(p->s[0].buf);
        sub_0201A154(p->s[0].buf, 0, 0x28);
    }
    if (p->s[1].flag != 0 && p->s[1].val != 0) {
        sub_02051BC4(p->s[1].buf);
        sub_0201A154(p->s[1].buf, 0, 0x28);
    }
    if (p->s[2].flag != 0 && p->s[2].val != 0) {
        sub_02051BC4(p->s[2].buf);
        sub_0201A154(p->s[2].buf, 0, 0x28);
    }
    if (p->s[3].flag != 0 && p->s[3].val != 0) {
        sub_02051BC4(p->s[3].buf);
        sub_0201A154(p->s[3].buf, 0, 0x28);
    }
    if (p->s[4].flag != 0 && p->s[4].val != 0) {
        sub_02051BC4(p->s[4].buf);
        sub_0201A154(p->s[4].buf, 0, 0x28);
    }
    if (p->s[5].flag != 0 && p->s[5].val != 0) {
        sub_02051BC4(p->s[5].buf);
        sub_0201A154(p->s[5].buf, 0, 0x28);
    }
    if (p->s[6].flag != 0 && p->s[6].val != 0) {
        sub_02051BC4(p->s[6].buf);
        sub_0201A154(p->s[6].buf, 0, 0x28);
    }
    if (p->s[7].flag != 0 && p->s[7].val != 0) {
        sub_02051BC4(p->s[7].buf);
        sub_0201A154(p->s[7].buf, 0, 0x28);
    }
    if (p->s[8].flag != 0 && p->s[8].val != 0) {
        sub_02051BC4(p->s[8].buf);
        sub_0201A154(p->s[8].buf, 0, 0x28);
    }
    sub_0201A154((u8 *)p, 0, 0x2f4);
}
