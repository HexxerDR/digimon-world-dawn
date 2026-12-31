#include "types.h"

/* Battle main state machine (task->b1D): start/result screens, EXP and level-up counting, teardown. */

typedef union S32h022444F4 {
    long w;
    struct {
        u16 lo;
        s16 hi;
    } h;
} S32h022444F4;

typedef struct Hdr022444F4 {
    u16 w;
    u16 h;
    u8 pad4[8];
    void *unkC;
} Hdr022444F4;

typedef struct Bg022444F4 {
    long res[3];
    Hdr022444F4 *out[3];
    u8 colors[0x200];
    u16 unk218;
    u16 unk21A;
} Bg022444F4;

typedef struct Unit022444F4 {
    s8 unk0;
    u8 unk1;
    u8 pad2[2];
    long unk4;
    long species;
    u8 flags;
    u8 unkD;
    u8 level;
    u8 padF;
    long unk10;
    long hp;
    u8 pad18[0xD8 - 0x18];
} Unit022444F4;

typedef struct Txt022444F4 {
    u8 pad0[0x12];
    s16 unk12;
    s16 unk14;
    u8 pad16[6];
    long unk1C;
    long unk20;
    u8 pad24[4];
} Txt022444F4;

typedef struct Tmpl022444F4 {
    s16 x;
    s16 y;
    u8 pad4[0x28];
} Tmpl022444F4;

typedef struct Btl022444F4 {
    u8 pad0[0x18];
    Bg022444F4 bgMain[4];
    u8 pad888[4];
    Bg022444F4 bg[9];
    u8 pad1B88[0x2C70 - 0x1B88];
    Unit022444F4 units[12];
    u8 pad3690[0x386C - 0x3690];
    s8 s386C[6];
    u8 pad3872[0x3EC6 - 0x3872];
    s8 s3EC6;
    u8 pad3EC7;
    u16 h3EC8;
    u8 pad3ECA[0x3F0D - 0x3ECA];
    u8 u3F0D;
    u8 pad3F0E[0x486F - 0x3F0E];
    u8 u486F;
    u8 pad4870[0x4E94 - 0x4870];
    Txt022444F4 texts[56];
    u8 pad5754[0x703D - 0x5754];
    u8 u703D;
    u8 pad703E[0x711C - 0x703E];
    long expGain[8];
    s16 h713C;
    u16 h713E[5];
    u8 pad7148[0x7170 - 0x7148];
    long w7170;
    long w7174;
    long w7178[6];
    u8 u7190[6];
    s8 s7196[6];
    s16 lvl[6][6];
    u8 u71E4;
    u8 u71E5;
    s8 s71E6;
    u8 u71E7;
    long w71E8[3];
    s8 s71F4[3];
} Btl022444F4;

typedef struct G022444F4 {
    Btl022444F4 *b;
} G022444F4;

typedef struct Task022444F4 {
    u8 pad0[0x1C];
    u8 b1C;
    u8 b1D;
    u8 pad1E[0x44 - 0x1E];
    u8 b44;
    u8 pad45[3];
    long w48;
} Task022444F4;

typedef struct Par022444F4 {
    u8 layer;
    u8 unk1;
    u16 pal;
    u16 unk4;
    s16 x0;
    s16 y0;
    s16 unkA;
    s16 unkC;
    s16 x1;
    s16 y1;
    u8 pad12[2];
    void *data;
    u16 w;
    u16 h;
} Par022444F4;

typedef struct Cfg022444F4 {
    u16 f0;
    long f4;
    long f8;
    u8 fc;
    long f10;
    long f14;
    long f18;
    long f1c;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    long f2c;
} Cfg022444F4;

typedef struct Spr022444F4 {
    u8 pad0[0x7A];
    s16 h7A;
    u8 pad7C[8];
    s16 h84;
} Spr022444F4;

typedef struct Ent022444F4 {
    s8 unk0;
    s8 unk1;
} Ent022444F4;

typedef struct Tsk022444F4 {
    u8 pad0[0x18];
    long unk18;
} Tsk022444F4;

extern G022444F4 data_02254440;
extern Tsk022444F4 data_0218A870;
extern s16 data_0225448C[][2];
extern s16 data_02254638[][2];
extern const u16 data_0225455C[];
extern Tmpl022444F4 data_02254E20[];
extern Tmpl022444F4 data_0225505C[];

#define B (data_02254440.b)

extern void sub_0204bf00(void);
extern void sub_02049d94(long, long, long, long);
extern void sub_02049e24(long, long, long, long);
extern void sub_02059024(long, u8);
extern void sub_021fecb8(long, long);
extern void sub_0222cbd0(u8, u16);
extern void sub_0204becc(long);
extern void sub_02251444(void);
extern void sub_0204f2b0(long);
extern void sub_02228d14(Bg022444F4 *);
extern void sub_0204b934(u8, u16);
extern void sub_0204b99c(u8, u16);
extern void sub_0204a984(u8, long, long, long, long, long);
extern void sub_0204a8e0(u8, long, long, long, long, long);
extern void sub_0222f240(void);
extern void sub_021fd070(long);
extern void sub_021fd194(void);
extern void sub_0222ea80(void);
extern void sub_0222e09c(void);
extern void sub_0222e108(u8);
extern Ent022444F4 *sub_02059764(u8);
extern void sub_02059e38(s8);
extern void sub_0222d4d8(void);
extern void *sub_02058e64(long);
extern void sub_02058dcc(long);
extern long sub_0224b5c8(Btl022444F4 *);
extern long sub_02055800(long);
extern long sub_020558d0(long, long);
extern void sub_020557e8(long, long *);
extern unsigned long sub_0205487c(void);
extern void sub_0224b6d4(Btl022444F4 *);
extern void sub_0202a610(long);
extern void sub_02228cd0(long, Bg022444F4 *);
extern u16 sub_0204a368(long, long, Hdr022444F4 *);
extern u16 sub_0204a32c(long, long, Hdr022444F4 *);
extern unsigned long sub_0207e2e4(long, Hdr022444F4 *);
extern void sub_0204cbb4(long, unsigned long, void *);
extern void sub_0204cba0(long, unsigned long, void *);
extern void sub_0204a3d0(Par022444F4 *);
extern void sub_0204a3a4(Par022444F4 *);
extern void sub_0204b64c(long, s16, s16);
extern void sub_0206018c(void);
extern void sub_020603f0(void);
extern long sub_02030698(long);
extern long sub_02060a74(u16, s16, s16, u16);
extern Spr022444F4 *sub_02062370(long);
extern void sub_02066c44(long);
extern void sub_02062b9c(Spr022444F4 *, long);
extern void sub_0204c98c(long, long, s16);
extern void sub_0204c214(void);
extern void sub_0222cb8c(Tmpl022444F4 *, Txt022444F4 *);
extern void sub_02051330(Txt022444F4 *);
extern u16 *sub_0203d76c(long);
extern void sub_02052a0c(Txt022444F4 *, void *, long, long);
extern void sub_02052474(s16, s16, Txt022444F4 *);
extern void sub_0203d86c(long, long, u16 *, long);
extern void sub_02058b9c(u16, s16, s16, u16, long, long);
extern void sub_02058eb8(long);
extern void sub_020590cc(long, u16);
extern long sub_0206ea90(u16);
extern void *sub_0203d528(s16);
extern void sub_0207d2d0(long);
extern void sub_0207d2f8(long);
extern void sub_0222ad84(long, long, long, long);
extern void sub_0222add0(long, long, long, long);
extern void sub_0222cdf8(long, u16);
extern unsigned long sub_02080abc(void);
extern long sub_0202bf7c(u16);
extern void sub_0204bfc4(void);
extern void sub_02051bc4(Txt022444F4 *);
extern long sub_0204edbc(long, long, s8);
extern void sub_02067828(void);
extern void sub_0204e82c(long, long);
extern long *sub_0205adf0(long);
extern void sub_0204e89c(long *, long, long, long);
extern u8 sub_0204f510(Cfg022444F4 *);
extern void sub_0204cd5c(long, long, u16, s16, s16);
extern void sub_0204cdb4(long, long, u16, s16, s16);
extern void sub_02055b1c(long, s16 *);
extern long sub_02055848(long, u8);
extern long sub_0204a05c(long);
extern void sub_0205167c(Txt022444F4 *);
extern void sub_02058f3c(long, s16, s16);
extern void sub_02058f78(long, long, S32h022444F4, S32h022444F4, u16, u16);
extern void sub_022465e8(long);
extern void sub_020823e8(long);
extern void sub_0207ac0c(void);
extern void sub_0207ac30(void);
extern void sub_02061c88(void);
extern void sub_02060524(void);
extern void sub_02069fc8(long);
extern void sub_02069dc8(long);
extern void sub_02067c30(void);
extern void sub_0204f99c(u8);
extern void sub_0204f208(long);
extern void sub_0204f25c(long);
extern void sub_0203d3dc(void);
extern void sub_02246d8c(void);
extern void sub_0204f4dc(void);
extern void sub_02247174(void);

static inline BOOL inl_022444F4(void)
{
    return (sub_0205487c() & 2) == 0;
}

void func_ov02_022444F4(Task022444F4 *o)
{
    u16 buf[10];
    Par022444F4 p;
    Cfg022444F4 c;
    S32h022444F4 xa;
    S32h022444F4 ya;
    S32h022444F4 yb;
    S32h022444F4 xb;
    Btl022444F4 *b;
    u8 cnt;
    Bg022444F4 *bg;
    Unit022444F4 *u;
    Spr022444F4 *q;
    Txt022444F4 *t;
    long i;
    long j;
    long idx;
    long r;
    long rem;
    u8 n2;
    Tmpl022444F4 *tm;
    u16 a;
    u16 f;
    s16 x;
    s16 y;

    switch (o->b1D) {
    case 0:
        for (i = 0; i < 8; i++) {
            B->expGain[i] = 0;
        }
        for (i = 0; i <= 5; i++) {
            B->u7190[i] = 0;
            B->s7196[i] = 0;
        }
        for (i = 0; i < 3; i++) {
            B->s71F4[i] = -1;
        }
        B->h713C = B->w7170 = 0;
        for (i = 0; i < 5; i++) {
            B->h713E[i] = 0xFFFF;
        }
        if (B->u703D == 1) {
            sub_0204bf00();
            sub_02049d94(1, 0, 2, 3);
            sub_02059024(0x2B, 1);
            sub_021fecb8(3, 0);
            sub_0222cbd0(0, 0);
            o->w48 = 0xB4;
            o->b1D = 8;
            break;
        }
        if (B->s3EC6 <= 5 && B->h3EC8 == 0xFFFF && B->u3F0D == 7) {
            sub_0204bf00();
            o->w48 = 0x1E;
            o->b1D = 8;
            break;
        }
        sub_0204becc(0x20);
        sub_02251444();
        sub_0204f2b0(2);
        sub_0204f2b0(3);
        sub_0204f2b0(4);
        bg = &B->bg[0];
        sub_02228d14(bg);
        sub_0204b934(1, bg->unk218);
        bg = &B->bg[1];
        sub_02228d14(bg);
        sub_0204b934(0, bg->unk218);
        bg = &B->bg[2];
        sub_02228d14(bg);
        sub_0204b934(1, bg->unk218);
        bg = &B->bg[3];
        sub_02228d14(bg);
        sub_0204b934(1, bg->unk218);
        bg = &B->bg[7];
        sub_02228d14(bg);
        sub_0204b934(1, bg->unk218);
        bg = &B->bg[8];
        sub_0204b99c(2, bg->unk218);
        bg = &B->bgMain[3];
        sub_0204b99c(3, bg->unk218);
        sub_0204a984(0, 0, 0, 0x20, 0x18, 0);
        sub_0204a984(1, 0, 0, 0x20, 0x18, 0);
        sub_0204a984(3, 0, 0, 0x20, 0x18, 0);
        sub_0222f240();
        B->u486F = 1;
        sub_021fd070(0);
        sub_021fd070(0x40);
        sub_021fd194();
        B->u71E4 = 0;
        sub_0222ea80();
        sub_0222e09c();
        for (i = 4; i >= 0; i--) {
            sub_0222e108(i);
        }
        for (i = 0; i < 8; i++) {
            sub_02059e38(sub_02059764(i)->unk1);
        }
        sub_0222d4d8();
        for (i = 0; i < 0x100; i++) {
            if (sub_02058e64(i) != 0) {
                sub_02058dcc(i);
            }
        }
        if (B->s3EC6 > 5 || B->h3EC8 != 0xFFFF || B->u3F0D != 7) {
            B->w7174 = sub_0224b5c8(B);
            cnt = 0;
            for (i = 0; i <= 5; i++) {
                idx = B->s386C[i];
                if (idx != -1) {
                    u = &B->units[idx];
                    B->w7178[cnt] = sub_02055800(u->unk4);
                    if (u->hp > 0) {
                        B->u7190[cnt] = sub_020558d0(u->unk4, B->w7174);
                        if (B->u7190[cnt] != 0) {
                            B->s7196[cnt] = 1;
                        }
                        sub_020557e8(u->unk4, B->expGain);
                    }
                    cnt++;
                }
                for (j = 0; j < 6; j++) {
                    B->lvl[i][j] = 0;
                }
            }
            if (inl_022444F4()) {
                sub_0224b6d4(B);
            }
        }
        o->b1D = 1;
        break;
    case 1:
        sub_0202a610(1);
        o->b1D = 2;
        break;
    case 2:
        b = B;
        bg = &b->bg[5];
        sub_02228cd0(0x13, bg);
        bg->unk218 = sub_0204a368(0, -1, bg->out[1]);
        r = sub_0207e2e4(b->bg[5].res[0], bg->out[0]);
        sub_0204cbb4(0xF0, (unsigned long)r >> 1, bg->out[0]->unkC);
        p.layer = 0;
        p.pal = bg->unk218;
        p.unk4 = 0xF;
        p.x0 = 0;
        p.y0 = 0;
        p.unkA = 0;
        p.unkC = 0;
        p.x1 = 0x20;
        p.y1 = 0x19;
        p.data = &bg->out[2]->unkC;
        p.w = 0x40;
        p.h = 0x20;
        sub_0204a3d0(&p);
        sub_0204b64c(0, 0, 0);
        b = B;
        bg = &b->bg[6];
        sub_02228cd0(0x15, bg);
        bg->unk218 = sub_0204a32c(1, -1, bg->out[1]);
        r = sub_0207e2e4(b->bg[6].res[0], bg->out[0]);
        sub_0204cba0(0xF0, (unsigned long)r >> 1, bg->out[0]->unkC);
        p.layer = 1;
        p.pal = bg->unk218;
        p.unk4 = 0xF;
        p.x0 = 0;
        p.y0 = 0;
        p.unkA = 0;
        p.unkC = 0;
        p.x1 = 0x20;
        p.y1 = 0x19;
        p.data = &bg->out[2]->unkC;
        p.w = 0x40;
        p.h = 0x20;
        sub_0204a3a4(&p);
        if (o->b44 == 1) {
            sub_0206018c();
        }
        sub_020603f0();
        sub_02049d94(0, 1, 2, 3);
        sub_02049e24(1, 0, 2, 3);
        n2 = 0;
        cnt = 0;
        for (i = 0; i <= 5; i++) {
            idx = B->s386C[i];
            if (idx == -1) {
                break;
            }
            u = &B->units[idx];
            if (cnt <= 2) {
                B->w71E8[cnt] = sub_02060a74(sub_02030698(u->species), data_0225448C[cnt][0], data_0225448C[cnt][1], cnt + 2);
                q = sub_02062370(B->w71E8[cnt]);
                q->h84 = 1;
                if (u->hp <= 0) {
                    sub_02066c44(B->w71E8[cnt]);
                    sub_02062b9c(q, 0x15);
                    sub_0204c98c(((cnt + 2) << 4) + 0x900, 0x10, -11);
                    sub_0204c214();
                }
            }
            t = &B->texts[n2 * 3];
            tm = data_0225505C + (n2 * 3);
            sub_0222cb8c(tm, t);
            sub_02051330(t);
            sub_02052a0c(t, sub_0203d76c(u->unk4), 0, 0x270F);
            sub_02052474(tm->x, tm->y, t);
            t = &B->texts[n2 * 3 + 1];
            tm = &data_0225505C[n2 * 3 + 1];
            sub_0222cb8c(tm, t);
            sub_02051330(t);
            if (B->w7178[cnt] <= 0) {
                buf[0] = 0xFFEE;
                sub_0203d86c(u->level, 2, &buf[1], 0);
                if (buf[2] == 0xFFFF) {
                    buf[3] = 0xFFFF;
                    buf[2] = 0xFFEE;
                } else {
                    buf[3] = 0xFFEE;
                    buf[4] = 0xFFFF;
                }
            } else {
                sub_0203d86c(u->level, 2, buf, 0);
            }
            sub_02052a0c(t, buf, 0, 0x270F);
            sub_02052474(tm->x, tm->y, t);
            t = &B->texts[n2 * 3 + 2];
            tm = &data_0225505C[n2 * 3 + 2];
            sub_0222cb8c(tm, t);
            sub_02051330(t);
            if (B->w7178[cnt] <= 0) {
                buf[0] = 0xFFEE;
                buf[1] = buf[2] = buf[3] = buf[4] = buf[5] = 0x18;
                buf[6] = 0xFFEE;
                buf[7] = 0xFFFF;
            } else {
                sub_0203d86c(B->w7178[cnt], 5, buf, 0);
            }
            sub_02052a0c(t, buf, 0, 0x270F);
            sub_02052474(tm->x, tm->y, t);
            n2++;
            sub_02058b9c(0x96, data_02254638[cnt][0], data_02254638[cnt][1], 5, 0, cnt + 0x80);
            sub_02058eb8(cnt + 0x80);
            sub_02059024(cnt + 0x80, 1);
            cnt++;
        }
        sub_02058b9c(0x97, 0x10, 0x10, 0xF, 0, 0);
        sub_02058eb8(0);
        sub_020590cc(0, 0);
        cnt = 0;
        for (i = 0; i < 8; i++) {
            if (B->expGain[i] > 0) {
                sub_02058b9c(data_0225455C[i], 0x10, (cnt << 4) + 0x20, 0xF, 0, cnt + 1);
                sub_02058eb8(cnt + 1);
                tm = &data_02254E20[cnt];
                t = &B->texts[cnt + 0x12];
                sub_0222cb8c(tm, t);
                sub_02051330(t);
                buf[0] = 0;
                sub_0203d86c(B->expGain[i], 5, &buf[1], 0);
                for (j = 1; j < 6; j++) {
                    if (buf[j] != 0) {
                        *(&buf[j] - 1) = 0x17;
                        break;
                    }
                }
                sub_02052a0c(t, buf, 0, 0x270F);
                sub_02052474(tm->x, tm->y, t);
                cnt++;
                if (cnt >= 5) {
                    break;
                }
            }
        }
        t = &B->texts[0x17];
        tm = &data_02254E20[5];
        sub_0222cb8c(tm, t);
        sub_02051330(t);
        buf[0] = 0;
        sub_0203d86c(B->w7174, 6, &buf[1], 0);
        for (j = 1; j < 7; j++) {
            if (buf[j] != 0) {
                (buf - 1)[j] = 0x17;
                break;
            }
        }
        sub_02052a0c(t, buf, 0, 0x270F);
        sub_02052474(tm->x, tm->y, t);
        sub_02058b9c(0x97, 0xA0, 0x10, 0xF, 0, 6);
        sub_02058eb8(6);
        sub_020590cc(6, 1);
        t = &B->texts[0x18];
        tm = &data_02254E20[6];
        sub_0222cb8c(tm, t);
        sub_02051330(t);
        buf[0] = 0;
        sub_0203d86c(B->h713C, 5, &buf[1], 0);
        for (j = 1; j < 6; j++) {
            if (buf[j] != 0) {
                (buf - 1)[j] = 0x17;
                break;
            }
        }
        sub_02052a0c(t, buf, 0, 0x270F);
        sub_02052474(tm->x, tm->y, t);
        sub_02058b9c(0x97, 0xA0, 0x30, 0xF, 0, 8);
        sub_02058eb8(8);
        sub_020590cc(8, 3);
        for (i = 0; i < 5; i++) {
            if (B->h713E[i] == 0xFFFF) {
                break;
            }
            r = sub_0206ea90(B->h713E[i]);
            if (r == 0) {
                a = 0x200;
                f = 0;
            } else if (r == 1) {
                a = 0x200;
                f = 1;
            } else if (r == 2) {
                a = 0x200;
                f = 2;
            } else {
                a = 0x201;
                f = 0;
            }
            sub_02058b9c(a, 0xA0, i * 0x10 + 0x40, 3, 0, i + 9);
            sub_02058eb8(i + 9);
            sub_020590cc(i + 9, f);
            t = B->texts + (i + 0x1A);
            tm = data_02254E20 + (i + 8);
            sub_0222cb8c(tm, t);
            sub_02051330(t);
            sub_02052a0c(t, sub_0203d528(B->h713E[i]), 0, 0x270F);
            sub_02052474(tm->x, tm->y, t);
        }
        sub_0207d2d0(0);
        sub_0207d2f8(1);
        sub_0222ad84(2, 0x38, 0x10, 2);
        sub_0222add0(1, 0x34, 0x10, 4);
        o->b1D = 3;
        o->w48 = 0x3C;
        break;
    case 3:
        if (--o->w48 > 0) {
            if (o->w48 == 0x38) {
                cnt = 0;
                for (i = 0; i <= 5; i++) {
                    idx = B->s386C[i];
                    if (idx != -1) {
                        u = &B->units[idx];
                        if (cnt <= 2 && u->hp <= 0) {
                            sub_0204c98c(((cnt + 2) << 4) + 0x900, 0x10, -11);
                            sub_0204c214();
                        }
                        cnt++;
                    }
                    if (cnt >= 2) {
                        break;
                    }
                }
            }
            break;
        }
        o->b1D = 4;
        sub_02058b9c(0x95, 0xB8, 0, 0xF, 0, 0xE);
        sub_02058eb8(0xE);
        sub_0222cdf8(0x32, 0);
    case 4:
        if ((sub_02080abc() & 0x201) || sub_0202bf7c(0xE) == 1) {
            sub_0204bfc4();
            if (B->w7174 <= 0) {
                cnt = 0;
                for (i = 0; i <= 5; i++) {
                    idx = B->s386C[i];
                    if (idx != -1) {
                        if (B->s7196[cnt] > 0) {
                            for (j = 0x12; j <= 0x1E; j++) {
                                sub_02051bc4(&B->texts[j]);
                            }
                            sub_0204a8e0(0, 0, 0, 0x20, 0x18, 0);
                            for (j = 0; j <= 0xD; j++) {
                                sub_02058dcc(j);
                            }
                            bg = &B->bg[6];
                            sub_02228d14(bg);
                            sub_0204b99c(1, bg->unk218);
                            sub_0204a8e0(1, 0, 0, 0x20, 0x18, 0);
                            sub_0204edbc(1, 2, 0xD);
                            sub_0204edbc(4, 3, 0xE);
                            sub_0204edbc(5, 4, 0xC);
                            sub_02067828();
                            sub_0204e82c(0, 1);
                            sub_0204e89c(sub_0205adf0(0x17), 0xF, -1, 0xF);
                            c.f0 = 0;
                            c.f4 = c.f8 = 0;
                            c.f10 = c.f14 = 0;
                            c.f28 = 0;
                            c.f2c = 0;
                            c.f20 = c.f22 = c.f24 = c.f26 = 0;
                            c.fc = 0xF;
                            c.f18 = 0x20;
                            c.f1c = 0x18;
                            B->u71E7 = sub_0204f510(&c);
                            sub_0222cdf8(9, 0);
                            B->u71E5 = 0;
                            B->s71E6 = idx;
                            o->b1D = 5;
                            break;
                        }
                        cnt++;
                    }
                }
                if (i <= 5) {
                    break;
                }
                sub_0204cd5c(0, 0x100, 0, 0, 4);
                sub_0204cd5c(0x900, 0x100, 0, 0, 4);
                sub_0204cd5c(0xA00, 0x800, 0, 0, 4);
                sub_0204cdb4(0, 0x100, 0, 0, 4);
                sub_0204cdb4(0x900, 0x100, 0, 0, 4);
                sub_0204cdb4(0xA00, 0x800, 0, 0, 4);
                o->w48 = 0x3C;
                o->b1D = 7;
                break;
            }
            sub_0204bfc4();
            cnt = 0;
            for (i = 0; i <= 5; i++) {
                idx = B->s386C[i];
                if (idx != -1) {
                    u = &B->units[idx];
                    if (u->hp > 0) {
                        rem = B->w7174;
                        for (j = 0; j < B->u7190[cnt]; j++) {
                            u->level++;
                            sub_02055b1c(u->unk4, B->lvl[cnt]);
                            rem -= B->w7178[cnt];
                            B->w7178[cnt] = sub_02055848(u->unk4, u->level);
                        }
                        if (B->w7178[cnt] > 0) {
                            B->w7178[cnt] -= rem;
                            if (B->w7178[cnt] < 0) {
                                B->w7178[cnt] = 0;
                            }
                        }
                        if (B->u7190[cnt] != 0) {
                            t = &B->texts[cnt * 3 + 1];
                            tm = &data_0225505C[cnt * 3 + 1];
                            t->unk1C = sub_0204a05c((t->unk12 * t->unk14) << 5);
                            t->unk20 = sub_0204a05c((t->unk12 * t->unk14) << 1);
                            sub_0205167c(t);
                            if (B->w7178[cnt] <= 0) {
                                buf[0] = 0xFFEE;
                                sub_0203d86c(u->level, 2, &buf[1], 0);
                                if (buf[2] == 0xFFFF) {
                                    buf[3] = 0xFFFF;
                                    buf[2] = 0xFFEE;
                                } else {
                                    buf[3] = 0xFFEE;
                                    buf[4] = 0xFFFF;
                                }
                            } else {
                                sub_0203d86c(u->level, 2, buf, 0);
                            }
                            sub_02052a0c(t, buf, 0, 0x270F);
                            sub_02052474(tm->x, tm->y, t);
                            if (cnt <= 2) {
                                x = data_0225448C[cnt][0];
                                y = data_0225448C[cnt][1] - 0x10;
                            } else {
                                x = data_02254638[cnt][0] + 0x28;
                                y = data_02254638[cnt][1] + 0x10;
                            }
                            if (!(B->u71E4 & (1 << cnt))) {
                                sub_02058b9c(0x84, x, y, 6, 0, cnt + 0x86);
                                B->u71E4 |= 1 << cnt;
                                sub_02058eb8(cnt + 0x86);
                            } else {
                                sub_02058f3c(cnt + 0x86, x, y);
                            }
                            xa.w = 0;
                            ya.w = -0x4000;
                            sub_02058f78(0, cnt + 0x86, xa, ya, 0x1E, 0);
                            sub_0222cdf8(0x33, 0);
                            if (cnt <= 2) {
                                q = sub_02062370(B->w71E8[cnt]);
                                if (q->h7A != 0x11) {
                                    sub_02066c44(B->w71E8[cnt]);
                                    sub_02062b9c(q, 0x11);
                                }
                                B->s71F4[cnt] = 0x1E;
                            }
                        }
                        t = &B->texts[cnt * 3 + 2];
                        tm = &data_0225505C[cnt * 3 + 2];
                        t->unk1C = sub_0204a05c((t->unk12 * t->unk14) << 5);
                        t->unk20 = sub_0204a05c((t->unk12 * t->unk14) << 1);
                        sub_0205167c(t);
                        if (B->w7178[cnt] <= 0) {
                            buf[0] = 0xFFEE;
                            buf[1] = buf[2] = buf[3] = buf[4] = buf[5] = 0x18;
                            buf[6] = 0xFFEE;
                            buf[7] = 0xFFFF;
                        } else {
                            sub_0203d86c(B->w7178[cnt], 5, buf, 0);
                        }
                        sub_02052a0c(t, buf, 0, 0x270F);
                        sub_02052474(tm->x, tm->y, t);
                    }
                    cnt++;
                }
            }
            B->w7174 = 0;
            break;
        }
        if (B->w7174 > 0) {
            cnt = 0;
            for (i = 0; i <= 5; i++) {
                idx = B->s386C[i];
                if (idx == -1) {
                    break;
                }
                u = &B->units[idx];
                if (u->hp > 0 && B->w7178[cnt] > 0) {
                    B->w7178[cnt]--;
                    if (B->w7178[cnt] <= 0) {
                        if (B->u7190[cnt] != 0) {
                            u->level++;
                            sub_02055b1c(u->unk4, B->lvl[cnt]);
                            B->w7178[cnt] = sub_02055848(u->unk4, u->level);
                            B->u7190[cnt]--;
                            tm = &data_0225505C[cnt * 3 + 1];
                            t = &B->texts[cnt * 3 + 1];
                            t->unk1C = sub_0204a05c((t->unk12 * t->unk14) << 5);
                            t->unk20 = sub_0204a05c((t->unk12 * t->unk14) << 1);
                            sub_0205167c(t);
                            if (B->w7178[cnt] <= 0) {
                                buf[0] = 0xFFEE;
                                sub_0203d86c(u->level, 2, &buf[1], 0);
                                if (buf[2] == 0xFFFF) {
                                    buf[3] = 0xFFFF;
                                    buf[2] = 0xFFEE;
                                } else {
                                    buf[3] = 0xFFEE;
                                    buf[4] = 0xFFFF;
                                }
                            } else {
                                sub_0203d86c(u->level, 2, buf, 0);
                            }
                            sub_02052a0c(t, buf, 0, 0x270F);
                            sub_02052474(tm->x, tm->y, t);
                            if (cnt <= 2) {
                                x = data_0225448C[cnt][0];
                                y = data_0225448C[cnt][1] - 0x10;
                            } else {
                                x = data_02254638[cnt][0] + 0x28;
                                y = data_02254638[cnt][1] + 0x10;
                            }
                            if (!(B->u71E4 & (1 << cnt))) {
                                sub_02058b9c(0x84, x, y, 6, 0, cnt + 0x86);
                                B->u71E4 |= 1 << cnt;
                                sub_02058eb8(cnt + 0x86);
                            } else {
                                sub_02058f3c(cnt + 0x86, x, y);
                            }
                            xb.w = 0;
                            yb.w = -0x4000;
                            sub_02058f78(0, cnt + 0x86, xb, yb, 0x1E, 0);
                            sub_0222cdf8(0x33, 0);
                            if (cnt <= 2) {
                                q = sub_02062370(B->w71E8[cnt]);
                                if (q->h7A != 0x11) {
                                    sub_02066c44(B->w71E8[cnt]);
                                    sub_02062b9c(q, 0x11);
                                }
                                B->s71F4[cnt] = 0x1E;
                            }
                        } else {
                            B->w7178[cnt] = 0;
                        }
                    }
                    t = &B->texts[cnt * 3 + 2];
                    tm = &data_0225505C[cnt * 3 + 2];
                    t->unk1C = sub_0204a05c((t->unk12 * t->unk14) << 5);
                    t->unk20 = sub_0204a05c((t->unk12 * t->unk14) << 1);
                    sub_0205167c(t);
                    if (B->w7178[cnt] <= 0) {
                        buf[0] = 0xFFEE;
                        buf[1] = buf[2] = buf[3] = buf[4] = buf[5] = 0x18;
                        buf[6] = 0xFFEE;
                        buf[7] = 0xFFFF;
                    } else {
                        sub_0203d86c(B->w7178[cnt], 5, buf, 0);
                    }
                    sub_02052a0c(t, buf, 0, 0x270F);
                    sub_02052474(tm->x, tm->y, t);
                }
                cnt++;
            }
            B->w7174--;
            if (B->w7174 == 0) {
                sub_0204bfc4();
            }
        }
        break;
    case 5:
        sub_022465e8(B->s71E6);
        o->b1D = 6;
    case 6:
        if ((sub_02080abc() & 0x201) || sub_0202bf7c(0xE) == 1) {
            sub_0204bfc4();
            cnt = 0;
            for (i = 0; i <= 5; i++) {
                idx = B->s386C[i];
                if (idx != -1) {
                    if (B->s7196[cnt] > 0) {
                        sub_0222cdf8(9, 0);
                        sub_022465e8(idx);
                        break;
                    }
                    cnt++;
                }
            }
            if (i <= 5) {
                break;
            }
            sub_0204cd5c(0, 0x100, 0, 0, 4);
            sub_0204cd5c(0x900, 0x100, 0, 0, 4);
            sub_0204cd5c(0xA00, 0x800, 0, 0, 4);
            sub_0204cdb4(0, 0x100, 0, 0, 4);
            sub_0204cdb4(0x900, 0x100, 0, 0, 4);
            sub_0204cdb4(0xA00, 0x800, 0, 0, 4);
            o->w48 = 0x3C;
            o->b1D = 7;
        }
        break;
    case 7:
        if (--o->w48 > 0) {
            break;
        }
        sub_020823e8(data_0218A870.unk18);
        cnt = 0;
        for (i = 0; i <= 5; i++) {
            if (B->s386C[i] == -1) {
                break;
            }
            if (sub_02058e64(cnt + 0x80) != 0) {
                sub_02058dcc(cnt + 0x80);
            }
            cnt++;
        }
        for (i = 0; i <= 0xD; i++) {
            sub_02058dcc(i);
        }
        sub_0207ac0c();
        sub_0207ac30();
        sub_02061c88();
        sub_02060524();
        if (B->u71E5 == 1) {
            sub_02069fc8(0);
            sub_02069fc8(1);
            sub_02069dc8(0);
            sub_02069dc8(1);
            sub_02067c30();
            sub_0204f99c(B->u71E7);
            sub_0204f208(1);
            sub_0204f208(4);
            sub_0204f208(5);
        } else {
            bg = &B->bg[6];
            sub_02228d14(bg);
            sub_0204b99c(1, bg->unk218);
            sub_0204a8e0(1, 0, 0, 0x20, 0x18, 0);
        }
        bg = &B->bg[5];
        sub_02228d14(bg);
        sub_0204b99c(0, bg->unk218);
        for (i = 0; i < 0x38; i++) {
            sub_02051bc4(&B->texts[i]);
        }
        sub_0204f208(0);
        sub_0204f208(2);
        sub_0204f208(1);
        sub_0204f25c(0);
        sub_0204f25c(2);
        sub_0204f25c(1);
        sub_0204f25c(4);
        sub_0204f25c(5);
        sub_0203d3dc();
        sub_02246d8c();
        sub_0204f4dc();
        o->b1C = 0x12;
        break;
    case 8:
        if (o->w48 > 0) {
            o->w48--;
            break;
        }
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xA00, 0x800, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xA00, 0x800, 0, 0, 4);
        o->w48 = 0x3C;
        o->b1D = 9;
        break;
    case 9:
        if (o->w48 > 0) {
            o->w48--;
            break;
        }
        sub_02247174();
        sub_02246d8c();
        o->b1C = 0x12;
        break;
    }

    for (i = 0; i < 3; i++) {
        if (B->s71F4[i] >= 0) {
            B->s71F4[i]--;
            if (B->s71F4[i] < 0) {
                q = sub_02062370(B->w71E8[i]);
                sub_02066c44(B->w71E8[i]);
                sub_02062b9c(q, 7);
            }
        }
    }
}
