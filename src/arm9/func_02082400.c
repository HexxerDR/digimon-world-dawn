#include "types.h"

void *sub_0208246c(void);

void func_arm9_02082400(u32 a, u32 b)
{
    u8 *p;

    p = *(u8 **)((u8 *)sub_0208246c() + 8);
    for (;;) {
        if (*(u16 *)(p + 0x18) >= a) {
            break;
        }
        p = *(u8 **)(p + 8);
    }
    for (;;) {
        if (*(u16 *)(p + 0x18) > b) {
            return;
        }
        if (*(u8 **)(p + 8) == 0) {
            return;
        }
        *(u32 *)(p + 0xc) = 1;
        p = *(u8 **)(p + 8);
    }
}
