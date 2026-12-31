#include "types.h"
#include "arm9_ha.h"

extern void sub_020de570(void);
void sub_020dc72c(void);
extern u8 *g_arm9_021FA888;

void func_arm9_020DF844(void)
{
    u8 *p = g_arm9_021FA888;
    if (p[0x31] != 0xff && p[0x32] != 0xff) {
        sub_020de570();
        sub_020dc72c();
    }
}
