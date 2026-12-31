#include "types.h"
#include "ov12_n.h"

extern u8 sub_0204F510(void *);

typedef struct {
    u16 a0;
    s32 a4;
    s32 a8;
    u8 ac;
    s32 b0;
    s32 b4;
    s32 b8;
    s32 bc;
    u16 c0;
    u16 c2;
    u16 c4;
    u16 c6;
    u16 c8;
    s32 cc;
} Ov12Req;

void func_ov12_022AB12C(u8 *p) {
    Ov12Req b;

    b.a0 = 0;
    b.a4 = 1;
    b.a8 = 2;
    b.ac = ((s8 *)p)[0x64];
    b.b0 = 0x2F;
    b.b4 = 0x14;
    b.b8 = 0x11;
    b.bc = 0x12;
    b.c0 = 0;
    b.c2 = 0;
    b.c4 = (s16)b.b8 * (s16)b.bc;
    b.c6 = 0xFFFF;
    b.c8 = 0xFFFF;
    b.cc = 0;
    p[0x68] = sub_0204F510(&b);

    b.a0 = 0;
    b.a4 = 0x13;
    b.a8 = 2;
    b.ac = ((s8 *)p)[0x65];
    b.b0 = 0;
    b.b4 = 0;
    b.b8 = 0xE;
    b.bc = 0x11;
    b.c0 = 0;
    b.c2 = 0;
    b.c4 = 0x54;
    b.c6 = 0xFFFF;
    b.c8 = 0xFFFF;
    b.cc = 0;
    p[0x69] = sub_0204F510(&b);

    b.a0 = 1;
    b.a4 = 1;
    b.a8 = 2;
    b.ac = ((s8 *)p)[0x66];
    b.b0 = 0x2F;
    b.b4 = 0x14;
    b.b8 = 0x11;
    b.bc = 0x12;
    b.c0 = 0;
    b.c2 = 0;
    b.c4 = (s16)b.b8 * (s16)b.bc;
    b.c6 = 0xFFFF;
    b.c8 = 0xFFFF;
    b.cc = 0;
    p[0x6A] = sub_0204F510(&b);

    b.a0 = 1;
    b.a4 = 0x13;
    b.a8 = 2;
    b.ac = ((s8 *)p)[0x67];
    b.b0 = 0;
    b.b4 = 0;
    b.b8 = 0xE;
    b.bc = 0x11;
    b.c0 = 0;
    b.c2 = 0;
    b.c4 = 0x54;
    b.c6 = 0xFFFF;
    b.c8 = 0xFFFF;
    b.cc = 0;
    p[0x6B] = sub_0204F510(&b);
}
