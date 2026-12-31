#include "types.h"
#include "nitro_hwreg.h"

typedef volatile u16 vu16;
typedef volatile u32 vu32;

typedef struct Ov03Lt14D994 {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 w0c[2];
    u8 pad14[0x18 - 0x14];
    u32 arr18[7];
    u32 w34;
    u32 w38;
    u32 w3c;
    u8 b40;
} Ov03Lt14D994;

extern u8 *data_02253AF4;
extern u8 data_02253AE8;
extern u8 data_02250D80[];
extern u8 data_02003688[];
extern u8 data_0223ACD4[];
extern u8 data_0223BA8C[];
extern u8 data_02241F0C[];
extern u8 data_0223ECF4[];
extern u8 data_02241258[];
extern u8 data_02241A08[];

s32 sub_0224aecc(s32);
void sub_0224cc48(s32, s32);
void sub_0224c4b8(s32);
void sub_02243abc(void);
void sub_0224b1a0(s32);
void sub_0222fd60(void);
void sub_0222f998(void);
void sub_0224342c(void);
void sub_02249ee0(s32);
void sub_0222fcb8(void *, void *);
void sub_0224b9dc(s32, s32);
void sub_02233ab0(s32, s32);
void sub_02233aec(s32, s32);
void sub_02233b00(void *);
u8 *sub_02244ca8(void);
s32 sub_020a9688(void *);
void sub_02007528(u8 *, s32, u8);
void sub_02244768(s32);
void sub_0224bad4(void *);

void func_ov03_0223D994(void)
{
    Ov03Lt14D994 *g;
    u8 *p2;
    s32 i;
    s32 r4;

    if (sub_0224aecc(1) != 0) {
        return;
    }
    if (sub_0224aecc(0) != 0) {
        return;
    }

    g = (Ov03Lt14D994 *)data_02253AF4;
    sub_0224cc48(0, g->w0);
    g = (Ov03Lt14D994 *)data_02253AF4;
    sub_0224cc48(1, g->w3c);

    for (i = 0; i < 7; i++) {
        g = (Ov03Lt14D994 *)data_02253AF4;
        sub_0224c4b8(g->arr18[i]);
    }

    g = (Ov03Lt14D994 *)data_02253AF4;
    if (g->w34 != 0) {
        sub_0224c4b8(g->w34);
    }
    sub_02243abc();
    sub_0224b1a0(0);
    sub_0222fd60();
    g = (Ov03Lt14D994 *)data_02253AF4;
    if (g->b40 != 0x0c) {
        sub_0222f998();
    }
    sub_0224342c();
    g = (Ov03Lt14D994 *)data_02253AF4;
    sub_02249ee0(g->w8);

    for (i = 0; i < 2; i++) {
        g = (Ov03Lt14D994 *)data_02253AF4;
        sub_02249ee0(g->w0c[i]);
    }

    sub_0222fcb8(data_02250D80, data_02003688);
    sub_0224b9dc(1, 1);
    sub_0224b9dc(0, 0x1d);

    reg_G2_BG0OFS = 0;
    reg_G2_BG2OFS = 0;
    reg_G2_BG2CNT = (u16)((reg_G2_BG2CNT & 0x43) | 0xe10);

    g = (Ov03Lt14D994 *)data_02253AF4;
    switch (g->b40) {
    case 0:
    case 1:
        sub_02233ab0(g->b40, 0);
        sub_02233aec(2, 0);
        sub_02233b00(data_0223ACD4);
        break;
    case 4:
    case 5:
    case 6:
    case 9:
    case 10:
        r4 = g->b40 - 4;
        if (g->b40 >= 9) {
            r4 -= 2;
        }
        sub_02233aec(2, 0);
        sub_02233ab0(r4, 0);
        sub_02233b00(data_0223BA8C);
        break;
    case 11:
        p2 = sub_02244ca8();
        p2[0xd0] = (u8)sub_020a9688(p2 + 0xf0);
        if (p2[0xf5] != 0) {
            sub_02007528(p2 + 0xc0, 0, 4);
            sub_02007528(p2 + 0xc4, 0, 4);
            sub_02007528(p2 + 0xf0, 0, 4);
            p2[0xd0] = 0;
        }
        if (p2[0xf6] != 0) {
            sub_02007528(p2 + 0xc8, 0, 8);
        }
        sub_02233aec(2, 0);
        sub_02233ab0(0, 0);
        sub_02233b00(data_02241F0C);
        break;
    case 12:
        sub_02233aec(0, 0);
        sub_02233b00(data_0223ECF4);
        break;
    case 13:
        if (data_02253AE8 == 0) {
            sub_02233aec(2, 1);
            sub_02233b00(data_02241258);
            break;
        }
        sub_02244768(sub_02244ca8()[0xf4]);
        sub_02233aec(0, 1);
        sub_02233b00(data_02241A08);
        break;
    default:
        break;
    }

    sub_0224bad4(&data_02253AF4);
}
