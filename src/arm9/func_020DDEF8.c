#include "types.h"
#include "arm9_ha.h"

void sub_020dc4a4(void);
extern u16 *g_arm9_021FA884;

void func_arm9_020DDEF8(void)
{
    sub_020dc4a4();
    g_arm9_021FA884[2] &= ~0x40;
}
