#include "types.h"
#include "nitro_hwreg.h"

typedef struct {
    u8 pad0[0x1c];
    u16 *p1c;
    u16 state;
    u8 pad22[6];
    s32 w28;
    s32 w2c;
    s32 w30;
    s32 w34;
    s32 w38;
    s32 w3c;
    s32 w40;
    s32 w44;
    s32 w48;
    u8 pad4c[0x10];
    s16 h5c;
    u8 b5e;
    u8 b5f;
    u8 b60;
    u8 b61;
    u8 b62;
    s8 s63;
    u8 pad64[2];
    s16 h66;
    s16 h68;
    u8 pad6a[0xe];
    s16 h78;
    u8 pad7a;
    u8 b7b;
    u8 pad7c[2];
    s16 h7e;
    u8 pad80[8];
    s16 h88;
} Obj0229E88C;

typedef struct {
    u8 pad0[0x1e];
    u8 b1e;
    u8 b1f;
    u8 pad20[0x16];
    s16 h36;
} T0229E88C;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
} Pos0229E88C;

typedef struct {
    u8 a;
    u8 b;
} Pair0229E88C;

extern struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    u8 pada[6];
    u16 *p10;
    void *p14;
} g_022A4880;
extern s32 g_022A4960[8];
extern s16 g_022A4880_pos[];

extern Obj0229E88C *sub_0208245c(void);
extern void sub_022a0b80(Obj0229E88C *);
extern void sub_022a0cb0(Obj0229E88C *);
extern void sub_022a36c8(Obj0229E88C *);
extern void sub_022a1194(Obj0229E88C *);
extern void sub_022a4018(s32, s32, s32, s32);
extern void sub_0202e000(s32, s32, s32);
extern void sub_0202e088(s32, s32, s32);
extern s32 sub_022a0c10(Obj0229E88C *);
extern s32 sub_022a4048(s32);
extern s32 sub_022a0d48(Obj0229E88C *);
extern void sub_0205b1ec(u8);
extern void sub_022a1070(Obj0229E88C *);
extern void sub_022a10e0(Obj0229E88C *);
extern void sub_022a15e0(Obj0229E88C *);
extern void sub_022a18a8(Obj0229E88C *);
extern void sub_022a1af8(Obj0229E88C *);
extern void sub_0207c034(s32, s32, s32);
extern void sub_0207c284(s32, s32);
extern void sub_0207c21c(s32, s32);
extern T0229E88C *sub_0207e8e0(s32);
extern u32 sub_02080abc(void);
extern s32 sub_0208113c(void);
extern void sub_0207e9d8(s32, s32);
extern s16 sub_0207e8ec(s32);
extern s32 sub_0207c0bc(s32);
extern s32 sub_020778ac(s32);
extern void sub_0205ffa0(s32, s32);
extern void sub_0229fd44(void);
extern s32 sub_020330f0(s32);
extern void sub_022a40f0(u16, s32, s16, s16, u8);
extern void sub_0229f5c8(Obj0229E88C *);
extern void sub_020677e0(void);
extern void sub_022a10c4(Obj0229E88C *);
extern void sub_022a1170(Obj0229E88C *);
extern void sub_022a166c(Obj0229E88C *);
extern void sub_022a198c(Obj0229E88C *);
extern void sub_022a1b9c(Obj0229E88C *);
extern void sub_022a3a70(void);
extern void sub_022a0d98(Obj0229E88C *);
extern void sub_022a0e84(Obj0229E88C *);
extern void sub_022a32e8(void);
extern void sub_02067fa8(Pair0229E88C *);
extern s32 sub_022a0c60(Obj0229E88C *);
extern s32 sub_02068024(u8);
extern void sub_022a0bec(Obj0229E88C *);
extern void sub_022a0d24(Obj0229E88C *);
extern void sub_022a1598(Obj0229E88C *);
extern void sub_022a36e8(void);
extern s32 sub_022a0e34(Obj0229E88C *);
extern s32 sub_022a0efc(Obj0229E88C *);
extern void sub_022a0f4c(Obj0229E88C *);
extern void sub_0229ffd8(void);
extern s32 sub_022a0fc4(Obj0229E88C *);
extern u8 sub_022a3ee4(void);
extern void sub_022a2068(Obj0229E88C *);
extern void sub_022a237c(Obj0229E88C *);
extern void sub_022a29a0(Obj0229E88C *);
extern void sub_022a3114(Obj0229E88C *);
extern void sub_022a2f40(Obj0229E88C *);
extern void sub_022a3300(Obj0229E88C *);
extern void sub_02067588(u16 *, s32, s32, s32, s32);
extern void sub_0204bfa4(s32);
extern void sub_022a3d78(void);
extern void sub_022a30c4(void);
extern void sub_022a3298(void);
extern void sub_022a349c(void);
extern void sub_022a32f4(void);
extern void sub_022a2118(Obj0229E88C *);
extern void sub_022a24ac(Obj0229E88C *);
extern void sub_022a2a04(Obj0229E88C *);
extern void sub_0229fff4(void);
extern void sub_022a3b10(void);
extern void sub_022a0af8(void);
extern void sub_022a0e10(Obj0229E88C *);
extern void sub_0202b404(s32);
extern void sub_0229e688(Obj0229E88C *);
extern void sub_0229ae90(s32);
extern u8 sub_0229b0a8(void);
extern void sub_0229e3c8(void);
extern void sub_02049cf0(u8);
extern void sub_02049d40(u8);
extern Pos0229E88C *sub_0204fbdc(u8);
extern void sub_0204fbf8(u8, s32, s32);
extern void sub_02002860(s32, s32, s32, s32, s32);
extern void sub_02049c54(u8);
extern void sub_02049ca0(u8);
extern s32 sub_0204cf78(s32);
extern s32 sub_0204cf8c(s32);
extern void sub_0229dc48(Obj0229E88C *);
extern void sub_022a076c(void);
extern void sub_020823d8(void *);
extern void sub_0205b154(s32, s32);
extern void sub_0205b1a4(s32, s32);
extern void sub_0229fd60(Obj0229E88C *);
extern void sub_0229feac(void);
extern void sub_022a0210(Obj0229E88C *);
extern void sub_022a0014(Obj0229E88C *);
extern void sub_0229f820(Obj0229E88C *);

void func_ov07_0229E88C(void)
{
    s32 a;
    Obj0229E88C *o;
    s32 b;
    s32 c;
    s32 d;
    s16 v;
    T0229E88C *t;
    s32 i;
    s32 no;
    Pos0229E88C *q;
    Pair0229E88C s1;
    Pair0229E88C s2;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        sub_022a0b80(o);
        sub_022a0cb0(o);
        sub_022a36c8(o);
        sub_022a1194(o);
        sub_022a4018(0, (s32)g_022A4880_pos, -0x60, 6);
        o->h7e = 0;
        o->h5c -= 0xa0;
        o->state++;
        break;
    case 1:
        if (o->h88 == 0) {
            sub_0202e000(0, 0, 4);
            sub_0202e088(0, 0, 4);
            o->h88 = 1;
        }
        o->state++;
        break;
    case 2:
        a = sub_022a0c10(o);
        b = sub_022a4048(0);
        c = sub_022a0d48(o);
        if (o->h7e > -0x60) {
            o->h7e -= 4;
            o->h5c -= 4;
            v = o->h5c;
            if (v < 0) {
                v += 0x100;
            }
            v %= 0x100;
            sub_0205b1ec(v);
            o->h5c = v;
            d = 0;
        } else {
            d = 1;
        }
        if (a != 0 && b != 0 && c != 0 && d != 0) {
            o->state++;
        }
        break;
    case 3:
        sub_022a1070(o);
        sub_022a10e0(o);
        sub_022a15e0(o);
        sub_022a18a8(o);
        sub_022a1af8(o);
        sub_0207c034(0xa, 1, 1);
        sub_0207c284(0xb, 0x10);
        o->state++;
        break;
    case 4:
        o->state = 0xa;
        break;
    case 10:
        t = sub_0207e8e0(o->w48);
        if (t->b1e == 0 && t->b1f == 0 && o->b7b == 0) {
            if (sub_02080abc() & 0x200) {
                o->b7b = 1;
            } else if (sub_02080abc() & 0x100) {
                o->b7b = 2;
            }
        }
        switch (o->b7b) {
        case 1:
            if (sub_0208113c() != 0) {
                o->b7b = 0;
            } else {
                sub_0207e9d8(o->w48, 4);
                if (sub_0207e8ec(o->w48) % t->h36 == 0) {
                    o->b7b = 0;
                    t->b1f = 1;
                }
            }
            break;
        case 2:
            if (sub_0208113c() != 0) {
                o->b7b = 0;
            } else {
                sub_0207e9d8(o->w48, -4);
                if (sub_0207e8ec(o->w48) % t->h36 == 0) {
                    o->b7b = 0;
                    t->b1f = 1;
                }
            }
            break;
        }
        if (t->b1e != 0 || o->b7b != 0) {
            sub_0207c034(0xa, 0, 1);
        } else if (t->b1f == 1) {
            if (sub_0207c0bc(0xa) == 0) {
                sub_0207c034(0xa, 1, 1);
            }
        }
        o->h5c = sub_0207e8ec(o->w48);
        o->h66 = sub_020778ac(o->w28);
        sub_0205ffa0(o->w2c, o->h66);
        if (o->h66 != o->h68) {
            o->h68 = o->h66;
            sub_0229fd44();
            for (i = 0; i < 8; i++) {
                if (g_022A4880.p10[o->h66 + i] == 0xfffe || g_022A4880.p10[o->h66 + i] == 0xffff || sub_020330f0(g_022A4880.p10[o->h66 + i]) == 0) {
                    sub_0207c21c(g_022A4960[i], 0x10);
                } else {
                    sub_0207c284(g_022A4960[i], 0x10);
                }
                if (g_022A4880.p10[o->h66 + i] != 0xfffe && g_022A4880.p10[o->h66 + i] != 0xffff) {
                    if (o->h78 == 0) {
                        no = o->h66 + i;
                    } else if (o->h78 == 1 || o->h78 == 2 || o->h78 == 3) {
                        for (no = 0; no < 501; no++) {
                            if (o->p1c[no] == g_022A4880.p10[o->h66 + i]) {
                                break;
                            }
                        }
                    }
                    no++;
                } else {
                    no = g_022A4880.p10[o->h66 + i];
                }
                sub_022a40f0(no, 0xc, i * 2 + 1, i * 10 + 0x91, o->b5e);
            }
        }
        sub_0229f5c8(o);
        break;
    case 11:
        sub_020677e0();
        sub_022a10c4(o);
        sub_022a1170(o);
        sub_022a166c(o);
        sub_022a198c(o);
        sub_022a1b9c(o);
        sub_0207c034(0xa, 0, 1);
        sub_0207c21c(0xb, 0x10);
        o->state++;
        break;
    case 12:
        o->state = 0x14;
        break;
    case 20:
        sub_022a3a70();
        sub_022a4018(0, (s32)&g_022A4880_pos[3], 0x120, 8);
        sub_022a4018(1, (s32)&g_022A4880_pos[4], -0x120, -8);
        sub_022a4018(2, (s32)g_022A4880_pos, -0xd0, -6);
        sub_022a0d98(o);
        sub_022a0e84(o);
        sub_022a32e8();
        s1.a = o->b5f;
        s1.b = 2;
        sub_02067fa8(&s1);
        o->state++;
        break;
    case 21:
        b = sub_022a4048(2);
        a = sub_022a0c60(o);
        c = sub_02068024(o->b5f);
        if (b != 0 && c != 0 && a != 0) {
            sub_022a0bec(o);
            sub_022a0d24(o);
            sub_022a1598(o);
            sub_022a36e8();
            o->state++;
        }
        break;
    case 22:
        d = sub_022a4048(0);
        b = sub_022a4048(1);
        a = sub_022a0e34(o);
        c = sub_022a0efc(o);
        if (d != 0 && b != 0 && a != 0 && c != 0) {
            sub_022a0f4c(o);
            o->state++;
        }
        break;
    case 23:
        sub_0229ffd8();
        o->state++;
        break;
    case 24:
        a = sub_022a0fc4(o);
        c = sub_022a3ee4();
        if (a != 0 && c != 0) {
            o->state++;
        }
        break;
    case 25:
        o->state = 0x1e;
        break;
    case 30:
        sub_022a2068(o);
        sub_022a237c(o);
        sub_022a29a0(o);
        sub_022a3114(o);
        sub_022a2f40(o);
        sub_022a3300(o);
        sub_02067588(&o->state, 0x406, 2, 0, 0);
        o->state++;
        break;
    case 31:
        break;
    case 0x406:
        sub_0204bfa4(3);
        sub_022a3d78();
        sub_022a30c4();
        sub_022a3298();
        sub_022a349c();
        sub_022a32f4();
        sub_022a2118(o);
        sub_022a24ac(o);
        sub_022a2a04(o);
        sub_0229fff4();
        sub_022a3b10();
        sub_022a0af8();
        s2.a = o->b60;
        s2.b = 6;
        sub_02067fa8(&s2);
        s2.a = o->b62;
        s2.b = 6;
        sub_02067fa8(&s2);
        o->state++;
        break;
    case 0x407:
        a = sub_02068024(o->b60);
        sub_02068024(o->b62);
        if (a != 0) {
            sub_022a0e10(o);
            o->b60 = 0xff;
            o->b62 = 0xff;
            reg_G2S_DB_BLDCNT = 0;
            o->state++;
        }
        break;
    case 0x408:
        sub_022a4018(0, (s32)&g_022A4880_pos[3], 0, -8);
        sub_022a4018(1, (s32)&g_022A4880_pos[4], 0, 8);
        o->state++;
        break;
    case 0x409:
        a = sub_022a4048(0);
        b = sub_022a4048(1);
        if (a != 0 && b != 0) {
            o->state++;
        }
        break;
    case 0x40a:
        o->state = 0;
        break;
    case 0x7ee:
        if (o->w38 != -1) {
            sub_0202b404(o->w38);
            o->w38 = -1;
        }
        if (o->w34 != -1) {
            sub_0202b404(o->w34);
            o->w34 = -1;
        }
        if (o->w30 != -1) {
            sub_0202b404(o->w30);
            o->w30 = -1;
        }
        if (o->w3c != -1) {
            sub_0202b404(o->w3c);
            o->w3c = -1;
        }
        if (o->w40 != -1) {
            sub_0202b404(o->w40);
            o->w40 = -1;
        }
        if (o->w44 != -1) {
            sub_0202b404(o->w44);
            o->w44 = -1;
        }
        if ((*(s16 *)((u8 *)o->p1c + 0x11bf8))++ < 0x10) {
            break;
        }
        sub_020677e0();
        sub_0229e688(o);
        o->state++;
        return;
    case 0x7ef:
        sub_0229ae90(g_022A4880.p10[o->h66 + o->s63]);
        o->state++;
        return;
    case 0x7f0:
        if (sub_0229b0a8() == 0) {
            return;
        }
        sub_0229e3c8();
        sub_02049cf0(0x1f);
        sub_02049d40(0x1f);
        return;
    case 0x7f1:
        sub_022a0d98(o);
        q = sub_0204fbdc(o->b61);
        sub_0204fbf8(o->b61, q->he, 0x21);
        sub_022a0e84(o);
        q = sub_0204fbdc(o->b62);
        sub_0204fbf8(o->b62, q->he, 3);
        o->state++;
        break;
    case 0x7f2:
        sub_022a0f4c(o);
        q = sub_0204fbdc(o->b60);
        sub_0204fbf8(o->b60, 1, q->h10);
        sub_02002860(REG_DB_BLDCNT_ADDR, 2, 0x3d, 0xa, 6);
        sub_022a32e8();
        o->state++;
        break;
    case 0x7f3:
        sub_022a2f40(o);
        sub_022a3114(o);
        sub_022a3300(o);
        o->state++;
        break;
    case 0x7f4:
        sub_022a2068(o);
        sub_022a237c(o);
        sub_022a29a0(o);
        o->state++;
        break;
    case 0x7f5:
        sub_02049c54(0x1f);
        sub_02049ca0(0x1f);
        sub_0202e000(0, 0, 2);
        sub_0202e088(0, 0, 2);
        o->state++;
        break;
    case 0x7f6:
        if (sub_0204cf78(-1) == 1) {
            break;
        }
        if (sub_0204cf8c(-1) == 1) {
            break;
        }
        sub_0229fd44();
        o->state++;
        break;
    case 0x7f7:
        sub_02067588(&o->state, 0x406, 2, 0, 0);
        o->state = 0x1f;
        break;
    case 0x384:
        o->state++;
        break;
    case 0x385:
        sub_0229dc48(o);
        o->state++;
        return;
    case 0x386:
        sub_022a076c();
        sub_020823d8(g_022A4880.p14);
        g_022A4880.p14 = 0;
        return;
    }
    sub_0205b154(g_022A4880.h0, g_022A4880.h4);
    sub_0205b1a4(100, 100);
    sub_0205b1ec(o->h5c);
    sub_0229fd60(o);
    sub_0229feac();
    sub_022a0210(o);
    sub_022a0014(o);
    sub_0229f820(o);
}
