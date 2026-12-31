#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u32 pad : 24;
    u32 a : 1;
    u32 b : 1;
    u32 c : 1;
    u32 d : 1;
    u32 e : 1;
} Bits02286FF4;

typedef struct {
    u8 a : 1;
    u8 b : 1;
    u8 c : 1;
    u8 d : 1;
    u8 e : 1;
} Flags02286FF4;

typedef struct {
    u8 pad0[0x10];
    Bits02286FF4 w10;
} Ent02286FF4;

typedef struct {
    u8 pad0[0x50];
    Ent02286FF4 *p50;
    s32 w54;
    u8 b58;
    u8 b59;
    u16 h5a;
} Res02286FF4;

typedef struct {
    u8 pad0[8];
    s16 h8;
    s16 ha;
} In02286FF4;

typedef struct {
    u8 pad0[0x38];
    In02286FF4 *p38;
    u8 pad1[0x50 - 0x3c];
    s32 w50;
    u8 pad2[0x87 - 0x54];
    u8 b87;
    u8 pad3[0x98 - 0x88];
    u16 h98;
} Obj02286FF4;

typedef struct {
    u8 b14;
    u8 pad15;
    u16 h16;
    u16 h18;
    u16 pad1a;
    s32 w1c;
    u16 h20;
    u16 h22;
    u16 h24;
    u16 h26;
    u16 h28;
    u16 h2a;
} Desc02286FF4;

extern s16 g_022A439C[];

void sub_022872a0(void);
void func_ov07_02287F24(void);
Res02286FF4 *func_02082478(s32);
Ent02286FF4 *sub_02032d88(u16);
s32 sub_0205f498(u16);
void sub_02002860(s32, s32, s32, s32, s32);
void sub_02287fc4(s32, s32, s32, s32, s32, s32);
void sub_020742d0(s32 *, u8, s32);
s32 sub_02032ae4(s32);
void sub_02072428(s32, Desc02286FF4 *);

void func_ov07_02286FF4(Obj02286FF4 *o)
{
    Desc02286FF4 x;
    s32 arr[3];
    Res02286FF4 *r;
    s32 i;
    s32 k;

    func_ov07_02287F24();
    o->p38->ha = 2;
    o->p38->h8 = o->p38->ha;
    o->w50 = func_0202A7C4(0x30, o->p38->h8, sub_022872a0);
    i = 0;
    k = 0;
    do {
        func_0202B93C(g_022A439C[k], g_022A439C[k + 1], g_022A439C[k + 2], g_022A439C[k + 3], 0, o->w50);
        i = i + 1;
        k = k + 4;
    } while (i < 8);
    r = func_02082478(o->w50);
    r->b59 = 0;
    r->h5a = 0;
    r->p50 = sub_02032d88(o->h98);
    r->w54 = sub_0205f498(o->h98);
    r->b58 = (r->p50->w10.e << 4) | (r->p50->w10.d << 3) | (r->p50->w10.c << 2) | (r->p50->w10.b << 1) | r->p50->w10.a;
    sub_02002860(0x4000050, 1, 0x1e, 10, 12);
    sub_02287fc4(r->b58 & 0x10, r->b58 & 8, r->b58 & 4, r->b58 & 2, r->b58 & 1, 0);
    x.b14 = o->b87;
    x.h18 = 1;
    x.h20 = 1;
    x.h26 = 2;
    x.h22 = 2;
    x.h24 = 7;
    x.h2a = 1;
    sub_020742d0(arr, r->b58, 0);
    x.w1c = sub_02032ae4(arr[0]);
    x.h16 = 1;
    x.h28 = 0x50;
    sub_02072428(0, &x);
    x.w1c = sub_02032ae4(arr[1]);
    x.h16 = 0xb;
    x.h28 = 0x7c;
    sub_02072428(1, &x);
    x.w1c = sub_02032ae4(arr[2]);
    x.h16 = 0x15;
    x.h28 = 0xa8;
    sub_02072428(2, &x);
}
