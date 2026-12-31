#include "types.h"
#include "arm9_bb.h"

extern u8 *sub_0208245c(void);
extern void sub_0204d430(s32);
extern void sub_0204d444(s32);
extern void sub_0207f990(u8 *p);
extern void sub_020cccac(s32, s32);
extern s32 g_arm9_021F8148;

void func_arm9_020D33FC(void)
{
    u8 *o = sub_0208245c();

    switch (*(s32 *)(o + 0x1c)) {
    case 0:
        sub_0204d430(*(s32 *)(o + 0x58));
        sub_0204d430(*(s32 *)(o + 0x5c));
        sub_0207f990(o + 0x28);
        sub_0204d444(*(s32 *)(o + 0x60));
        sub_0204d444(*(s32 *)(o + 0x64));
        sub_0207f990(o + 0x40);
        break;
    case 1:
        sub_0204d430(*(s32 *)(o + 0x58));
        sub_0207f990(o + 0x28);
        sub_0204d444(*(s32 *)(o + 0x60));
        sub_0207f990(o + 0x40);
        break;
    case 2:
        sub_020cccac(1, *(s32 *)(o + 0x58));
        sub_0207f990(o + 0x28);
        sub_020cccac(0, *(s32 *)(o + 0x60));
        sub_020cccac(0, *(s32 *)(o + 0x64));
        sub_0207f990(o + 0x40);
        break;
    case 3:
        sub_020cccac(1, *(s32 *)(o + 0x58));
        sub_0207f990(o + 0x28);
        sub_020cccac(0, *(s32 *)(o + 0x60));
        sub_020cccac(0, *(s32 *)(o + 0x64));
        sub_0207f990(o + 0x40);
        break;
    case 4:
        sub_020cccac(1, *(s32 *)(o + 0x58));
        sub_0207f990(o + 0x28);
        sub_020cccac(0, *(s32 *)(o + 0x60));
        sub_0207f990(o + 0x40);
        break;
    case 5:
        sub_0207f990(o + 0x28);
        break;
    case 6:
        sub_020cccac(0, *(s32 *)(o + 0x60));
        sub_0207f990(o + 0x40);
        sub_0207f990(o + 0x28);
        break;
    case 7:
        sub_0207f990(o + 0x28);
        sub_0207f990(o + 0x40);
        break;
    case 8:
        sub_0207f990(o + 0x28);
        sub_0207f990(o + 0x40);
        break;
    }
    g_arm9_021F8148 = 0;
}
