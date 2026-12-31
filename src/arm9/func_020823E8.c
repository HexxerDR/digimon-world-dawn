#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02082478(u32);
void func_arm9_020823D8(void);

void func_arm9_020823E8(u32 p0)
{
    if (p0 <= 1) {
        return;
    }
    func_arm9_02082478(p0);
    func_arm9_020823D8();
}
