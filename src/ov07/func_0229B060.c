#include "types.h"
#include "ov07_u.h"

extern u8 g_022A4830[];
extern s32 g_0218EA0C;
u8 *func_0208245C(void);
void func_020807CC(void);
void func_020C6D28(s32, s32);

void func_ov07_0229B060(void)
{
    s32 v = *(s32 *)(func_0208245C() + 0x54);
    if (v != 0) {
        func_020807CC();
    }
    func_020C6D28(g_0218EA0C, v);
    *(s32 *)g_022A4830 = -1;
    *(s32 *)(g_022A4830 + 4) = 0;
}
