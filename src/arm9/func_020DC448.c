#include "types.h"
#include "arm9_ha.h"

extern u8 *sub_020dbda0(s32, s32);
extern void sub_020dc4a4(void);
void func_arm9_020DC4EC(void);
extern u8 *g_arm9_021FA878;

void func_arm9_020DC448(u8 param_1)
{
    u8 *p = sub_020dbda0(0x34, 0x20);
    g_arm9_021FA878 = p;
    *p = param_1;
    sub_020dc4a4();
    func_arm9_020DC4EC();
}
