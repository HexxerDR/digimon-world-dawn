#include "types.h"
#include "ov02_a.h"

extern Fx32 data_0218A870[4];

u32 func_02080AAC(void);
s32 func_0208113C(void);
u32 func_0208118C(void);
u32 func_0208119C(void);
void func_ov02_022516DC(Fx32 x, Fx32 y);

/* 0x0222B6C0: per-frame scroll / cursor-drag update of the battle camera */
void func_ov02_0222B6C0(void) {
    Battle *battle;
    Fx32 sumX;
    Fx32 sumY;
    Fx32 outX;
    Fx32 outY;
    u32 tx;
    u32 ty;
    s32 vx;
    s32 vy;
    u8 dir;

    battle = g_Battle;
    switch (battle->unk485E) {
    case 0:
        dir = battle->unk485F;
        if (dir == 1 && battle->unk4860 <= data_0218A870[0].h.hi) {
            battle->unk485F = 0;
        } else if (dir == 0 && data_0218A870[0].h.hi <= 0) {
            battle->unk485F = 1;
        }
        g_Battle->unk4864.v = (g_Battle->unk485F == 1) ? 0x8000 : -0x8000;
        break;
    case 1:
        battle->unk4868.v = 0;
        g_Battle->unk4864.v = g_Battle->unk4868.v;
        if (func_0208113C() == 0) {
            tx = 0xFFFF;
            ty = tx;
        } else {
            tx = func_0208118C();
            ty = func_0208119C();
        }
        if (tx < 0x78 || (func_02080AAC() & 0x20) != 0) {
            g_Battle->unk4864.h.hi = -2;
        } else if ((tx != 0xFFFF && tx >= 0x88) || (func_02080AAC() & 0x10) != 0) {
            g_Battle->unk4864.h.hi = 2;
        }
        if (ty < 0x5A || (func_02080AAC() & 0x40) != 0) {
            g_Battle->unk4868.h.hi = -2;
        } else if ((ty != 0xFFFF && ty >= 0x66) || (func_02080AAC() & 0x80) != 0) {
            g_Battle->unk4868.h.hi = 2;
        }
        break;
    case 2:
        if (battle->unk486C == 0) {
            battle->unk4868.v = 0;
            g_Battle->unk4864.v = g_Battle->unk4868.v;
            g_Battle->unk485E = 3;
        } else {
            battle->unk486C--;
        }
        break;
    case 3:
        battle->unk4868.v = 0;
        g_Battle->unk4864.v = g_Battle->unk4868.v;
        break;
    }
    battle = g_Battle;
    vx = battle->unk4864.v;
    vy = battle->unk4868.v;
    sumX.v = data_0218A870[0].v + vx;
    sumY.v = data_0218A870[2].v + vy;
    if (sumX.h.hi < 0 || battle->unk4860 < sumX.h.hi) {
        outX.v = 0;
    } else {
        outX.v = vx;
    }
    if (sumY.h.hi < 0 || battle->unk4862 < sumY.h.hi) {
        outY.v = 0;
    } else {
        outY.v = vy;
    }
    func_ov02_022516DC(outX, outY);
    if (g_Battle->unk486E == 1) {
        func_0204B62C(0, data_0218A870[0].h.hi - outX.h.hi, data_0218A870[2].h.hi - outY.h.hi);
    }
    battle = g_Battle;
    if (battle->unk486F == 0) {
        battle->unk4870.v += 0x4000;
        func_0204B64C(0, 0, g_Battle->unk4870.h.hi);
        g_Battle->unk4874.v += 0x10000;
        func_0204B64C(1, g_Battle->unk4874.h.hi, 0);
        return;
    }
    if (battle->unk486F != 1) {
        return;
    }
    func_0204B64C(0, 0, 0);
    func_0204B64C(1, 0, 0);
}
