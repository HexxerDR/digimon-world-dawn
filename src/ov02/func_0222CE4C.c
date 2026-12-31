#include "types.h"
#include "ov02_a.h"

void func_020597A4(s32 slot);
void func_ov02_0222E108(u8 a);
void func_0222D5AC(u8 a);
void func_0222D690(u8 a, u8 b);
void func_020527D8(Obj28 *obj, s16 x, s16 y);

/* 0x0222CE4C: per-frame update of the six battle units' sprites (slide-in movement, flag handling) */
void func_ov02_0222CE4C(void) {
    s32 i;
    BattleUnit *unit;

    func_020592D4();
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            unit = &g_Ov02State.unit0;
        } else if (i < 6) {
            unit = (BattleUnit *)((u8 *)g_BattleUnits + (i - 1) * 0x220);
        }
        if (unit->flags & 0x20) {
            if (func_02059778(unit->byte1) == 0) {
                func_020597A4(unit->byte1);
            }
            unit->flags &= ~0x20;
        }
        if (unit->flags & 1) {
            if (unit->flags & 2) {
                if (unit->unk1CE != 0) {
                    unit->unk1CE = unit->unk1CE - 1;
                } else {
                    if (unit->unk1CC != 0) {
                        unit->pt[0].x.v += unit->unk218;
                        unit->pt[0].y.v += unit->unk21C;
                        func_02058F3C(unit->byte5, unit->pt[0].x.h.hi, unit->pt[0].y.h.hi);
                        unit->pt[2].x.v += unit->unk218;
                        unit->pt[2].y.v += unit->unk21C;
                        unit->pt[4].x.v += unit->unk218;
                        unit->pt[4].y.v += unit->unk21C;
                        if (unit->byte6 != 0xFF) {
                            unit->pt[5].x.v += unit->unk218;
                            unit->pt[5].y.v += unit->unk21C;
                            func_02058F3C(unit->byte6, unit->pt[5].x.h.hi, unit->pt[5].y.h.hi);
                        }
                        unit->pt[6].x.v += unit->unk218;
                        unit->pt[6].y.v += unit->unk21C;
                        func_02058F3C(unit->byte7, unit->pt[6].x.h.hi, unit->pt[6].y.h.hi);
                        if (i < 6) {
                            unit->pt[8].x.v += unit->unk218;
                            unit->pt[8].y.v += unit->unk21C;
                        }
                        if (i == 0) {
                            unit->pt[1].x.v += unit->unk218;
                            unit->pt[1].y.v += unit->unk21C;
                            unit->pt[3].x.v += unit->unk218;
                            unit->pt[3].y.v += unit->unk21C;
                            unit->pt[7].x.v += unit->unk218;
                            unit->pt[7].y.v += unit->unk21C;
                            func_02058F3C(4, unit->pt[7].x.h.hi - 0x18, unit->pt[7].y.h.hi + 8);
                        }
                        unit->unk1CC = unit->unk1CC - 1;
                        if (unit->unk1CC == 0) {
                            unit->flags &= ~0xA;
                            if (unit->flags & 4) {
                                if (i == 0) {
                                    func_ov02_0222E09C();
                                } else if (i < 6) {
                                    func_ov02_0222E108(i - 1);
                                }
                            }
                        }
                    }
                }
            }
            if (unit->flags & 1) {
                if (i == 0) {
                    if (func_02059778(unit->byte1) == 1 || g_Ov02State.unk1 != 0) {
                        func_0222D5AC(g_Ov02State.unk1);
                    }
                } else if (i < 6) {
                    if (func_02059778(unit->byte1) == 1 || g_Ov02State.unk1 != 0) {
                        func_0222D690(i - 1, g_Ov02State.unk1);
                    }
                }
                if ((unit->flags & 0x10) == 0) {
                    func_02053444(&unit->obj84, unit->pt[2].x.h.hi, unit->pt[2].y.h.hi);
                    if (unit->byte1 <= 5) {
                        func_02053444(&unit->obj128, unit->pt[4].x.h.hi, unit->pt[4].y.h.hi);
                    }
                    if ((unit->flags & 8) == 0) {
                        func_0203D14C(unit->unk8, unit->pt[8].x.v, unit->pt[8].y.v);
                    }
                    if (i == 0 && unit->byte1 <= 5) {
                        func_020527D8(&unit->obj0C[0], unit->pt[1].x.h.hi, unit->pt[1].y.h.hi);
                        func_020527D8(&unit->obj0C[1], unit->pt[3].x.h.hi, unit->pt[3].y.h.hi);
                    }
                    if (i == 0 && (unit->flags & 8) == 0) {
                        func_020527D8(&unit->obj0C[2], unit->pt[7].x.h.hi, unit->pt[7].y.h.hi);
                    }
                } else {
                    unit->flags &= ~0x10;
                }
            }
        }
    }
    g_Ov02State.unk1 = 0;
}
