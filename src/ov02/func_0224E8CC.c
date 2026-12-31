#include "types.h"
#include "ov02_b.h"

extern u8 data_ov02_0225538C;
extern u8 data_ov02_02255396;
extern u8 data_ov02_022554DC;
s32 func_0202BF7C(u16 a);
s32 func_ov02_0224E8B8(BattleTaskWork *w);
void func_ov02_0224F038(void);
void func_ov02_0224ED4C(BattleTaskWork *w);
void func_ov02_0224EF10(u8 a);
void func_ov02_0224F2C4(BattleTaskWork *w);
void func_02032F4C(s32 *a);
void func_0205A238(s8 a, s32 b, s16 c, s16 d);
void func_02059914(s8 a);
void func_02059940(s8 a, s16 x, s32 y);
void func_0205A1D4(s8 a, s32 b);

void func_ov02_0224E8CC(BattleTaskWork *w) {
    s32 sel;
    s32 i;
    u8 prev;
    u8 cnt;
    s32 slot;
    s32 x;
    PartyDigimon *pd;
    s32 y;
    u8 ok;

    if (data_ov02_0225538C != 0) {
        data_ov02_0225538C--;
    }
    if (w->substate != 0) {
        goto end;
    }
    prev = w->cursor;
    sel = 0;
    if ((func_02055D70(&data_ov02_02255396, 1) >> 8) != 0xFF) {
        sel = 1;
    }
    if (func_02080ABC() & 1) {
        data_ov02_0225538C = 0;
        sel = 1;
    } else if (func_02080ABC() & 2) {
        data_ov02_0225538C = 0;
        sel = 2;
    } else if ((func_02080ABC() & 0x400) || func_0202BF7C(2) != 0) {
        sel = 3;
    } else {
        u8 c = func_02055D70(&data_ov02_022554DC, 8);
        if (c != 0xFF) {
            w->cursor = c;
        }
        if (func_02080ABC() & 0x40) {
            if (w->cursor >= 5) {
                w->cursor -= 3;
            }
        }
        if (func_02080ABC() & 0x80) {
            if (w->cursor <= 2) {
                w->cursor = 5;
            } else if (w->cursor < 5) {
                w->cursor += 3;
            }
        }
        if ((func_02080ABC() & 0x20) && w->cursor != 0) {
            if (w->cursor == 5) {
                w->cursor = 1;
            } else {
                w->cursor--;
            }
        }
        if ((func_02080ABC() & 0x10) && w->cursor != 4 && w->cursor != 7) {
            w->cursor++;
        }
    }
    if (sel == 1 && func_ov02_0224E8B8(w) == 1) {
        func_0204BFA4(1);
        func_ov02_0224F038();
        func_02032F4C(&w->unk48[0]);
        func_ov02_0224ED4C(w);
        func_0202C1A8(0xB4, 0, -1, 0xE, 0xF, 6);
        w->state = 3;
        w->substate = 0;
    } else if (sel == 2 && func_ov02_0224E8B8(w) == 1) {
    } else if (sel == 3 && func_ov02_0224E8B8(w) == 1) {
        if (data_ov02_0225538C != 0) {
            goto end;
        }
        data_ov02_0225538C = 0x14;
        func_0204BFA4(1);
        if (w->unk46 == 0) {
            if (w->unk48[w->cursor] != 0) {
                w->unk46 = 1;
                w->unk45 = w->cursor;
                w->fade = 0;
            }
        } else {
            ok = 0;
            slot = w->unk48[w->cursor];
            if (slot == 0) {
                if (w->cursor < 5) {
                    cnt = 0;
                    for (i = 0; i < 5; i++) {
                        if (w->unk48[i] != 0) {
                            cnt++;
                        }
                    }
                    if (w->unk45 < 5 || cnt < 3) {
                        w->unk48[w->cursor] = w->unk48[w->unk45];
                        w->unk48[w->unk45] = 0;
                        ok = 1;
                    }
                }
            } else if (w->unk45 < 5 || (w->unk45 >= 5 && w->cursor < 5)) {
                w->unk48[w->cursor] = w->unk48[w->unk45];
                w->unk48[w->unk45] = slot;
                if (w->cursor != w->unk45) {
                    ok = 1;
                } else {
                    w->unk46 = 0;
                }
            }
            if (ok == 1) {
                cnt = 0;
                for (i = 0, y = 0, x = 8; i < 10; i++, x += 0x30, y += 0x30) {
                    if (w->unk48[i] != 0) {
                        pd = GetPartyDigimon(w->unk48[i]);
                        func_02059E38((s8)cnt);
                        func_0205A238(cnt, pd->unk0, pd->maxHp, pd->maxMp);
                        func_02059914(cnt);
                        if (i < 5) {
                            func_02059940(cnt, x, 0x60);
                        } else {
                            func_02059940(cnt, y - 0x88, 0x90);
                        }
                        func_0205A1D4(cnt, 2);
                        cnt++;
                    }
                }
                w->unk46 = 0;
            }
        }
    } else if (prev != w->cursor) {
        func_0204BFA4(0);
        func_ov02_0224F038();
        func_ov02_0224EF10(w->cursor);
    }
    if (w->unk3C == 0) {
        if (w->unk48[w->cursor] == 0) {
            func_ov02_0224F264(w);
        } else {
            pd = GetPartyDigimon(w->unk48[w->cursor]);
            if (pd == NULL) {
                func_ov02_0224F264(w);
            } else if (w->unk40 != pd->unk4) {
                w->unk3C = 1;
            }
        }
    }
end:
    func_ov02_0224F2C4(w);
}
