#include "types.h"
#include "nitro_hwreg.h"

typedef struct Ov2EC4 {
    u8 pad0[0x1c];
    s32 state;
    s32 f20;
    s32 f24;
    s32 f28;
    u8 pad2c[0x18];
    s32 f44;
    s8 f48;
    u8 f49;
    u8 pad4a[0x30];
    u16 f7a;
    u8 pad7c[4];
    s32 f80;
} Ov2EC4;

typedef struct Cfg2EC4 {
    s16 c1c;
    u8 p1e[2];
    s32 c20;
    s32 c24;
    s8 c28;
    u8 p29[3];
    s32 c2c;
    s32 c30;
    s32 c34;
    s32 c38;
    s16 c3c;
    s16 c3e;
    s16 c40;
    u16 c42;
    u16 c44;
    u8 p46[2];
    s32 c48;
} Cfg2EC4;

typedef struct Frame2EC4 {
    s32 out[7];
    Cfg2EC4 cfg;
} Frame2EC4;

extern u8 g_021357c8[];
extern u8 g_021393dc[];
extern u8 g_02135a50[];
extern s32 g_02298a58;

void *sub_0208245c(void);
s32 *sub_020cd158(s32);
s32 sub_020cd588(s32);
void sub_0228c7e8(s32, s32, s32);
void sub_02286c6c(void *);
s32 sub_0204ece4(s32, s32, s32);
s8 sub_0204f510(void *);
s32 sub_020cd308(s32);
void sub_020518c0(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void sub_02287464(void *);
void sub_02287574(void *);
void sub_02049bc8(u8);
void sub_0207c034(s32, s32, s32);
void sub_0204f99c(u8);
void sub_0204f4a4(void);
void sub_0228cebc(void);
void sub_0228ce1c(void);
void sub_0228c860(void);
void sub_02286d28(void *);
s32 sub_0228c88c(void);
void sub_020823e8(s32);
void sub_0228ce64(void *, void *);
void sub_0228cda8(void *, void *, s32);
void sub_020cc960(s32, s32, s32);
s32 sub_020ccba0(s32);
void sub_0228cb04(void);
void sub_0203e548(void);
void sub_020cca80(s32, s32, s32);
s32 sub_0202eafc(s16);
s32 sub_02287498(void *);
void sub_0202ea00(s32);
void sub_02287620(void *);

void func_ov06_02286EC4(void)
{
    Cfg2EC4 cfg;
    Ov2EC4 *p;
    s32 r5;

    p = (Ov2EC4 *)sub_0208245c();
    switch (p->state) {
    case 0:
        p->f44 = -1;
        if (p->f20 >= 0) {
            sub_0228c7e8(sub_020cd588((s32)sub_020cd158(p->f20)), 0, 0);
        }
        sub_02286c6c(p);
        p->f48 = (s8)sub_0204ece4(0x91, -1, 8);

        cfg.c1c = 0xc;
        cfg.c20 = 0;
        cfg.c24 = 0;
        cfg.c28 = p->f48;
        if (p->f20 < 0) {
            r5 = 0x20;
        } else {
            r5 = 0;
        }
        r5 = (s16)r5;
        cfg.c2c = r5;
        cfg.c30 = 0;
        cfg.c34 = 0x20;
        cfg.c38 = 0x18;
        cfg.c3c = 0;
        cfg.c3e = 0;
        cfg.c40 = 0x14;
        cfg.c42 = 0xffff;
        cfg.c44 = 0xffff;
        cfg.c48 = 0;
        p->f49 = sub_0204f510(&cfg);

        if (p->f20 >= 0) {
            sub_020518c0(p->f49, 0x15, 0x15, 9, 2, sub_020cd308((s32)sub_020cd158(p->f20)), 0, 0, 3, 2, 4);
        }

        if (*(u32 *)(g_021357c8 + 0x250) > p->f7a) {
            *(u32 *)(g_021357c8 + 0x250) = p->f7a;
            sub_0207c034(p->f44, 1, -1);
        }
        sub_02287464(p);
        sub_02287574(p);
        reg_GX_DISPCNT = reg_GX_DISPCNT & ~0x1f00;
        sub_02049bc8(0);
        p->state = 5;
        return;

    case 5:
        if (p->f20 >= 0) {
            sub_0228ce64((u8 *)sub_020cd158(p->f20) + 0x30, g_021393dc);
            sub_0228cda8((u8 *)sub_020cd158(p->f20) + 0x50, g_02135a50, 1);
        }
        sub_020cc960(1, 0, 4);
        sub_02049bc8(0x1f);
        p->state = 0xa;
        return;

    case 0xa:
        if (sub_020ccba0(1) == 1) {
            return;
        }
        if (sub_020ccba0(0) == 1) {
            return;
        }
        sub_0228cb04();
        sub_0203e548();
        p->state = 0x14;
        return;

    case 0x14:
        if (p->f24 == 1) {
            sub_020cca80(1, 0, 4);
            p->state = 0x2328;
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_0202eafc(0xbbd) != 0) {
            return;
        }
        if (sub_0202eafc(0xbbc) != 0) {
            return;
        }
        if (sub_0202eafc(0xc3d) != 0) {
            return;
        }
        if (p->f80 == 1) {
            if (p->f28 > 0 && p->f20 >= 0) {
                sub_0228cda8((u8 *)sub_020cd158(p->f20) + 0x50, g_02135a50, 1);
                sub_0228cb04();
                sub_02286c6c(p);
            }
            p->f80 = 0;
        }
        if (p->f28 <= 0) {
            return;
        }
        if (sub_02287498(p) == 1) {
            sub_0207c034(p->f44, 1, -1);
            sub_0202ea00(0xbbc);
            return;
        }
        sub_02287620(p);
        return;

    case 0x2328:
        if (sub_020ccba0(1) == 1) {
            return;
        }
        if (p->f20 >= 0) {
            sub_0228cebc();
            sub_0228ce1c();
            sub_0228c860();
        }
        sub_02286d28(p);
        if (p->f49 != 0xff) {
            sub_0204f99c(p->f49);
            p->f49 = 0xff;
        }
        if (p->f48 >= 0) {
            sub_0204f4a4();
            p->f48 = -1;
        }
        p->state = 0x2332;
        /* fall through */

    case 0x2332:
        if (sub_0228c88c() == 0) {
            return;
        }
        sub_020823e8(g_02298a58);
        p->state = 0x270f;
        return;

    default:
        return;
    }
}
