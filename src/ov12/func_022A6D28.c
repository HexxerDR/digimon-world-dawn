#include "types.h"
#include "ov12_n.h"

extern void sub_0202B404(s32);
extern void sub_022A7B0C(s32);
extern void sub_0207F990(s32);
extern void sub_0204A3D0(void *);
extern void sub_0207EEE8(s32, s32, s32, s32);

typedef struct {
    u8 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
    u16 fe;
    u16 f10;
    s32 f14;
    u16 f18;
    u16 f1a;
} Ov12Blk;

void func_ov12_022A6D28(s32 *p) {
    Ov12Blk b;
    if (p[0x70 / 4] != -1) {
        sub_0202B404(p[0x70 / 4]);
        p[0x70 / 4] = -1;
    }
    sub_022A7B0C(0);
    sub_022A7B0C(1);
    sub_0207F990(p[0x1C / 4] + 0x30);
    b.f0 = 1;
    b.f2 = 0;
    b.f4 = 0;
    b.f6 = 4;
    b.f8 = 6;
    b.fa = 0;
    b.fc = 0;
    b.fe = 0x18;
    b.f10 = 4;
    b.f14 = 0;
    b.f18 = 0x20;
    b.f1a = 0x20;
    sub_0204A3D0(&b);
    b.f6 = 4;
    b.f8 = 0xC;
    sub_0204A3D0(&b);
    b.f6 = 0xC;
    b.f8 = 0x12;
    sub_0204A3D0(&b);
    sub_0207EEE8(0xC, 4, 0x1C, 2);
    sub_0207EEE8(0xC, 10, 0x1C, 2);
}
