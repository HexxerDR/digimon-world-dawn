#include "types.h"
#include "arm9_ha.h"

s32 sub_020cbdc8(void);

void func_arm9_020CC1F0(void)
{
    u8 *p;
    p = (u8 *)sub_0208245c();
    if (sub_020cbdc8() != 1) {
        return;
    }
    func_arm9_020823D8(p);
}
