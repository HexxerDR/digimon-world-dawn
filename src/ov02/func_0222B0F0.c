#include "types.h"
#include "ov02_a.h"

void func_ov02_0222E108(s32 idx);
void func_ov02_0222F240(void);

/* 0x0222B0F0: battle teardown of the display side */
void func_ov02_0222B0F0(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (i >= 2) {
            func_0204B99C((u8)i, g_Battle->bgMain[i].unk218);
        }
        func_0204A984(i, 0, 0, 0x20, 0x20, 0);
    }
    for (i = 4; i >= 0; i--) {
        func_ov02_0222E108((u8)i);
    }
    func_ov02_0222F240();
    g_Battle->unk6C98 = 0;
    for (i = 0; i < 5; i++) {
        Sprite *spr = func_02058E64(i + 0x90);
        if (spr != NULL && (spr->flags & 2)) {
            g_Battle->unk6C98 |= 1 << i;
        }
    }
    for (i = 0x80; i < 0xA8; i++) {
        func_02058DCC(i);
    }
    func_0204F2BC(5);
    func_0204F2BC(6);
    func_0204F2BC(7);
    func_0204F2BC(8);
    func_0204F2BC(9);
    func_0204F2BC(10);
    func_0204F2BC(11);
    g_Battle->unk486F = 2;
}
