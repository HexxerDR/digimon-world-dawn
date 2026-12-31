#include "types.h"

extern void sub_0204f384(s32);
extern void sub_0204f99c(s32);
extern void sub_02058dcc(s32);
extern void sub_0204f2bc(s32);
extern void sub_0204f2b0(s32);
extern void sub_02058820(s32);
extern u8 *sub_0208245c(void);
extern void func_arm9_020823D8(u8 *);

void func_arm9_0205861C(u8 *p)
{
    s32 i;

    switch (p[0x1e]) {
    case 0:
        *(s32 *)(p + 0x78) = 0x1e;
        p[0x1e] += 1;
        break;
    case 1:
        *(s32 *)(p + 0x78) -= 1;
        if (*(s32 *)(p + 0x78) > 0) {
            return;
        }
        sub_0204f384(p[0x24]);
        sub_0204f99c(p[0x25]);
        sub_0204f99c(p[0x26]);
        i = 0xff;
        do {
            sub_02058dcc(i);
        } while (--i >= 0);
        if (p[0x1c] & 1) {
            sub_0204f2bc(*(s8 *)(p + 0x27));
            sub_0204f2bc(*(s8 *)(p + 0x28));
        } else {
            sub_0204f2b0(*(s8 *)(p + 0x27));
            sub_0204f2b0(*(s8 *)(p + 0x28));
        }
        sub_02058820(1);
        func_arm9_020823D8(sub_0208245c());
        p[0x1d] = 6;
        break;
    }
}
