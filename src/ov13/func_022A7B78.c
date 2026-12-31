#include "types.h"

typedef struct {
    s32 w0;
    u16 h4;
    u16 h6;
    u32 w8;
} Ent022A7B78;

typedef struct {
    u8 pad0[0x62];
    u16 h62;
    u8 pad64[0x90 - 0x64];
    u8 b90;
    u8 b91;
    u8 pad92[0xa4 - 0x92];
    u8 ba4;
    u8 ba5;
    u8 ba6;
    u8 ba7;
} Obj022A7B78;

extern u8 data_022AB280[];
extern u8 data_022AB330[];
extern Ent022A7B78 data_022ABE54[] __attribute__((aligned(4)));
extern Ent022A7B78 data_022AB9CC[] __attribute__((aligned(4)));
extern u8 data_022AA55C[];

u32 sub_02080aec(void);
u32 sub_02080abc(void);
void sub_020cc7e0(u16, s32);
void sub_020cc7b4(u16, u16);
s32 sub_02055d70(void *, s32);
void sub_022a5a24(Obj022A7B78 *, s32);
void sub_022a7084(Obj022A7B78 *, u16, s32);
void sub_022a718c(Obj022A7B78 *, s32);
void sub_0204bfa4(s32);
void sub_022a74dc(Obj022A7B78 *, s32, s32);
void sub_022a72ac(Obj022A7B78 *, s32);
void sub_022a73c4(Obj022A7B78 *, s32);
void sub_022a7778(Obj022A7B78 *, s32);
void sub_022a5ea4(Obj022A7B78 *);
void sub_020cc81c(u16, s16, s16);
u32 sub_0208119c(void);
s32 sub_0203d714(u8 *, s32);
void sub_0202d068(s32, s32, s32, s32, s32, s32, s32);
s32 sub_0202de1c(void);
s32 sub_0202cb34(void);
void sub_0205f0fc(u32);
void sub_0205f0ac(u32);

s32 func_ov13_022A7B78(Obj022A7B78 *p)
{
    u8 hit;
    u32 rep;
    u32 trg;
    u8 row;
    u8 sel;
    u8 top;
    s32 v;
    s32 lim;
    u32 y;
    u16 dy;
    s32 i;
    s32 a;
    s32 b;
    s32 c;
    Ent022A7B78 ta;
    Ent022A7B78 tb;

    rep = sub_02080aec();
    trg = sub_02080abc();
    row = p->b90;
    sel = p->b91;
    top = p->ba6;

    switch (p->h62) {
    case 0:
        sub_020cc7e0(6, 0);
        sub_020cc7e0(5, 1);
        v = sub_02055d70(data_022AB280, 7);
        hit = 0xff;
        if ((v >> 8) != 0xff) {
            hit = v >> 8;
            if (hit < p->ba4) {
                p->b90 = hit;
                hit = 5;
                sub_020cc7b4(5, 1);
            }
        } else if ((v & 0xff) != 0xff) {
            hit = v & 0xff;
            if (hit < p->ba4) {
                p->b90 = hit;
                hit = 0xfe;
            }
            if (hit == 5) {
                hit = 0xff;
            }
            if (hit == 6) {
                hit = 0xff;
            }
        } else if (sub_02080abc() & 1) {
            hit = 5;
        } else if (sub_02080abc() & 2) {
            hit = 6;
        }

        if (hit == 5) {
            if (p->b90 < p->ba4) {
                sub_020cc7b4(0, 1);
                sub_020cc7b4(1, 3);
                sub_020cc7e0(2, 1);
                sub_020cc7e0(3, 1);
                sub_020cc7b4(2, 0);
                sub_020cc7b4(3, 2);
                sub_022a5a24(p, 3);
                sub_022a7084(p, data_022ABE54[p->b91 + p->ba6].h4, 1);
                sub_022a718c(p, 1);
                sub_020cc7e0(5, 0);
                sub_020cc7e0(6, 1);
                sub_0204bfa4(1);
                p->h62 = 1;
            } else if (p->b90 == p->ba4) {
                p->h62 = 3;
                return 0;
            }
        } else if (hit == 6) {
            p->h62 = 3;
            return 0;
        } else if (rep & 0x40) {
            if (--p->b90 == 0xff) {
                if (trg & 0x40) {
                    p->b90 = p->ba4;
                } else {
                    p->b90 = 0;
                }
            }
        } else if (rep & 0x80) {
            p->b90++;
            if (p->b90 > p->ba4) {
                if (trg & 0x80) {
                    p->b90 = 0;
                } else {
                    p->b90 = p->ba4;
                }
            }
        }

        if (p->b90 != row || p->b91 != sel || p->ba6 != top) {
            sub_0204bfa4(0);
            if (p->b90 < p->ba4) {
                sub_022a7084(p, data_022ABE54[p->b91 + p->ba6].h4, 0);
                sub_022a74dc(p, data_022AB9CC[p->b90].h4, 0);
            } else {
                sub_022a72ac(p, 0);
            }
        }
        if (p->b90 < p->ba4) {
            sub_020cc7e0(0, 1);
            sub_020cc7e0(1, 1);
            sub_020cc7b4(5, 0);
            sub_020cc81c(0, 0x10, p->b90 * 0x10 + 0x30);
            sub_020cc81c(1, 0x70, p->b90 * 0x10 + 0x30);
        } else {
            sub_020cc7e0(0, 0);
            sub_020cc7e0(1, 0);
            sub_020cc7b4(5, 1);
        }
        break;

    case 1:
        v = sub_02055d70(data_022AB330, 9);
        hit = 0xff;
        lim = p->ba5 > 6 ? 6 : p->ba5;
        if ((v >> 8) != 0xff) {
            hit = v >> 8;
            if (hit < lim) {
                p->b91 = hit;
                hit = 6;
            }
        } else if ((v & 0xff) != 0xff) {
            hit = v & 0xff;
            if (hit < lim) {
                if (p->b91 != hit) {
                    sub_0204bfa4(0);
                }
                p->b91 = hit;
                hit = 0xfe;
            }
            if (hit == 8 && p->ba7 != 0) {
                y = sub_0208119c();
                if (y >= 0x30 && y <= 0x94) {
                    dy = y - 0x30;
                    p->ba6 = dy / (100 / (p->ba7 + 1));
                    if (p->ba6 > p->ba7) {
                        p->ba6 = p->ba7;
                    }
                }
                hit = 0xfe;
            }
            if (hit == 6) {
                hit = 0;
            }
            if (hit == 7) {
                hit = 0;
            }
        } else if (sub_02080abc() & 1) {
            hit = 6;
        } else if (sub_02080abc() & 2) {
            hit = 7;
        }

        if (hit == 6) {
            p->h62 = 2;
            sub_0204bfa4(1);
        } else if (hit == 7) {
            sub_020cc7e0(2, 0);
            sub_020cc7e0(3, 0);
            sub_020cc7b4(0, 0);
            sub_020cc7b4(1, 2);
            p->h62 = 0;
            sub_022a72ac(p, 1);
            sub_022a73c4(p, 1);
            sub_022a74dc(p, data_022AB9CC[p->b90].h4, 0);
            sub_022a5a24(p, 2);
            sub_0204bfa4(3);
            return 0;
        } else if ((rep & 0x40) && hit == 0xff) {
            sub_0204bfa4(0);
            if (p->b91 == 0) {
                if (p->ba6 == 0) {
                    if (trg & 0x40) {
                        p->b91 = 5;
                        p->ba6 = p->ba7;
                    }
                } else {
                    p->ba6--;
                    p->b91 = 0;
                }
            } else {
                p->b91--;
            }
        } else if ((rep & 0x80) && hit == 0xff) {
            sub_0204bfa4(0);
            if (p->b91 >= 5) {
                if (p->ba6 >= p->ba7) {
                    if (trg & 0x80) {
                        p->b91 = 0;
                        p->ba6 = 0;
                    }
                } else {
                    p->b91 = 5;
                    p->ba6++;
                }
            } else {
                p->b91++;
            }
        } else if ((rep & 0x20) && hit == 0xff) {
            if (p->ba6 != 0 || p->b91 != 0) {
                sub_0204bfa4(0);
            }
            if (p->ba6 > 6) {
                p->ba6 -= 6;
            } else {
                p->ba6 = 0;
                p->b91 = 0;
            }
        } else if ((rep & 0x10) && hit == 0xff) {
            if (p->ba6 != p->ba7 || p->b91 != 5) {
                sub_0204bfa4(0);
            }
            if (p->ba6 <= p->ba7 - 6) {
                p->ba6 += 6;
            } else {
                p->ba6 = p->ba7;
                p->b91 = 5;
            }
        }

        if ((rep & 0x40) || (rep & 0x80) || (rep & 0x20) || (rep & 0x10) || hit == 0xfe) {
            sub_022a74dc(p, data_022ABE54[p->b91 + p->ba6].h4, 1);
            sub_022a7778(p, 1);
        }
        sub_020cc81c(2, 0x88, p->b91 * 0x10 + 0x30);
        sub_020cc81c(3, 0xe8, p->b91 * 0x10 + 0x30);
        break;

    case 2:
        ta = data_022AB9CC[row];
        tb = data_022ABE54[p->b91 + p->ba6];
        data_022AB9CC[p->b90] = tb;
        data_022ABE54[p->b91 + p->ba6] = ta;
        sub_022a72ac(p, 1);
        sub_022a73c4(p, 1);
        sub_022a7778(p, 0);
        sub_022a74dc(p, data_022AB9CC[p->b90].h4, 0);
        sub_022a5a24(p, 2);
        sub_020cc7e0(0, 1);
        sub_020cc7e0(1, 1);
        sub_020cc7e0(2, 0);
        sub_020cc7e0(3, 0);
        sub_020cc7b4(0, 0);
        sub_020cc7b4(1, 2);
        p->h62 = 0;
        break;

    case 3:
        sub_022a5ea4(p);
        sub_020cc7b4(5, 1);
        sub_020cc7e0(0, 0);
        sub_020cc7e0(1, 0);
        a = sub_0203d714(data_022AA55C, 0x10);
        b = sub_0203d714(data_022AA55C, 0x17);
        c = sub_0203d714(data_022AA55C, 0x18);
        sub_0202d068(3, a, b, c, 0xb, 0xc, 0xf);
        p->h62 = 4;
        break;

    case 4:
        v = sub_0202de1c();
        if (v == -1) {
            break;
        }
        sub_0202cb34();
        switch (v) {
        case 0:
            for (i = 0; i < 5; i++) {
                sub_0205f0fc(data_022AB9CC[i].w0);
            }
            for (i = 0; i < 0x63; i++) {
                if (data_022ABE54[i].w0 == -2) {
                    sub_0205f0ac(data_022ABE54[i].h4);
                }
            }
            return 1;
        case 1:
            p->h62 = 0;
            sub_022a5a24(p, 2);
            break;
        }
        break;
    }
    return 0;
}
