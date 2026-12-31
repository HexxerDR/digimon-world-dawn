#include "types.h"

void func_02089E4C(void *p);
void func_02004B48(s32 a);
s32 func_02089F4C(void *p);

extern u32 data_021F34A0;

// No template: the loop shape comes from the ROM listing (outer loop of 8, inner loop of 20)
s32 func_arm9_02089DC0(void *p)
{
    u32 j;
    u32 i;
    s32 ret;

    for (j = 0; j < 8; j++) {
        func_02089E4C(p);
        for (i = 0; i < 0x14; i++) {
            if (data_021F34A0 == 0) {
                return 0;
            }
            func_02004B48(100);
            ret = func_02089F4C(p);
            if (ret != 0) {
                return ret;
            }
        }
    }
    return 0;
}
