#include "types.h"

typedef struct Ov17Ctl {
    u8 pad00[0x1c];
    s32 f1c;
    u16 h20;
    s16 h22;
    s32 f24;
    s32 f28;
    s32 arr2c[3];
    s16 h38;
    u8 pad3a[4];
    s16 h3e;
    s16 h40;
    s16 h42;
    s16 h44;
    s16 h46;
    s32 c48;
} Ov17Ctl;

typedef struct Ov17Blob {
    s16 h0;
    s16 h2;
    s32 w4;
    s32 w8;
    u8 b0c;
    u8 rest[0x30 - 0x0d];
} Ov17Blob;

typedef struct Ov17Ent {
    s16 x0;
    u8 pad2[6];
} Ov17Ent;

typedef struct Ov17R {
    u8 pad0[0xe];
    s16 x0e;
    s16 x10;
    s16 x12;
    s16 x14;
} Ov17R;

extern u8 data_022A7D30[];
extern u8 data_022A7D00[];
extern Ov17Ent D_022A7C8C[12];  /* 4 rows of 3 */

void *sub_0208245c(void);
void sub_0203d43c(void);
void sub_0204e82c(s32, s32);
void sub_0202a610(s32);
void sub_021fc2a8(void);
void sub_021fc63c(s32, s32);
void sub_02060440(s32);
void sub_0204edbc(s32, s32, s8);
void sub_0204a3fc(s32, void *);
s32 sub_0204b184(void *, s8, s32, s8, s32, s32, s32, s32, s32, s32);
s32 sub_0204e8d4(s32, s32, s8);
s32 sub_0204f510(void *);
void *sub_0204fbdc(s32);
void sub_0205014C(u16, s32, s32, s32, s32, s32, s32, s32, s32, s8);
s32 sub_02030698(s32);
void sub_02060f88(u16, s32, s32, u16, s32);
void sub_02066dcc(s32, u16);
void sub_022a6210(s32, u16, s32, s32, s32);
void sub_022a64a0(s32, s32);
void sub_0202e268(s32, s32);
void sub_0204cca4(s32, s32, s32, s32, s32);
void sub_021fd258(s32, s32);
void sub_022a6520(s32, s32, s32);
s32 sub_0204cf78(s32);

void func_ov17_022A5BC4(void)
{
    Ov17Ctl *o;
    u8 l48[0x18];
    Ov17Blob blob;
    s32 sb;
    s32 fp;
    s32 r8i;
    s32 r5;
    Ov17R *p;

    o = (Ov17Ctl *)sub_0208245c();
    if (o->h20 != 0) {
        o->h20--;
        return;
    }

    switch (o->f1c) {
    case 0:
        o->h46 = 0;
        o->h42 = 0;
        o->h44 = -1;
        o->h38 = -1;
        sub_0203d43c();
        sub_0204e82c(0, 1);
        sub_0202a610(2);
        sub_021fc2a8();
        sub_021fc63c(0x200, -1);
        sub_02060440(0x100);
        sub_0204edbc(1, -1, 0xf);
        sub_0204edbc(0, -1, 0xe);
        sub_0204edbc(5, -1, 0xf);
        o->f1c++;
        return;

    case 1:
        sub_0204a3fc(0xfa, l48);
        o->f24 = sub_0204b184(l48, 3, 0xffff, 0, 0, 0, 0x20, 0x18, 0, 0);
        o->h22 = (s16)sub_0204e8d4(0x102, -1, 5);
        blob = *(Ov17Blob *)data_022A7D30;
        blob.h0 = 0;
        blob.b0c = (u8)o->h22;
        o->f28 = sub_0204f510(&blob);
        for (sb = 0; sb < 3; sb++) {
            blob = *(Ov17Blob *)data_022A7D00;
            blob.b0c = (u8)o->h22;
            blob.w4 += sb * 10;
            o->arr2c[sb] = sub_0204f510(&blob);
            p = (Ov17R *)sub_0204fbdc(o->arr2c[sb]);
            sub_0205014C(0x93, p->x0e * 8 + 0x28, p->x10 * 8 + 0x18, 1, 0, 0x40, 1, 0, o->arr2c[sb], 0);
            sub_0205014C(0x93, p->x0e * 8 + 0x28, p->x10 * 8 + 0x18, 1, 0, 0x40, 1, 0, o->arr2c[sb], 1);
            sub_0205014C(0x1ef, p->x0e * 8 + 0x28, p->x10 * 8 + 0x18, 1, 0, 0x40, 1, 0, o->arr2c[sb], 2);
        }
        for (fp = 0; fp < 4; fp++) {
            for (r8i = 0; r8i < 3; r8i++) {
                sub_02060f88(sub_02030698(D_022A7C8C[fp * 3 + r8i].x0), 0x3e7, 0x3e7, (u16)(fp * 3 + r8i), fp * 3 + r8i);
                sub_02066dcc(fp * 3 + r8i, 0);
            }
        }
        o->f1c++;
        return;

    case 2:
        sub_022a6210(0, 0, 0, 0, 0);
        o->f1c++;
        return;

    case 3:
        sub_022a64a0(0, 0);
        sub_0202e268(0, 0x32);
        sub_0204cca4(0, 0x100, 0, 0, 4);
        sub_0204cca4(0x900, 0x100, 0, 0, 4);
        sub_0204cca4(0xa00, 0x300, 0, 0, 4);
        o->f1c++;
        return;

    case 4:
        if (sub_0204cf78(-1) != 0) o->f1c = 0x1f4;
        return;

    case 0x1f4:
        if (o->h3e == -1) return;
        o->h40 = o->h3e;
        sub_022a6210(o->h40, o->h42, 0, 0, 0);
        for (r5 = 0; r5 < 3; r5++) {
            sub_021fd258(r5, 0);
        }
        o->c48 = 0;
        o->f1c++;
        return;

    case 0x1f5:
        o->c48++;
        if (o->c48 <= 3) return;
        o->f1c++;
        return;

    case 0x1f6:
        sub_022a6520(o->h40, o->h42 & 2, 1);
        o->f1c++;
        return;

    case 0x1f7:
        sub_022a6520(o->h40, o->h42 & 1, 0);
        sub_022a6520(o->h40, o->h42 & 4, 2);
        o->h44 = o->h40;
        o->h46 = o->h42;
        o->h3e = -1;
        o->f1c = 0x1f4;
        return;

    case 10000:
        return;
    }
}
