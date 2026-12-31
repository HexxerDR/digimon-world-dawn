#include "types.h"
#include "arm9_ca.h"

extern s32 g_arm9_0218EA0C[];
extern s32 g_arm9_02170ED8[];
extern void sub_02067c30(void);
extern void sub_02068770(void);
extern void func_arm9_020687A0(void);

void func_arm9_0205B96C(void)
{
    s32 h = *(s32 *)((u8 *)sub_0208245c() + 0x58);
    if (h != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], (void *)h);
    g_arm9_02170ED8[0] = -1;
    g_arm9_02170ED8[1] = 0;
    sub_02067c30();
    sub_02068770();
    func_arm9_020687A0();
}
