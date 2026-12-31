#include "types.h"
#include "ov08_x.h"

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2, h4, h6, h8;
    u8 padA[2];
    s32 w0C;
    s16 h10, h12, h14, h16, h18, h1A, h1C, h1E, h20, h22, h24, h26, h28, h2A;
    u8 b2C;
    u8 pad2D[3];
} Ov08Req30B;

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2, h4;
    u8 pad6[2];
    s32 w8;
    s16 hC, hE;
    u8 pad10[2];
    s16 h12, h14, h16, h18, h1A, h1C, h1E, h20, h22, h24, h26, h28;
} Ov08Req2C;

u8 *func_0204FBDC(u8);
void func_02069768(s32, void *);
void func_02068E00(s32);
void func_02068CE0(s32);
void func_020688C0(s32, void *);

void func_ov08_0228667C(u8 *p, s32 a)
{
    Ov08Req2C r2;
    Ov08Req30B r;
    u8 *q = func_0204FBDC(p[0xCA]);
    if (a == 0) {
        func_02069FC8(0);
        func_02069DC8(0);
    } else {
        r.h4 = 5;
        r.h8 = 1;
        r.b0 = p[0xCA];
        r.h2 = 1;
        r.h6 = 1;
        r.w0C = a;
        r.h10 = 9;
        r.h18 = 0;
        r.h1A = 0;
        r.h1C = 0;
        r.h1E = 0;
        r.h20 = 0;
        r.h22 = 1;
        r.h12 = 8;
        r.h14 = 7;
        r.h16 = 6;
        r.h24 = ((s8 *)q)[2];
        r.h26 = *(u16 *)(q + 8);
        r.h28 = 2;
        r.b2C = 0;
        r.h2A = 1;
        func_02069768(0, &r);
    }
    q = func_0204FBDC(p[0xCB]);
    if (a == 0) {
        func_02068E00(1);
        func_02068CE0(1);
        return;
    }
    r2.b0 = p[0xCB];
    r2.h2 = 1;
    r2.h4 = 1;
    r2.w8 = a;
    r2.hC = 5;
    r2.hE = 4;
    r2.h12 = 2;
    r2.h14 = 3;
    r2.h16 = 0;
    r2.h18 = 0;
    r2.h1A = 0;
    r2.h1C = 0;
    r2.h1E = 0;
    r2.h20 = 1;
    r2.h22 = ((s8 *)q)[2];
    r2.h24 = *(u16 *)(q + 8);
    r2.h26 = 2;
    r2.h28 = 1;
    func_020688C0(1, &r2);
}
