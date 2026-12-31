#include "types.h"

typedef struct Ov08Ctx {
    u8 pad_000[0x7C];
    s32 f7c;
    s32 f80;
    u8 pad_084[0xBE - 0x84];
    s16 x_be;
    s16 x_c0;
    s16 x_c2;
    u16 timer;
    u8 pad_c6[0xD7 - 0xC6];
    u8 state;
    u8 pad_d8[0xDF - 0xD8];
    u8 idx;
} Ov08Ctx;

extern u8 g_0228BF28[];
extern u8 g_02296C48[];
extern u8 g_02296BE8[];
extern u8 g_02296CA8[] __attribute__((aligned(4)));

void sub_022867E4(Ov08Ctx *, s32);
void sub_020CC730(void);
void sub_020CC4C8(void *, s32);
void sub_022857B4(Ov08Ctx *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void *sub_0203D714(void *, s32);
void sub_022859F4(Ov08Ctx *, s32, s32, s32, s32, s32, s32, void *);
void sub_0228745C(s32, s32, s32);
void sub_02287528(s32, s32, s32);
void sub_020CC7E0(u16, s32);
void sub_020CC7B4(u16, u16);
void sub_020603A0(void);
void sub_020CC1C4(s32);
void sub_0204BFA4(s32);
s32 sub_02080ABC(void);
s32 sub_02080AEC(void);
void sub_020CC81C(u16, s16, s16);
s32 sub_02055D70(void *, s32);
void sub_0228597C(Ov08Ctx *, s32);
void sub_020CC214(s32);
void sub_020604E8(void);
void sub_0202C1EC(void *, s32, s32, s32, s32);
s32 sub_0202CBC4(void);
void sub_0202CB34(void);

s32 func_ov08_02287BA8(Ov08Ctx *c)
{
    s32 ret = 0;
    u8 key;
    s32 r;
    u8 low;

    if (c->state == 0) {
        sub_022867E4(c, 1);
        sub_020CC730();
        sub_020CC4C8(g_02296C48, 6);
        c->timer = 0x20;
        sub_022857B4(c, 0, 2, 0x6D, 0, 0, 0, 0, 0x20, 6, 0, 5);
        sub_022857B4(c, 1, 1, 0x64, 0, 0, 0, 0, 0x20, 6, 0x34, 5);
        sub_022859F4(c, 1, 2, 1, 0x1A, 0, 0x80, sub_0203D714(g_0228BF28, 1));
        sub_022857B4(c, 0, 0, 0x64, 0, 0x11, 0, 0, 0x20, 6, 0x34, 7);
        sub_022859F4(c, 0, 2, 1, 0x1A, 0, 0x80, sub_0203D714(g_0228BF28, 0));
        c->f7c = -1;
        c->f80 = -1;
        sub_0228745C(0, 2, 0);
        sub_0228745C(1, 2, 0);
        c->x_be = -256;
        c->x_c0 = -272;
        c->x_c2 = -288;
        sub_020CC7E0(1, 1);
        sub_020CC7E0(2, 1);
        sub_020CC7E0(3, 1);
        sub_020CC7B4(1, 1);
        sub_020CC7E0(4, 1);
        sub_020CC7E0(5, 1);
        c->state = 1;
    } else if (c->state == 1) {
        if (c->timer == 0x1F) {
            sub_020603A0();
            sub_020CC1C4(0x10);
        }
        if (c->timer != 0) {
            c->timer--;
            return 0;
        }
        c->idx = 0;
        c->state = 2;
    } else if (c->state == 2) {
        r = sub_02055D70(g_02296BE8, 5);
        key = 0xFF;
        if ((r >> 8) != 0xFF) {
            key = r >> 8;
            if (key <= 2) {
                c->idx = key;
                key = 4;
            }
        } else {
            low = r & 0xFF;
            if (low != 0xFF) {
                key = low;
                if (low <= 2) {
                    if (c->idx != low) {
                        sub_0204BFA4(0);
                    }
                    c->idx = key;
                }
                key = 0xFE;
            } else if (sub_02080ABC() & 1) {
                key = 4;
            } else if (sub_02080ABC() & 2) {
                key = 3;
            }
        }
        if (c->x_be < 0) {
            c->x_be += 8;
        }
        if (c->x_c0 < 0) {
            c->x_c0 += 8;
        }
        if (c->x_c2 < 0) {
            c->x_c2 += 8;
        }
        sub_020CC81C(1, (s16)(c->x_be + 0x80), 0x38);
        sub_020CC81C(2, (s16)(c->x_c0 + 0x80), 0x58);
        sub_020CC81C(3, (s16)(c->x_c2 + 0x80), 0x78);

        if (c->x_be + c->x_c0 + c->x_c2 == 0) {
            if (key == 4) {
                sub_0204BFA4(1);
                c->state = 3;
            } else if (key == 3) {
                c->state = 0xA;
                c->timer = 0;
                sub_0204BFA4(3);
            } else {
                if (sub_02080AEC() & 0x40) {
                    if (c->idx == 0) {
                        c->idx = 3;
                    }
                    c->idx--;
                    sub_022859F4(c, 1, 2, 1, 0x1A, 0, 0x80, sub_0203D714(g_0228BF28, c->idx + 1));
                    sub_0204BFA4(0);
                } else if (sub_02080AEC() & 0x80) {
                    c->idx++;
                    if (c->idx == 3) {
                        c->idx = 0;
                    }
                    sub_022859F4(c, 1, 2, 1, 0x1A, 0, 0x80, sub_0203D714(g_0228BF28, c->idx + 1));
                    sub_0204BFA4(0);
                }
            }
        }

        if ((sub_02080AEC() & 0x40) || (sub_02080AEC() & 0x80) || key == 0xFE) {
            if (c->idx == 0) {
                sub_020CC7B4(1, 1);
                sub_020CC7B4(2, 2);
                sub_020CC7B4(3, 4);
            } else if (c->idx == 1) {
                sub_020CC7B4(1, 0);
                sub_020CC7B4(2, 3);
                sub_020CC7B4(3, 4);
            } else if (c->idx == 2) {
                sub_020CC7B4(1, 0);
                sub_020CC7B4(2, 2);
                sub_020CC7B4(3, 5);
            }
        }
        if (key == 0xFE && c->idx != 0xFF) {
            sub_022859F4(c, 1, 2, 1, 0x1A, 0, 0x80, sub_0203D714(g_0228BF28, c->idx + 1));
        }
    } else if (c->state == 3) {
        sub_020CC7E0(4, 0);
        sub_020CC7E0(5, 0);
        c->timer = 0;
        c->state = 4;
    } else if (c->state == 4) {
        c->timer++;
        if (c->timer > 1) {
            c->x_be += 8;
        }
        if (c->timer > 3) {
            c->x_c0 += 8;
        }
        if (c->timer > 5) {
            c->x_c2 += 8;
        }
        sub_020CC81C(1, (s16)(c->x_be + 0x80), 0x38);
        sub_020CC81C(2, (s16)(c->x_c0 + 0x80), 0x58);
        sub_020CC81C(3, (s16)(c->x_c2 + 0x80), 0x78);
        if (c->x_c2 > 0x100) {
            sub_02287528(0, 2, 0);
            sub_02287528(1, 2, 0);
            c->state = 5;
            c->timer = 0x20;
        }
    } else if (c->state == 5) {
        c->state = 6;
    } else if (c->state == 6) {
        if (c->timer != 0) {
            c->timer--;
            return ret;
        }
        sub_020CC214(c->timer);
        sub_0228597C(c, 0);
        sub_0228597C(c, 1);
        sub_0228597C(c, 2);
        sub_020CC7E0(1, 0);
        sub_020CC7E0(2, 0);
        sub_020CC7E0(3, 0);
        c->state = 7;
    } else if (c->state == 7) {
        sub_020604E8();
        sub_020CC730();
        sub_022867E4(c, 0);
        if (c->idx == 0xFF) {
            ret = 0xFF;
        } else if (c->idx == 0) {
            ret = 1;
        } else if (c->idx == 1) {
            ret = 2;
        } else if (c->idx == 2) {
            sub_020CC730();
            sub_020CC4C8(g_02296CA8, 0xB);
            ret = 3;
        }
    } else if (c->state == 0xA) {
        sub_020CC7E0(4, 0);
        sub_020CC7E0(5, 0);
        sub_0202C1EC(sub_0203D714(g_0228BF28, 0x1F), 1, 0xE, 5, 0);
        c->state = 0xB;
    } else if (c->state == 0xB) {
        r = sub_0202CBC4();
        if (r != -1) {
            if (r == 0x270F || r == 1) {
                c->state = 2;
                c->timer = 0;
                sub_020CC7E0(4, 1);
                sub_020CC7E0(5, 1);
            } else {
                c->state = 3;
                c->timer = 0;
                c->idx = 0xFF;
            }
            sub_0202CB34();
        }
    }

    return ret;
}

