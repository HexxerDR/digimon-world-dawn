#include "types.h"

typedef struct Box022A4FAC {
    u8 pad0[0x54];
    u16 ids[7];         /* 0x54 */
} Box022A4FAC;

typedef struct Menu022A4FAC {
    u8 pad0[0x5C];
    Box022A4FAC *box;   /* 0x5C */
    u16 state;          /* 0x60 */
    u16 h62;
    u8 pad64[2];
    u16 cursor;         /* 0x66 */
    u8 pad68[0xC];
    u16 ids[7];         /* 0x74 */
    u16 count;          /* 0x82 */
    u8 pad84[0xA];
    u16 step;           /* 0x8E */
    u8 b90;
    u8 b91;
} Menu022A4FAC;

extern u8 data_022AA55C[] __attribute__((aligned(4)));

void sub_0202e000(s32, s32, s32);
void sub_0202e088(s32, s32, s32);
void sub_0202e110(s32, s32, s32);
void sub_0202e1bc(s32, s32, s32);
void sub_0202d068(s32, s32, s32, s32, s32, s32, s32);
s32 sub_0202de1c(void);
s32 sub_0202cb34(void);
s32 sub_0204cf44(void);
u32 sub_0203d714(u8 *, s32);
void sub_020cc7e0(u16, s32);
void sub_020cc7b4(u16, u16);
void sub_020cc61c(void);
void sub_022a570c(Menu022A4FAC *);
void sub_022a5414(Menu022A4FAC *);
void sub_022a5808(Menu022A4FAC *, s32, s32);
void sub_022a590c(Menu022A4FAC *, s32);
void sub_022a5d94(Menu022A4FAC *, s32);
void sub_022a5c1c(Menu022A4FAC *, s32);
void sub_022a5bc0(Menu022A4FAC *);
void sub_022a5420(Menu022A4FAC *);
void sub_022a5a24(Menu022A4FAC *, s32);
s32 sub_022a662c(Menu022A4FAC *);
void sub_022a5ea4(Menu022A4FAC *);
void sub_022a542c(Menu022A4FAC *);


void func_ov13_022A4FAC(Menu022A4FAC *p)
{
    u32 i;
    s32 n, v;
    u32 a, b, c;

    switch (p->state) {
    case 0:
        n = 0;
        p->count = 0;
        for (i = 0; i < 7; i++) {
            if (p->box->ids[i] != 0xffff) {
                p->count++;
                p->ids[n] = p->box->ids[i];
                n++;
            }
        }
        if (p->count > 4) {
            p->step++;
            p->state = 2;
            break;
        }
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        sub_022a570c(p);
        sub_022a5414(p);
        p->state = 1;
        break;

    case 1:
        if (sub_0204cf44() == 0) {
            p->state = 4;
        }
        break;

    case 4:
        a = sub_0203d714(data_022AA55C, 0xb);
        b = sub_0203d714(data_022AA55C, 0x19);
        c = sub_0203d714(data_022AA55C, 0x1a);
        sub_0202d068(3, a, b, c, 0xb, 0xc, 0xf);
        p->state = 5;
        break;

    case 5:
        v = sub_0202de1c();
        if (v == -1) {
            break;
        }
        sub_0202cb34();
        if (v == 0) {
            p->state = 8;
        } else {
            p->state = 6;
        }
        break;

    case 6:
        a = sub_0203d714(data_022AA55C, 0xc);
        b = sub_0203d714(data_022AA55C, 0x1b);
        c = sub_0203d714(data_022AA55C, 0x1c);
        sub_0202d068(3, a, b, c, 0xb, 0xc, 0xf);
        p->state = 7;
        break;

    case 7:
        v = sub_0202de1c();
        if (v == -1) {
            break;
        }
        sub_0202cb34();
        if (v == 0) {
            p->state = 0xc;
        } else {
            p->state = 4;
        }
        break;

    case 8:
        sub_020cc7e0(0x1a, 1);
        sub_020cc7e0(0x1b, 1);
        sub_020cc7b4(0x1b, 0);
        sub_022a5808(p, p->cursor, 0);
        sub_022a590c(p, 0);
        sub_020cc7e0(0x24, 1);
        sub_020cc7e0(0x25, 1);
        sub_020cc7b4(0x24, 0);
        sub_020cc7b4(0x25, 2);
        p->b90 = 0;
        p->b91 = 0;
        p->h62 = 0;
        p->state = 9;
        sub_022a5a24(p, 0);
        /* fall through */
    case 9:
        if (sub_022a662c(p) == 0) {
            break;
        }
        p->state = 0xa;
        sub_022a5ea4(p);
        break;

    case 10:
        a = sub_0203d714(data_022AA55C, 0xd);
        b = sub_0203d714(data_022AA55C, 0x17);
        c = sub_0203d714(data_022AA55C, 0x18);
        sub_0202d068(3, a, b, c, 0xb, 0xc, 0xf);
        p->state = 0xb;
        break;

    case 11:
        v = sub_0202de1c();
        if (v == -1) {
            break;
        }
        sub_0202cb34();
        if (v == 0) {
            p->state = 0xc;
        } else {
            p->state = 8;
        }
        break;

    case 12:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        p->state = 0xd;
        break;

    case 13:
        if (sub_0204cf44() != 0) {
            break;
        }
        sub_022a5d94(p, 0);
        sub_022a5c1c(p, 0);
        sub_022a5bc0(p);
        sub_020cc7e0(0x1a, 0);
        sub_020cc7e0(0x1b, 0);
        sub_020cc7e0(0x24, 0);
        sub_020cc7e0(0x25, 0);
        sub_020cc7e0(0x26, 0);
        sub_020cc7e0(0x27, 0);
        p->step++;
        p->state = 2;
        sub_022a5420(p);
        break;

    default:
        break;
    }

    sub_020cc61c();
    sub_022a542c(p);
}
