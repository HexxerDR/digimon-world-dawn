#include "types.h"

extern void sub_02001784(s32);
extern void sub_020074a4(s32, s32, s32);
extern void sub_02001230(void);

void func_ov03_0224C960(void)
{

    sub_02001784(0x1f3);
    sub_020074a4(0, 0x6800000, 0x40000);
    sub_020074a4(0, 0x6880000, 0x24000);
    sub_02001230();
    sub_020074a4(0x200, 0x7000000, 0x400);
    sub_020074a4(0, 0x5000000, 0x400);
    sub_020074a4(0x200, 0x7000400, 0x400);
    sub_020074a4(0, 0x5000400, 0x400);
}
