#include "types.h"
#include "ov02_a.h"

s32 func_ov02_0222D574(u8 i);
void func_ov02_0222E26C(u8 i, s32 a, s32 b);
void func_0204C98C(s32 a, s32 b, s16 c);
void func_0204C214(void);

/* 0x0223A9D8: refresh the target-cursor highlight for column mask `mask` and animate the cursor fade */
void func_ov02_0223A9D8(u32 mask, s32 turn)
{
    Battle *battle = g_Battle;
    u32 all;
    s32 found;
    BattleFighter *f;
    long i;
    u16 color;
    u16 r;
    u16 g;
    u16 b;
    BgRes *bg = &battle->bg[0];

    if (battle->unk6869 != 0) {
        func_0201A0E8(&bg->colors[0], bg->out[0]->unkC, 0x20);
        for (i = 0; i < 5; i++) {
            if (mask & (0x10 >> i)) {
                color = bg->colors[3 + i].a;
                r = color & 0x1F;
                g = (color & 0x3E0) >> 5;
                b = (color & 0x7C00) >> 10;
                if (g_Battle->unk686A == 0) {
                    b = g_Battle->unk6896 & ~0x80;
                } else {
                    r = g_Battle->unk6896 & ~0x80;
                }
                bg->colors[3 + i].a = r | ((b << 10) | (g << 5));
            }
        }
        func_0204CBA0(0xF0, 0x10, &bg->colors[0]);
    }
    battle = g_Battle;
    if (battle->unk5755 == 1 && battle->turns[turn].fighter <= 5 && battle->unk6869 == 1) {
        all = 0;
        found = 0;
        f = &battle->fighters[6];
        for (i = 6; i <= 11; i++, f++) {
            if (f->slot != -1) {
                all |= f->posMask;
                if (f->posMask & mask) {
                    found = 1;
                }
            }
        }
        if (found == 1) {
            mask = all;
        }
    }
    for (i = 0; i < 5; i++) {
        battle = g_Battle;
        f = &battle->fighters[func_ov02_0222D574(i)];
        if ((battle->unk6869 == 0 && f->slot >= 6) || (battle->unk6869 == 1 && f->slot <= 5)) {
            func_ov02_0222E26C(i, 7, 0);
        } else if (f->slot != -1) {
            if (f->posMask & mask) {
                func_ov02_0222E26C(i, 8, 0);
                func_0204C98C(0x980, 0x10, 0xE - (g_Battle->unk6896 & ~0x80) / 2);
                func_0204C214();
            } else {
                func_ov02_0222E26C(i, 7, 0);
            }
        }
    }
    if (g_Battle->unk6896 & 0x80) {
        g_Battle->unk6896 -= 2;
        if ((g_Battle->unk6896 & ~0x80) == 0) {
            g_Battle->unk6896 &= ~0x80;
        }
    } else {
        g_Battle->unk6896 += 2;
        if (g_Battle->unk6896 >= 0x20) {
            g_Battle->unk6896 = 0x9C;
        }
    }
}
