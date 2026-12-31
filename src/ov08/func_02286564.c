#include "types.h"
#include "ov08_x.h"

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    u8 padA[2];
    s32 w0C;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h1A;
    s16 h1C;
    s16 h1E;
    s16 h20;
    s16 h22;
    s16 h24;
    s16 h26;
    s16 h28;
    s16 h2A;
    u8 b2C;
    u8 pad2D[3];
} Ov08Req30;

u8 *func_0204FBDC(u8);
void func_02069768(s32, void *);

void func_ov08_02286564(u8 *p, s32 a)
{
    Ov08Req30 r;
    u8 *q = func_0204FBDC(p[0xCB]);
    if (a == 0) {
        func_02069FC8(0);
        func_02069DC8(0);
        return;
    }
    r.h4 = 5;
    r.h8 = 1;
    r.b0 = p[0xCB];
    r.h2 = 1;
    r.h6 = 1;
    r.w0C = a;
    r.h10 = 9;
    r.h18 = 0;
    r.h1A = 0;
    r.h1C = 0;
    r.h1E = 0;
    r.h20 = 0;
    r.h22 = 0;
    r.h12 = 8;
    r.h14 = 7;
    r.h16 = 6;
    r.h24 = ((s8 *)q)[2];
    r.h26 = *(u16 *)(q + 8);
    r.h28 = 2;
    r.b2C = 0;
    r.h2A = 0;
    func_02069768(0, &r);
}
