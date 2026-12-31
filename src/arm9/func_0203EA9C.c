#include "types.h"

extern u8 *sub_0208245c(void);
extern void sub_02203628(void);
extern void sub_0204c98c(s32, s32, s32);
extern void sub_0204c214(void);
extern void func_arm9_022034D0(void);
extern void sub_0203ebc4(u8);
extern void func_arm9_020823D8(u8 *);

void func_arm9_0203EA9C(void)
{
    u8 *o = sub_0208245c();

    switch (*(s32 *)(o + 0x1c)) {
    case 0:
        sub_02203628();
        *(s32 *)(o + 0x1c) = 0x12c;
        break;
    case 0x12c:
        *(s16 *)(o + 0x68) = *(s16 *)(o + 0x68) + *(s16 *)(o + 0x6c);
        sub_0204c98c(0, 0x90, *(s16 *)(o + 0x68));
        sub_0204c98c(0x900, 0x100, *(s16 *)(o + 0x68));
        sub_0204c98c(0xa00, 0x800, *(s16 *)(o + 0x68));
        sub_0204c214();
        if (*(s16 *)(o + 0x68) == *(s16 *)(o + 0x6a)) {
            *(s32 *)(o + 0x1c) = 0x2710;
        }
        break;
    case 0x2710:
        func_arm9_022034D0();
        if (o[0x6e] != 0xff) {
            sub_0203ebc4(o[0x6e]);
        }
        func_arm9_020823D8(o);
        break;
    }
}

