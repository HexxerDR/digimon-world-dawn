#include "types.h"
#include "arm9_big_arm9a.h"

typedef struct {
    s32 w0;
    s32 w4;
    u8 pad8[0x54 - 8];
    u16 h54[5];
} Rec0206C64C;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    Rec0206C64C *w8;
    u16 hc;
    u16 he;
    u16 h10;
    u16 h12;
    u16 h14[6];
    s16 h20;
    s16 h22;
    u16 h24;
    u16 h26;
} Src0206C64C;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    Rec0206C64C *w8;
    u8 pad0c[0x10];
    u16 h1c;
    u8 pad1e[2];
    s32 w20[6];
    u16 h38;
    u16 pad3a;
    s32 w3c[6];
    u16 h54[6];
    s32 w60;
    u16 h64;
    u16 pad66;
    s32 w68;
    u16 h6c;
    s16 h6e;
    s16 h70;
    u16 h72;
    u16 h74;
    u16 h76;
    u8 pad78[0x3c0];
    s32 w438[6];
    s16 h450[6];
    u16 *w45c[6];
    s16 h474[6];
    u16 *w480[6];
    s16 h498[6];
    u16 *w4a4[6];
    s16 h4bc[6];
    s32 w4c8;
    s32 w4cc;
    s32 w4d0;
    s32 w4d4;
    u8 b4d8;
} Ent0206C64C;

typedef struct {
    u32 w00;
    u32 w04;
    u8 b08;
    u8 b09;
    u16 h0a;
    u16 h0c;
    s16 h0e;
    s16 h10;
    s16 h12;
    u32 w14;
    u16 h18;
    u16 h1a;
    u16 h1c;
    u32 w20;
    u8 b24;
    u8 b25[8];
} Cfg0206C64C;

typedef struct {
    u8 pad0[0xe];
    s16 h0e;
    s16 h10;
} Sub0204FBDC;

extern u8 g_arm9_0217F9A0[];
extern u8 data_021251B8[];
extern u8 data_021251E8[];
extern u8 data_02125230[];
extern u8 data_02125218[];

extern u8 *sub_02032BA4(s32 a);
extern u8 *sub_02032E4C(u16 id);
extern s32 sub_0203334C(u8, s16, s16, u16, u16);
extern s32 sub_020332D4(u8, s16, s16, u16, u16);
extern u16 sub_0207AAA8(u16, s32, s32, u16, u16);
extern u16 sub_0207A944(u16, s32, s32, u16, u16);
extern s32 sub_0203D77C(s16);
extern u16 *sub_0204A05C(u32);
extern void sub_0203D86C(u32, u32, u8 *, s32);
extern void *sub_0204FBDC(u8);
extern s32 sub_0205FB14(Cfg0206C64C *);

void func_arm9_0206C64C(s16 idx, Src0206C64C *src)
{
    Ent0206C64C *e;
    Sub0204FBDC *r5;
    u8 *q;
    u8 *pr;
    Cfg0206C64C cfg;
    s32 i;
    s32 j;
    s32 idx7;
    u16 id;

    e = (Ent0206C64C *)(g_arm9_0217F9A0 + idx * 0x4dc);
    q = sub_02032BA4(src->w8->w4);

    if (e->b1 & 1) {
        return;
    }

    e->b0 = src->b0;
    e->b1 = 3;
    e->h2 = src->h2;
    e->h4 = src->h4;
    e->w8 = src->w8;
    for (i = 0; i < 6; i++) {
        e->h54[i] = src->h14[i];
    }
    e->h38 = src->h12;
    e->h1c = src->hc;
    e->h64 = src->he;
    e->h6c = src->h10;
    e->h6e = src->h20;
    e->h70 = src->h22;
    e->h72 = src->h24;
    e->h74 = src->h26;
    e->h76 = 0xfc;
    e->b4d8 = 0;

    if (e->b0 != 0xff) {
        r5 = (Sub0204FBDC *)sub_0204FBDC(e->b0);
        if (e->h74 & 1) {
            /* variant A: 0x0203334C / 0x0207AAA8 */
            idx7 = 0;
            for (i = 0; i < 6; i++) {
                if (i == 5) {
                    id = *(u16 *)(q + 0x2e);
                } else {
                    id = e->w8->h54[idx7++];
                }
                pr = sub_02032E4C(id);
                if (pr != 0) {
                    e->w20[i] = sub_0203334C(pr[4],
                                              (r5->h0e + (e->h2 + 2)) * 8,
                                              i * 0x10 + (r5->h10 + (e->h4 + 3)) * 8,
                                              e->h38, 0xffff);
                    e->w3c[i] = sub_0207AAA8(0x1f2,
                                              (r5->h0e + (e->h2 + 0x11)) * 8,
                                              i * 0x10 + (r5->h10 + (e->h4 + 1)) * 8,
                                              e->h54[i], 0);
                }
            }
            e->w60 = sub_0207AAA8(0x1f7,
                                  (r5->h0e + (e->h2 - 3)) * 8,
                                  (r5->h10 + (e->h4 - 3)) * 8,
                                  e->h64, 0);
            e->w68 = sub_0207AAA8(0x175,
                                  (r5->h0e + (e->h2 + 0x11)) * 8,
                                  (r5->h10 + (e->h4 + 0xe)) * 8,
                                  e->h6c, 0);
        } else {
            /* variant B: 0x020332D4 / 0x0207A944 */
            idx7 = 0;
            for (i = 0; i < 6; i++) {
                if (i == 5) {
                    id = *(u16 *)(q + 0x2e);
                } else {
                    id = e->w8->h54[idx7++];
                }
                pr = sub_02032E4C(id);
                if (pr != 0) {
                    e->w20[i] = sub_020332D4(pr[4],
                                             (r5->h0e + (e->h2 + 2)) * 8,
                                             i * 0x10 + (r5->h10 + (e->h4 + 3)) * 8,
                                             e->h38, 0xffff);
                    e->w3c[i] = sub_0207A944(0x1f2,
                                             (r5->h0e + (e->h2 + 0x11)) * 8,
                                             i * 0x10 + (r5->h10 + (e->h4 + 1)) * 8,
                                             e->h54[i], 0);
                }
            }
            e->w60 = sub_0207A944(0x1f7,
                                  (r5->h0e + (e->h2 - 3)) * 8,
                                  (r5->h10 + (e->h4 - 3)) * 8,
                                  e->h64, 0);
            e->w68 = sub_0207A944(0x175,
                                  (r5->h0e + (e->h2 + 0x11)) * 8,
                                  (r5->h10 + (e->h4 + 0xe)) * 8,
                                  e->h6c, 0);
        }
    } else {
        if (e->h74 & 1) {
            /* variant C-set: no fbdc call, 0x0203334C / 0x0207AAA8 */
            idx7 = 0;
            for (i = 0; i < 6; i++) {
                if (i == 5) {
                    id = *(u16 *)(q + 0x2e);
                } else {
                    id = e->w8->h54[idx7++];
                }
                pr = sub_02032E4C(id);
                if (pr != 0) {
                    e->w20[i] = sub_0203334C(pr[4],
                                             (e->h2 + 2) * 8,
                                             i * 0x10 + (e->h4 + 3) * 8,
                                             e->h38, 0xffff);
                    e->w3c[i] = sub_0207AAA8(0x1f2,
                                             (e->h2 + 0x11) * 8,
                                             i * 0x10 + (e->h4 + 1) * 8,
                                             e->h54[i], 0);
                }
            }
            e->w60 = sub_0207AAA8(0x1f7,
                                  (e->h2 - 3) * 8 + 0x80,
                                  (e->h4 - 3) * 8 + 0x60,
                                  e->h64, 0);
            e->w68 = sub_0207AAA8(0x175,
                                  (e->h2 + 0x11) * 8,
                                  (e->h4 + 0xe) * 8,
                                  e->h6c, 0);
        } else {
            /* variant C-clear: no fbdc call, 0x020332D4 / 0x0207A944 */
            idx7 = 0;
            for (i = 0; i < 6; i++) {
                if (i == 5) {
                    id = *(u16 *)(q + 0x2e);
                } else {
                    id = e->w8->h54[idx7++];
                }
                pr = sub_02032E4C(id);
                if (pr != 0) {
                    e->w20[i] = sub_020332D4(pr[4],
                                             (e->h2 + 2) * 8,
                                             i * 0x10 + (e->h4 + 3) * 8,
                                             e->h38, 0xffff);
                    e->w3c[i] = sub_0207A944(0x1f2,
                                             (e->h2 + 0x11) * 8,
                                             i * 0x10 + (e->h4 + 1) * 8,
                                             e->h54[i], 0);
                }
            }
            e->w60 = sub_0207A944(0x1f7,
                                  (e->h2 - 3) * 8 + 0x80,
                                  (e->h4 - 3) * 8 + 0x60,
                                  e->h64, 0);
            e->w68 = sub_0207A944(0x175,
                                  (e->h2 + 0x11) * 8,
                                  (e->h4 + 0xe) * 8,
                                  e->h6c, 0);
        }
    }

    /* final loop: one entry per slot 0..5 */
    idx7 = 0;
    for (i = 0; i < 6; i++) {
        if (i == 5) {
            id = *(u16 *)(q + 0x2e);
        } else if (i == 4) {
            id = 0xffff;
        } else {
            id = e->w8->h54[idx7++];
        }
        pr = sub_02032E4C(id);
        if (pr != 0) {
            e->w438[i] = sub_0203D77C((s16)id);
            e->h450[i] = i;
            e->w45c[i] = sub_0204A05C(6);
            e->h474[i] = i;
            sub_0203D86C((u32)(s32)*(s16 *)(pr + 2), 3, (u8 *)e->w45c[i], 0);
            e->w480[i] = sub_0204A05C(6);
            e->h498[i] = i;
            if (pr[5] == 0) {
                sub_0203D86C((u32)(s32)*(s16 *)(pr + 8), 3, (u8 *)e->w480[i], 0);
            } else {
                u16 *p = e->w480[i];

                for (j = 0; j < 3; j++) {
                    p[j] = 0x18;
                }
                p[3] = 0xffff;
            }
            e->w4a4[i] = sub_0204A05C(0xa);
            e->h4bc[i] = i;
            sub_0203D86C((u32)pr[0x18], 3, (u8 *)(e->w4a4[i] + 2), 0);
            e->w4a4[i][0] = 0;
            e->w4a4[i][1] = 0x2b;
            e->w4a4[i][2] = 0x35;
        } else {
            e->h450[i] = -1;
            e->h474[i] = -1;
            e->h498[i] = -1;
            e->h4bc[i] = -1;
        }
    }
    /* block 1: cfg with flag bits from h74, table 0x021251B8 */
    cfg.w00 = (u32)(e->w438);
    cfg.w04 = (u32)(e->h450);
    cfg.b08 = (u8)e->h6e;
    cfg.b09 = 0xa;
    cfg.h0a = (u16)e->h70;
    cfg.h0c = e->h72;
    cfg.h0e = -1;
    cfg.h10 = 6;
    cfg.h12 = 6;
    cfg.w14 = (u32)data_021251B8;
    cfg.h18 = e->h74;
    cfg.h1a = 1;
    cfg.h1c = 0;
    cfg.w20 = (u32)&e->pad78[0];
    cfg.b24 = src->b0;
    for (i = 0; i < 8; i++) {
        cfg.b25[i] = 0;
    }
    e->w4c8 = sub_0205FB14(&cfg);

    /* block 2: table 0x021251E8, flag bit 8 */
    cfg.w00 = (u32)(e->w45c);
    cfg.w04 = (u32)(e->h474);
    cfg.b08 = (u8)e->h6e;
    cfg.b09 = 3;
    cfg.h0a = (u16)(e->h70 + 0x78);
    cfg.h0c = e->h72;
    cfg.h0e = -1;
    cfg.h10 = 6;
    cfg.h12 = 6;
    cfg.w14 = (u32)data_021251E8;
    cfg.h18 = e->h74 | 8;
    cfg.h1a = 1;
    cfg.h1c = 0;
    cfg.w20 = (u32)(&e->pad78[0x168 - 0x78]);
    cfg.b24 = src->b0;
    for (i = 0; i < 8; i++) {
        cfg.b25[i] = 0;
    }
    e->w4cc = sub_0205FB14(&cfg);

    /* block 3: table 0x02125230, flag bit 8 */
    cfg.w00 = (u32)(e->w480);
    cfg.w04 = (u32)(e->h498);
    cfg.b08 = (u8)e->h6e;
    cfg.b09 = 3;
    cfg.h0a = (u16)(e->h70 + 0x9c);
    cfg.h0c = e->h72;
    cfg.h0e = -1;
    cfg.h10 = 6;
    cfg.h12 = 6;
    cfg.w14 = (u32)data_02125230;
    cfg.h18 = e->h74 | 8;
    cfg.h1a = 1;
    cfg.h1c = 0;
    cfg.w20 = (u32)(&e->pad78[0x258 - 0x78]);
    cfg.b24 = src->b0;
    for (i = 0; i < 8; i++) {
        cfg.b25[i] = 0;
    }
    e->w4d0 = sub_0205FB14(&cfg);

    /* block 4: table 0x02125218, flag bit 2, b09 = 5 */
    cfg.w00 = (u32)(e->w4a4);
    cfg.w04 = (u32)(e->h4bc);
    cfg.b08 = (u8)e->h6e;
    cfg.b09 = 5;
    cfg.h0a = (u16)(e->h70 + 0xc0);
    cfg.h0c = e->h72;
    cfg.h0e = -1;
    cfg.h10 = 6;
    cfg.h12 = 6;
    cfg.w14 = (u32)data_02125218;
    cfg.h18 = e->h74 | 2;
    cfg.h1a = 1;
    cfg.h1c = 0;
    cfg.w20 = (u32)(&e->pad78[0x348 - 0x78]);
    cfg.b24 = src->b0;
    for (i = 0; i < 8; i++) {
        cfg.b25[i] = 0;
    }
    e->w4d4 = sub_0205FB14(&cfg);

}
