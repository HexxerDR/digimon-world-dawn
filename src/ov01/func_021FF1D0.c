#include "types.h"

typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
} Pos021FF1D0;

typedef struct {
    u8 pad0[0x1c];
    s16 *w1c;
    u8 pad20[2];
    s16 h22;
    s16 h24;
} Scr021FF1D0;

extern Pos021FF1D0 data_02227BF4;

Scr021FF1D0 *sub_0208245c(void);
void sub_021fac48(u16, u16, u16);
void sub_021fac98(u16, u16, u16);
void sub_021face8(u16);
void sub_021fad2c(u16);
void sub_021fb6f8(u16, u16, s16, s16, s32, s32);
void sub_021fb938(u16, u16, s16, s16, s32, s32);
void sub_021ffc78(u16, u16, s16, s16, s32, s32);
void sub_021ffd5c(u16, u16, s16, s16, s32, s32);
s32 sub_021fc204(s16);
s32 sub_021fc238(s16);
s32 sub_021fffe8(s16);
s32 sub_021ffb94(void);
void sub_0204becc(s16);
void sub_0204bf00(void);
void sub_0204bfa4(s16);
void sub_0204bfc4(void);
void sub_021fc280(void);
void sub_021fc294(void);
void sub_0204b62c(s32, s32, s32);
void sub_0204b64c(s32, s32, s32);
void sub_0204c8ac(s16, s16, s16);
void sub_0204c1fc(void);
void sub_021ffa8c(s32, s32, s32);
void sub_021ff184(void);
s32 sub_0202eafc(s16);

s32 func_ov01_021FF1D0(void)
{
    Scr021FF1D0 *s;
    s32 t;
    u32 w;
    s32 n;

    s = sub_0208245c();

    switch (s->w1c[s->h22]) {
    case 0:
        sub_021fac48((u16)s->w1c[s->h22 + 1], (u16)s->w1c[s->h22 + 2], (u16)s->w1c[s->h22 + 3]);
        s->h22 += 4;
        return 0;

    case 1:
        sub_021fac98((u16)s->w1c[s->h22 + 1], (u16)s->w1c[s->h22 + 2], (u16)s->w1c[s->h22 + 3]);
        s->h22 += 4;
        return 0;

    case 2:
        sub_021face8((u16)s->w1c[s->h22 + 1]);
        s->h22 += 2;
        return 0;

    case 3:
        sub_021fad2c((u16)s->w1c[s->h22 + 1]);
        s->h22 += 2;
        return 0;

    case 4:
        sub_021fb6f8((u16)s->w1c[s->h22 + 1], (u16)s->w1c[s->h22 + 2], (u16)s->w1c[s->h22 + 3], (u16)s->w1c[s->h22 + 4], (u16)s->w1c[s->h22 + 5], (u16)s->w1c[s->h22 + 6]);
        s->h22 += 7;
        return 0;

    case 5:
        sub_021fb938((u16)s->w1c[s->h22 + 1], (u16)s->w1c[s->h22 + 2], (u16)s->w1c[s->h22 + 3], (u16)s->w1c[s->h22 + 4], (u16)s->w1c[s->h22 + 5], (u16)s->w1c[s->h22 + 6]);
        s->h22 += 7;
        return 0;

    case 6:
        sub_021ffc78((u16)s->w1c[s->h22 + 1], (u16)s->w1c[s->h22 + 2], (u16)s->w1c[s->h22 + 3], (u16)s->w1c[s->h22 + 4], (u16)s->w1c[s->h22 + 5], (u16)s->w1c[s->h22 + 6]);
        s->h22 += 7;
        return 0;

    case 7:
        sub_021ffd5c((u16)s->w1c[s->h22 + 1], (u16)s->w1c[s->h22 + 2], (u16)s->w1c[s->h22 + 3], (u16)s->w1c[s->h22 + 4], (u16)s->w1c[s->h22 + 5], (u16)s->w1c[s->h22 + 6]);
        s->h22 += 7;
        return 0;

    case 8:
        t = sub_021fc204(s->w1c[s->h22 + 1]);
        if (t != 0) {
            s->h22 += 2;
        }
        return 1;

    case 9:
        t = sub_021fc238(s->w1c[s->h22 + 1]);
        if (t != 0) {
            s->h22 += 2;
        }
        return 1;

    case 10:
        t = sub_021fffe8(s->w1c[s->h22 + 1]);
        if (t != 0) {
            s->h22 += 2;
        }
        return 1;

    case 11:
        s->h24++;
        if (s->h24 > s->w1c[s->h22 + 1]) {
            s->h22 += 2;
            s->h24 = 0;
        }
        return 1;

    case 12:
        sub_0204c8ac(0, 0x80, s->w1c[s->h22 + 1]);
        sub_0204c1fc();
        data_02227BF4.h6 = s->w1c[s->h22 + 1];
        s->h22 += 2;
        return 1;

    case 13:
        sub_021ffa8c(0, 0x80, s->w1c[s->h22 + 1]);
        s->h22 += 2;
        return 1;

    case 14:
        t = sub_021ffb94();
        if (t != 0) {
            s->h22++;
        }
        return 1;

    case 15:
        sub_0204becc(s->w1c[s->h22 + 1]);
        s->h22 += 2;
        return 0;

    case 16:
        sub_0204bf00();
        s->h22++;
        return 0;

    case 17:
        sub_0204bfa4(s->w1c[s->h22 + 1]);
        s->h22 += 2;
        return 0;

    case 18:
        sub_0204bfc4();
        s->h22++;
        return 0;

    case 19:
        sub_021fc280();
        s->h22++;
        return 0;

    case 20:
        sub_021fc294();
        s->h22++;
        return 0;

    case 21:
        data_02227BF4.h4 = s->w1c[s->h22 + 1];
        data_02227BF4.h8 = s->w1c[s->h22 + 2];
        sub_0204b62c(0, data_02227BF4.h4, data_02227BF4.h8);
        s->h22 += 3;
        return 1;

    case 22:
        data_02227BF4.h2 = s->w1c[s->h22 + 1];
        data_02227BF4.h0 = s->w1c[s->h22 + 2];
        sub_0204b64c(0, data_02227BF4.h4, data_02227BF4.h8);
        s->h22 += 3;
        return 1;

    case 23:
        data_02227BF4.h4 -= s->w1c[s->h22 + 1];
        data_02227BF4.h8 -= s->w1c[s->h22 + 2];
        sub_0204b62c(0, data_02227BF4.h4, data_02227BF4.h8);
        s->h22 += 3;
        return 1;

    case 24:
        data_02227BF4.h2 -= s->w1c[s->h22 + 1];
        data_02227BF4.h0 -= s->w1c[s->h22 + 2];
        sub_0204b64c(0, data_02227BF4.h2, data_02227BF4.h0);
        s->h22 += 3;
        return 1;

    case 25:
        data_02227BF4.h4 = 0;
        data_02227BF4.h8 = 0;
        sub_0204b62c(0, 0, 0);
        s->h22++;
        return 0;

    case 26:
        data_02227BF4.h2 = 0;
        data_02227BF4.h0 = 0;
        sub_0204b62c(0, 0, 0);
        s->h22++;
        return 0;

    case 27:
        s->h24++;
        if (s->h24 > 1) {
            sub_021fc280();
            s->h24 = 0;
            s->h22++;
            sub_021ff184();
        }
        return 1;

    case 28:
        w = s->w1c[s->h22 + 1] | (s->w1c[s->h22 + 2] << 16);
        s->h22 += (w >> 1) + 1;
        return 0;

    case 29:
        s->h22++;
        return 0;

    case 30:
        if ((u16)s->w1c[s->h22 + 2] != 0) {
            t = (sub_0202eafc(s->w1c[s->h22 + 1]) != 0);
        } else {
            if (sub_0202eafc(s->w1c[s->h22 + 1]) != 0) {
                t = 0;
            } else {
                t = 1;
            }
        }
        if (t != 0) {
            n = 5;
        } else {
            w = s->w1c[s->h22 + 3] | (s->w1c[s->h22 + 4] << 16);
            n = (w >> 1) + 3;
        }
        s->h22 += n;
        return 0;

    default:
        return 0;
    }
}
