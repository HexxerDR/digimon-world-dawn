#include "types.h"
#include "arm9_lib9.h"

extern void sub_020806e4(void);
extern void sub_02001784(s32);
extern void sub_020074a4(s32, s32, s32);
extern void sub_02001230(void);
extern void sub_02080690(void);

void func_arm9_02080660(void)
{
    sub_020806e4();
    sub_02001784(0x1FF);
    sub_020074a4(0, 0x6800000, 0xA4000);
    sub_02001230();
    sub_02080690();
}
