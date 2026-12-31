#include "types.h"

typedef struct {
    u8 pad0[0x54];
    u16 flags;
    u8 pad56[0xd];
    s8 b63;
    u8 pad64[0xf];
    u8 b73;
    u8 pad74[0x14];
    u16 h88;
} Ov09KB;

typedef struct {
    u16 h00;
    u16 pad02;
    long w04;
    long w08;
    s8 c0c;
    long w10;
    long w14;
    long w18;
    long w1c;
    u16 h20;
    u16 h22;
    u16 h24;
    u16 h26;
    u16 h28;
    long w2c;
} Ov09Cfg;

typedef struct {
    u8 pad0[4];
    s16 h4;
} Ov09RecS;

typedef struct {
    u8 pad0[4];
    unsigned long w4;
} Ov09RecU;

typedef struct {
    long w0;
    u16 id;
    long w8;
} Ov09EntC;

typedef struct {
    long w0;
    u16 id;
    s16 num;
} Ov09EntM;

typedef struct {
    u8 pad0[0x244];
    unsigned long w244;
    u8 pad248[0x408C - 0x248];
    Ov09EntC ent408c[0x63];
    Ov09EntM ent4530[0x39];
} Ov09G;

extern Ov09G g_021357C8;
extern u16 D_02291448[];
extern u16 D_022913E8[];

extern u8 sub_0204e8d4(long, long, s8);
extern u8 sub_0204f510(Ov09Cfg *);
extern void sub_0204fe74(u8, long, long, long, long, u16);
extern Ov09RecS *sub_02032d88(u16);
extern Ov09RecU *sub_02032ccc(u16);
extern u16 *sub_0203d528(s16);
extern void sub_02051a04(u8, long, long, long, s16, u16 *, long, long, u8, long, u16);
extern void sub_0203d86c(long, long, u16 *, long);
extern void sub_020cc7e0(u16, long);
extern void sub_020cc81c(u16, s16, s16);
extern void sub_020cc7b4(u16, u16);

void func_ov09_0228D910(Ov09KB *o, long mode)
{
    Ov09Cfg cfg;
    u16 num[10];
    unsigned long i;
    unsigned long val;
    u16 acc;
    u16 *t;
    unsigned long cnt;
    long w;
    unsigned long q;
    u16 v;

    if (!(o->flags & 0x2000)) {
        o->flags |= 0x2000;
        o->b63 = sub_0204e8d4(0xb2, -1, 0);
        cfg.h00 = 0;
        cfg.w04 = 7;
        cfg.w08 = 5;
        cfg.c0c = o->b63;
        cfg.w10 = 7;
        cfg.w14 = 0xf;
        cfg.w18 = 0x18;
        cfg.w1c = 0xe;
        cfg.h22 = 0;
        cfg.h20 = 0;
        cfg.h24 = 0xffff;
        cfg.h26 = 0x150;
        cfg.h28 = 0xffff;
        cfg.w2c = 0;
        o->b73 = sub_0204f510(&cfg);
    }
    sub_0204fe74(o->b73, -1, -1, -1, -1, 0xffff);
    acc = 0;

    if (mode == 0) {
        for (i = 0; i < 6; i++) {
            if (D_02291448[i + o->h88] >= 0x8f) {
                continue;
            }
            val = sub_02032d88(D_02291448[i + o->h88])->h4;
            t = sub_0203d528((s16)D_02291448[i + o->h88]);
            if (val > g_021357C8.w244) {
                sub_02051a04(o->b73, 4, i * 2 + 1, 9, 2, t, acc, 0, 3, 2, 0x40);
            } else {
                sub_02051a04(o->b73, 4, i * 2 + 1, 9, 2, t, acc, 0, 3, 2, 0);
            }
            acc += 0x12;
            sub_0203d86c(val, 6, num, 0);
            num[6] = 0x5c;
            num[7] = 0xffff;
            if (val > g_021357C8.w244) {
                sub_02051a04(o->b73, 0xc, i * 2 + 1, 7, 2, num, acc, 0, 3, 2, 0x48);
            } else {
                sub_02051a04(o->b73, 0xc, i * 2 + 1, 7, 2, num, acc, 0, 3, 2, 8);
            }
            acc += 0x10;
            sub_020cc7e0((u16)(i + 9), 1);
        }
        for (cnt = 0, i = 0; i < 0x2f; i++) {
            if (D_02291448[i] != 0xffff) {
                cnt++;
            }
        }
        if (cnt <= 6) {
            return;
        }
        sub_020cc7e0(8, 1);
        q = ((unsigned long)o->h88 * 0x60) / (unsigned long)(cnt - 6);
        sub_020cc81c(8, 0xe8, (s16)(q + 0x28));
        return;
    }

    if (mode == 1) {
        for (i = 0; i < 6; i++) {
            v = g_021357C8.ent4530[i + o->h88].id;
            if (v >= 0x8f) {
                continue;
            }
            t = sub_0203d528((s16)v);
            sub_02051a04(o->b73, 4, i * 2 + 1, 9, 2, t, acc, 0, 3, 2, 0);
            acc += 0x12;
            v = g_021357C8.ent4530[i + o->h88].id;
            sub_0203d86c(sub_02032d88(v)->h4 / 2, 6, num, 0);
            num[6] = 0x5c;
            num[7] = 0xffff;
            sub_02051a04(o->b73, 0xc, i * 2 + 1, 7, 2, num, acc, 0, 3, 2, 8);
            acc += 0x10;
            sub_020cc7e0((u16)(i + 9), 1);
        }
        for (cnt = 0, i = 0; i < 0x39; i++) {
            if (g_021357C8.ent4530[i].num != 0) {
                cnt++;
            }
        }
        if (cnt <= 6) {
            return;
        }
        q = ((unsigned long)o->h88 * 0x3c0) / ((cnt - 6) * 0xa);
        sub_020cc7e0(8, 1);
        sub_020cc81c(8, 0xe8, (s16)q + 0x28);
        return;
    }

    if (mode == 2) {
        for (i = 0; i < 6; i++) {
            v = D_022913E8[i + o->h88];
            if (v >= 0x320) {
                continue;
            }
            val = sub_02032ccc(v)->w4;
            t = sub_0203d528((s16)D_022913E8[i + o->h88]);
            if (val > g_021357C8.w244) {
                sub_02051a04(o->b73, 4, i * 2 + 1, 9, 2, t, acc, 0, 3, 2, 0x40);
            } else {
                sub_02051a04(o->b73, 4, i * 2 + 1, 9, 2, t, acc, 0, 3, 2, 0);
            }
            acc += 0x12;
            sub_0203d86c(val, 6, num, 0);
            num[6] = 0x5c;
            num[7] = 0xffff;
            if (val > g_021357C8.w244) {
                sub_02051a04(o->b73, 0xc, i * 2 + 1, 7, 2, num, acc, 0, 3, 2, 0x48);
            } else {
                sub_02051a04(o->b73, 0xc, i * 2 + 1, 7, 2, num, acc, 0, 3, 2, 8);
            }
            acc += 0x12;
            sub_020cc7e0((u16)(i + 9), 1);
            v = D_022913E8[i + o->h88];
            if (v < 0xb1) {
                sub_020cc7b4((u16)(i + 9), 0);
            } else if (v < 0xeb) {
                sub_020cc7b4((u16)(i + 9), 1);
            } else if (v < 0x121) {
                sub_020cc7b4((u16)(i + 9), 2);
            }
        }
        for (cnt = 0, i = 0; i < 0x30; i++) {
            if (D_022913E8[i] != 0xffff) {
                cnt++;
            }
        }
        if (cnt <= 6) {
            return;
        }
        sub_020cc7e0(8, 1);
        q = ((unsigned long)o->h88 * 0x60) / (unsigned long)(cnt - 6);
        sub_020cc81c(8, 0xe8, (s16)(q + 0x28));
        return;
    }

    if (mode == 3) {
        for (i = 0; i < 6; i++) {
            v = g_021357C8.ent408c[i + o->h88].id;
            if (v >= 0x320) {
                continue;
            }
            t = sub_0203d528((s16)v);
            sub_02051a04(o->b73, 4, i * 2 + 1, 9, 2, t, acc, 0, 3, 2, 0);
            acc += 0x12;
            v = g_021357C8.ent408c[i + o->h88].id;
            sub_0203d86c((long)(sub_02032ccc(v)->w4 >> 1), 6, num, 0);
            num[6] = 0x5c;
            num[7] = 0xffff;
            sub_02051a04(o->b73, 0xc, i * 2 + 1, 7, 2, num, acc, 0, 3, 2, 8);
            acc += 0x12;
            sub_020cc7e0((u16)(i + 9), 1);
            w = g_021357C8.ent408c[i + o->h88].w8;
            if (w != -1 && w != 0) {
                sub_020cc7b4((u16)(i + 9), 3);
                continue;
            }
            v = g_021357C8.ent408c[i + o->h88].id;
            if (v < 0xb1) {
                sub_020cc7b4((u16)(i + 9), 0);
            } else if (v < 0xeb) {
                sub_020cc7b4((u16)(i + 9), 1);
            } else {
                sub_020cc7b4((u16)(i + 9), 2);
            }
        }
        for (cnt = 0, i = 0; i < 0x63; i++) {
            if (g_021357C8.ent408c[i].w0 != 0) {
                cnt++;
            }
        }
        if (cnt <= 6) {
            return;
        }
        sub_020cc7e0(8, 1);
        q = ((unsigned long)o->h88 * 0x60) / (unsigned long)(cnt - 6);
        sub_020cc81c(8, 0xe8, (s16)(q + 0x28));
        return;
    }
}



