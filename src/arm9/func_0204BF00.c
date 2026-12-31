#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0214C320[];
extern u8 *sub_02082478(s32);
extern void sub_0204bfc4(void);
extern void sub_0204c058(void);

void func_arm9_0204BF00(void)
{
    u8 *r;
    r = sub_02082478(*(u32 *)(g_arm9_0214C320 + 0x14));
    if (*(s16 *)(r + 0x1e) == -1) {
        return;
    }
    *(s16 *)(r + 0x20) = -2;
    sub_0204bfc4();
    sub_0204c058();
}
