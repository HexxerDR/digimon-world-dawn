#include "types.h"

extern s32 *sub_02058ea4(s32);
extern void sub_02056ff8(void *);
extern void sub_020590cc(s32, s32);
extern void sub_02056e8c(void *);
extern void sub_02056ef0(void *);
extern void sub_02058f3c(s32, s32, s32);

void func_arm9_020574CC(u8 *p)
{
    s32 i;

    switch (p[0x1e]) {
    case 0:
        *(s32 *)(p + 0x78) = 0x1e;
        p[0x1e] = p[0x1e] + 1;
        return;
    case 1:
        *(s32 *)(p + 0x78) = *(s32 *)(p + 0x78) - 1;
        if (*(s32 *)(p + 0x78) == 0x1d) {
            i = 0;
            do {
                if (((u16 *)(p + 0x30))[i] != 0xff) {
                    ((u16 *)(p + 0x30))[i] = sub_02058ea4(((u16 *)(p + 0x30))[i])[3];
                }
                i++;
            } while (i < 0x14);
            sub_02056ff8(p);
            sub_020590cc(*(u16 *)(p + 0x3a), 10);
            sub_02056e8c(p);
            sub_02056ef0(p);
            if (p[0x21] >= 4) {
                sub_02058f3c(*(u16 *)(p + 0x30), 0xc0, 0x30);
                p[0x2d] = 10;
                p[0x2e] = 0;
            }
        }
        if (*(s32 *)(p + 0x78) <= 0) {
            p[0x1d] = 2;
        }
        break;
    }
}
