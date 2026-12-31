#include "types.h"

extern u32 g_arm9_021F34A0;

u32 func_0208A6DC(void *data, u32 len, u32 sum);
s32 func_0208A6C0(u16 x);
void func_02089810(void *p, s32 n, void *d, u32 len, u32 x, s32 one);

void func_arm9_02089614(u8 *a0, u32 a1, u8 *obj)
{
    u8 *buf;
    u8 *r4;
    u32 sum;
    s32 ret;
    u16 x;
    u16 y;

    buf = *(u8 **)(obj + 0x4C);
    r4 = buf + 0x22;
    x = (u16)(g_arm9_021F34A0 >> 16);
    *(u16 *)(r4 - 0x0C) = (u16)((x >> 8) | (x << 8));
    x = (u16)g_arm9_021F34A0;
    *(u16 *)(r4 - 0x0A) = (u16)((x >> 8) | (x << 8));
    x = (u16)(*(u32 *)(obj + 0x1C) >> 16);
    *(u16 *)(r4 - 0x08) = (u16)((x >> 8) | (x << 8));
    x = (u16)*(u32 *)(obj + 0x1C);
    *(u16 *)(r4 - 0x06) = (u16)((x >> 8) | (x << 8));
    *(u16 *)(r4 - 0x04) = 0x1100;
    y = (u16)(a1 + 8);
    *(u16 *)(r4 + 0x04) = (u16)((y >> 8) | (y << 8));
    *(u16 *)(r4 - 0x02) = *(u16 *)(r4 + 0x04);
    *(u16 *)(r4 + 0x02) = (u16)((*(u16 *)(obj + 0x18) >> 8) | (*(u16 *)(obj + 0x18) << 8));
    *(u16 *)(buf + 0x22) = (u16)((*(u16 *)(obj + 0xA) >> 8) | (*(u16 *)(obj + 0xA) << 8));
    *(u16 *)(r4 + 0x06) = 0;
    sum = func_0208A6DC(r4 - 0x0C, 0x14, 0);
    sum = func_0208A6DC(a0, a1, sum);
    ret = func_0208A6C0((u16)sum);
    *(u16 *)(r4 + 0x06) = (u16)((ret >> 8) | (ret << 8));
    func_02089810(r4, 8, a0, a1, *(u32 *)(obj + 0x1C), 0x11);
}
