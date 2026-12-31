#include "types.h"

typedef struct {
    u32 pad;
    u16 h4;
    u16 h6;
} E020308A4;

void func_arm9_020308A4(u8 *base)
{
    s32 i;
    E020308A4 *q;
    u16 *r;
    u8 *p;
    q = (E020308A4 *)(base + 0x4530);
    r = (u16 *)(base + 0x46f8);
    p = base + 0x408c;
    for (i = 0; i < 99; i++) {
        *(u16 *)(p + 4) = 0xffff;
        p += 0xc;
    }
    for (i = 0; i < 0x39; i++) {
        q[i].h4 = 0xffff;
    }
    for (i = 0; i < 0x83; i++) {
        r[i] = 0xffff;
    }
}
