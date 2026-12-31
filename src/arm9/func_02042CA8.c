#include "types.h"
#include "arm9_ca.h"

extern u16 g_arm9_0214AFF8[];
extern char g_arm9_02042D60[];
extern char g_arm9_02042D98[];
extern void sub_02050c88(u16, s32);
extern void sub_02050ccc(u16, s32);
extern void sub_0203d324(void);

void func_arm9_02042CA8(u8 *p, s32 a)
{
    u8 *q;

    if (g_arm9_0214AFF8[6] & 1) {
        sub_02050c88(a, 0);
        q = sub_02082320(g_arm9_02042D60, 0x106);
        g_arm9_0214AFF8[6] |= 4;
    } else if (g_arm9_0214AFF8[6] & 2) {
        sub_02050ccc(a, 0);
        q = sub_02082320(g_arm9_02042D98, 0x106);
        g_arm9_0214AFF8[6] |= 8;
    }
    sub_0203d324();
    *(u16 *)(q + 0x24) = *(u16 *)(p + 2);
    sub_0203e950(*(u16 *)(p + 2));
    func_arm9_0203EC50(p);
}

