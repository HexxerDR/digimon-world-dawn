#include "types.h"

extern u8 *sub_0208245c(void);
extern void sub_0204be10(u8 *);
extern void sub_0204bd40(u8 *);
extern void sub_020c33f0(s32);
extern void sub_020c444c(s32, s32);
extern s32 g_arm9_0218EA7C;

void func_arm9_0204BC9C(void) {
    u8 *p = sub_0208245c();
    switch (*(s16 *)(p + 0x1c)) {
    case 0:
        sub_0204be10(p);
        sub_0204bd40(p);
        break;
    case 1:
        if (((*(s16 *)(p + 0x28))--) != 0) {
            return;
        }
        *(s16 *)(p + 0x1e) = -1;
        *(s16 *)(p + 0x1c) = 0;
        sub_020c444c(g_arm9_0218EA7C, *(s32 *)(p + 0x34) - 1);
        break;
    case 2:
        sub_020c33f0(*(s32 *)(p + 0x38));
        if (*(s32 *)(p + 0x38) == 1) {
            *(s32 *)(p + 0x38) = 0;
        } else {
            *(s32 *)(p + 0x38) = 1;
        }
        *(s16 *)(p + 0x1c) = 0;
        break;
    }
}
