#include "types.h"
#include "arm9_cb.h"

extern u8 *sub_020e8f24_p(void);

void func_arm9_020E9424(u32 *d)
{
    u8 *s = sub_020e8f24_p();

    if (d == 0) {
        return;
    }
    d[0] = *(u16 *)(s + 0x2a);
    d[1] = *(u16 *)(s + 0x66);
    *(u16 *)(d + 2) = *(u8 *)(s + 0x28);
    *(s16 *)((u8 *)d + 10) = *(s16 *)(s + 0x60);
    *(s16 *)(d + 3) = *(s16 *)(s + 0x62);
    *(s16 *)((u8 *)d + 14) = *(s16 *)(s + 0x64);
}
