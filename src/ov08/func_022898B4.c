#include "types.h"
#include "nitro_hwreg.h"

typedef struct {
    u8 b[16];
} Text022898B4;

typedef struct {
    Text022898B4 text;
    s16 end;            /* -1 */
} Name022898B4;

typedef struct {
    s32 w0;
    s32 species;        /* 0x004 */
    Name022898B4 name;  /* 0x008 */
    u8 pad1a[0x5c];
    s16 h76;            /* 0x076 */
    u8 pad78[0x24];
    s32 w9c;            /* 0x09c */
    u8 padA0[0xc4];
} Mon022898B4;              /* 0x164 */

typedef struct {
    u8 pad0[0x7c];
    s32 monA;           /* 0x7c */
    s32 monB;           /* 0x80 */
    u8 pad84[0x40];
    u16 timer;          /* 0xc4 */
    u8 padC6[0x11];
    u8 state;           /* 0xd7 */
    u8 padD8[0xc];
    u8 flags;           /* 0xe4 */
    u8 padE5;
    u8 sameSpecies;     /* 0xe6 */
} S022898B4;

typedef struct {
    u8 pad0[3];
    u8 b3;
    u8 pad4[0xc];
    s32 w10;
    u8 pad14[0xc];
    s32 w20;
    u8 pad24[0xc];
    float f30;
    u8 pad34[0x28];
    s32 msgA;           /* 0x5c */
    s32 msgB;           /* 0x60 */
    u8 pad64[0x48];
    s32 species;        /* 0xac */
} G022898B4;

typedef struct {
    u8 pad0[0x288];
    Mon022898B4 mons[3];    /* 0x288 */
} Save022898B4;          /* the save block; 0x7b2c bytes in all */

extern float g_02296BBC;
extern G022898B4 g_02296D70;
extern Mon022898B4 g_02296E18;
extern Save022898B4 g_021357C8;

extern void sub_022869d0(S022898B4 *o, s32 flag);
extern void sub_0228ba68(void);
extern void sub_02079ff0(void);
extern void sub_0207a014(s32 a, s32 b);
extern void sub_02285fd4(void);
extern void sub_0228745c(s32 a, s32 b, s32 c);
extern void sub_022857b4(S022898B4 *o, s32 flag, s32 i, s32 d, s32 e, s32 f, s32 g, s32 h, s32 j, s32 k, s32 m, s32 n);
extern void sub_0204becc(s32 a);
extern s32 sub_02030714(s32 species);
extern void sub_020747b4(s16 a, s32 b, s32 c, s32 d);
extern s32 sub_022875f4(s32 a, s32 b);
extern s32 sub_0207a04c(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void sub_0204bfa4(s32 a);
extern s32 sub_02286034(s32 a, s32 b);
extern void sub_02286010(void);
extern s32 sub_0207a274(s32 a);
extern void sub_02287528(s32 a, s32 b, s32 c);
extern u32 *sub_0205f204(s32 a, s32 b);
extern void sub_0228597c(S022898B4 *o, s32 i);
extern void sub_02286644(void);
extern void sub_0228667c(S022898B4 *o, Mon022898B4 *m);
extern void sub_02049e24(s32 a, s32 b, s32 c, s32 d);
extern void sub_02285ff8(void);
extern void sub_02286650(void);
extern void sub_020748c8(void);
extern void sub_0201a0e8(void *dst, const void *src, u32 n);
extern void sub_02030d14(s32 a);
extern s32 sub_02055810(Mon022898B4 *m, s32 b);
extern void sub_020330b8(s32 species);
extern void sub_0207a03c(void);

s32 func_ov08_022898B4(S022898B4 *o)
{
    if (o->state == 0) {
        o->state = 1;
        reg_GX_POWCNT &= ~0x8000;
        sub_022869d0(o, 1);
        sub_0228ba68();
        sub_02079ff0();
        sub_0207a014(-1, 0);
        g_02296BBC = 6.0f;
        g_02296D70.f30 = -90.0f;
        g_02296D70.w20 = 0;
        sub_02285fd4();
        sub_0228745c(0, 2, 0);
        sub_0228745c(1, 2, 0);
        sub_022857b4(o, 1, 2, 0x6d, 0, 0, 0, 0, 0x20, 6, 0, 5);
    } else if (o->state == 1) {
        s32 bgm;

        sub_0204becc(0x1f);
        switch (sub_02030714(g_02296D70.species)) {
        case 0:
            bgm = 4;
            break;
        case 1:
            bgm = 0;
            break;
        case 2:
            bgm = 1;
            break;
        case 3:
        case 5:
            bgm = 2;
            break;
        case 4:
            bgm = 3;
            break;
        }
        sub_020747b4(bgm, 0, 0x1d, -1);
        g_02296D70.msgA = sub_0207a04c(sub_022875f4(0x1e, -1), 0x100, 0, 8, -0x100, 0);
        sub_0204bfa4(9);
        o->state = 2;
        o->timer = 0x96;
        g_02296D70.w10 = 0;
    } else if (o->state == 2) {
        sub_02286034(g_021357C8.mons[o->monA].species, g_021357C8.mons[o->monB].species);
        if (o->timer != 0) {
            o->timer--;
        } else if (sub_0207a274(g_02296D70.msgA) != 0) {
            o->state = 3;
            sub_02287528(0, 2, 0xffff);
            o->timer = 0x1e;
        }
    } else if (o->state == 3) {
        sub_02286034(g_021357C8.mons[o->monA].species, g_021357C8.mons[o->monB].species);
        if (o->timer != 0) {
            o->timer--;
            if (o->timer == 0xf) {
                sub_02286010();
            }
        } else {
            o->state = 4;
        }
    } else if (o->state == 4) {
        if (o->timer != 0) {
            o->timer--;
            return 0;
        }
        sub_0204bfa4(9);
        if (g_02296D70.species == g_021357C8.mons[o->monA].species) {
            g_02296D70.msgA = sub_0207a04c(sub_022875f4(0x1f, g_02296D70.species), 0x100, 0, 8, -0x100, 1);
            g_02296D70.msgB = sub_0207a04c(sub_022875f4(0x20, g_02296D70.species), 0, 0xac, 0xf8, 0x200, 1);
            o->sameSpecies = 0;
        } else {
            g_02296D70.msgA = sub_0207a04c(sub_022875f4(0x15, g_02296D70.species), 0x100, 0, 8, -0x100, 1);
            g_02296D70.msgB = sub_0207a04c(sub_022875f4(0x16, g_02296D70.species), 0, 0xac, 0xf8, 0x200, 1);
            o->sameSpecies = 1;
        }
        sub_0205f204(g_021357C8.mons[o->monA].w0, 2);
        sub_0205f204(g_021357C8.mons[o->monA].w0, 1);
        sub_0205f204(g_021357C8.mons[o->monA].w0, 0);
        sub_0205f204(g_021357C8.mons[o->monB].w0, 2);
        sub_0205f204(g_021357C8.mons[o->monB].w0, 1);
        sub_0205f204(g_021357C8.mons[o->monB].w0, 0);
        sub_0228597c(o, 2);
        sub_022857b4(o, 1, 0, 0x62, 0, 6, 0, 0, 0xf, 0x10, 0x70, 6);
        sub_022857b4(o, 1, 1, 0x62, 0x10, 6, 0x10, 0, 0xf, 0x10, 0x70, 7);
        sub_02286644();
        sub_0228667c(o, &g_02296E18);
        sub_02049e24(0, 1, 2, 3);
        sub_0228745c(0, 2, 0xffff);
        o->timer = 0x3c;
        o->state = 5;
        g_02296D70.w10 = -0x100;
        sub_02285fd4();
        sub_02285ff8();
    } else if (o->state == 5) {
        sub_02286034(g_02296D70.species, -1);
        if (sub_0207a274(g_02296D70.msgA) != 0 && sub_0207a274(g_02296D70.msgB) != 0) {
            sub_02287528(0, 2, 0);
            sub_02287528(1, 2, 0);
            o->state = 6;
            o->timer = 0x20;
        }
    } else if (o->state == 6) {
        Name022898B4 name;

        if (o->timer != 0) {
            o->timer--;
            return 0;
        }
        sub_02286650();
        sub_0228597c(o, 1);
        sub_0228597c(o, 0);
        sub_02286010();
        sub_020748c8();
        __memcpy(&name.text, &g_021357C8.mons[o->monA].name.text, sizeof(name.text));
        name.end = -1;
        sub_0201a0e8(&g_021357C8.mons[o->monA], &g_02296E18, sizeof(Mon022898B4));
        sub_02030d14(g_021357C8.mons[o->monB].w0);
        __memcpy(&g_021357C8.mons[o->monA].name.text, &name.text, sizeof(name.text));
        g_021357C8.mons[o->monA].name.end = -1;
        g_021357C8.mons[o->monA].w9c = sub_02055810(&g_021357C8.mons[o->monA], g_021357C8.mons[o->monA].h76);
        sub_020330b8(g_021357C8.mons[o->monA].species);
        o->state = 7;
        o->timer = 4;
    } else if (o->state == 7) {
        if (o->timer != 0) {
            o->timer--;
            return 0;
        }
        sub_0207a03c();
        sub_022869d0(o, 0);
        o->state = 8;
    } else if (o->state == 8) {
        reg_GX_POWCNT |= 0x8000;
        sub_0204becc(0x1f);
        return 1;
    }
    return 0;
}



