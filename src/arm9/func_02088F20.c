#include "types.h"

extern u8 g_arm9_021308FC[];

s32 func_02006B84(void);
void func_020075BC(u8 *p, void *q, s32 n);
void func_02004DB8(s32 a);
void func_02006B98(s32 a);

void func_arm9_02088F20(u8 *a, u8 *hdr, u32 n)
{
    u8 *node;
    u8 *head;
    s32 r8;
    u16 bA;
    u16 bB;
    u32 want;
    u32 cap;

    r8 = func_02006B84();
    for (head = *(u8 **)(g_arm9_021308FC + 8); head != 0; head = *(u8 **)(head + 0x68)) {
        node = *(u8 **)(head + 0xA4);
        if (node == 0) {
            continue;
        }
        if (*(u32 *)node == 0) {
            continue;
        }
        if (node[8] != 0x0B) {
            continue;
        }
        if ((u16)*(u32 *)node != *(u16 *)(hdr + 4)) {
            continue;
        }
        if (*(u16 *)(node + 0xA) != *(u16 *)(hdr + 6)) {
            continue;
        }
        if (*(u32 *)(node + 0x44) != 0) {
            continue;
        }
        bA = (u16)((*(u16 *)(a + 0xC) >> 8) | (*(u16 *)(a + 0xC) << 8));
        bB = (u16)((*(u16 *)(a + 0xE) >> 8) | (*(u16 *)(a + 0xE) << 8));
        want = ((u32)bA << 16) | bB;
        if (*(u32 *)(node + 0x1C) != want) {
            continue;
        }
        cap = *(u32 *)(node + 0x3C);
        want = n - 8;
        if (want > cap) {
            *(u32 *)(node + 0x44) = cap;
        } else {
            *(u32 *)(node + 0x44) = want;
        }
        func_020075BC(hdr + 8, *(void **)(node + 0x40), (s32)*(u32 *)(node + 0x44));
        if (*(u32 *)(node + 4) == 3) {
            *(u32 *)(node + 4) = 0;
            func_02004DB8((s32)*(u32 *)node);
        }
        break;
    }
    func_02006B98(r8);
}
