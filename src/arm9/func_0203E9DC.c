#include "types.h"

extern u8 *sub_0208245c(void);
extern void sub_022035f0(void);
extern void sub_0204c8ac(s32, s32, s32);
extern void sub_0204c1fc(void);
extern void func_022033B0(void);
extern void sub_0203ebc4(u8);
extern void func_arm9_020823D8(u8 *);

void func_arm9_0203E9DC(void)
{
    u8 *o = sub_0208245c();

    switch (*(s32 *)(o + 0x1c)) {
    case 0:
        sub_022035f0();
        *(s32 *)(o + 0x1c) = 0x12c;
        break;
    case 0x12c:
        *(s16 *)(o + 0x68) = *(s16 *)(o + 0x68) + *(s16 *)(o + 0x6c);
        sub_0204c8ac(0, 0x90, *(s16 *)(o + 0x68));
        sub_0204c8ac(0x900, 0x100, *(s16 *)(o + 0x68));
        sub_0204c8ac(0xa00, 0x800, *(s16 *)(o + 0x68));
        sub_0204c1fc();
        if (*(s16 *)(o + 0x68) == *(s16 *)(o + 0x6a)) {
            *(s32 *)(o + 0x1c) = 0x2710;
        }
        break;
    case 0x2710:
        func_022033B0();
        if (o[0x6e] != 0xff) {
            sub_0203ebc4(o[0x6e]);
        }
        func_arm9_020823D8(o);
        break;
    }
}
