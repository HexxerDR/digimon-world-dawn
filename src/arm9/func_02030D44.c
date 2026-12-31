#include "types.h"
#include "arm9_d.h"

extern u8 *sub_02032BA4(s32);
extern u8 *sub_0203d720(s16);
extern u8 sub_02030918(s32);
extern u8 sub_02030714(s32);
extern s32 func_arm9_02055810(u8 *, s16);
extern void sub_02030f78(u8 *, s32);

#define S16(b, off) (*(s16 *)((b) + (off)))
#define U16(b, off) (*(u16 *)((b) + (off)))
#define S32(b, off) (*(s32 *)((b) + (off)))

void func_arm9_02030D44(s32 id, u8 *o)
{
    u8 *s;
    u8 *t;
    s32 i;
    s32 j;
    s32 k;

    s = sub_02032BA4(id);
    t = sub_0203d720(id);
    S32(o, 4) = id;
    {
        u32 k2;
        u8 *b;
        u8 *a;
        a = o + 8;
        b = t;
        k2 = 8;
        do {
            u8 t0 = b[0];
            u8 t1 = b[1];
            b += 2;
            a[0] = t0;
            a[1] = t1;
            a += 2;
        } while (--k2);
    }
    S16(o, 0x18) = -1;
    o[0x1a] = s[3];
    o[0x1b] = s[0x3c];
    o[0x1c] = s[0x2d];
    o[0x1d] = sub_02030918(s[0x27]);
    o[0x1e] = sub_02030714(id);
    U16(o, 0x22) = s[0x28];
    U16(o, 0x24) = s[0x29];
    U16(o, 0x26) = s[0x2a];
    U16(o, 0x28) = s[0x2b];
    i = 0;
    do {
        if (((s16 *)o + i)[0x11] == 0xff) {
            ((s16 *)o + i)[0x11] = -1;
        }
        i = i + 1;
    } while (i < 4);
    S32(o, 0x2c) = id;
    S32(o, 0x30) = -1;
    S32(o, 0x34) = -1;
    S32(o, 0x38) = -1;
    U16(o, 0x54) = U16(s, 0x30);
    U16(o, 0x56) = U16(s, 0x32);
    U16(o, 0x58) = U16(s, 0x34);
    U16(o, 0x5a) = U16(s, 0x36);
    U16(o, 0x5c) = 0xffff;
    U16(o, 0x5e) = 0xffff;
    U16(o, 0x60) = 0xffff;
    U16(o, 0x62) = 0xffff;
    U16(o, 0x64) = 0xffff;
    U16(o, 0x66) = 0xffff;
    U16(o, 0x68) = 0xffff;
    U16(o, 0x6a) = 0xffff;
    U16(o, 0x6c) = 0xffff;
    U16(o, 0x6e) = 0xffff;
    S16(o, 0x108) = S16(s, 0x16);
    S16(o, 0x10a) = S16(s, 0x18);
    S16(o, 0x10c) = S16(s, 0x1a);
    S16(o, 0x10e) = S16(s, 0x1c);
    S16(o, 0x110) = S16(s, 0x1e);
    S16(o, 0x112) = S16(s, 0x20);
    S16(o, 0x114) = S16(s, 0x22);
    S16(o, 0x116) = S16(s, 0x24);
    S32(o, 0x3c) = S32(s, 4);
    S32(o, 0x40) = S32(s, 4);
    S16(o, 0x44) = S16(s, 8);
    S16(o, 0x46) = S16(s, 8);
    S16(o, 0x48) = S16(s, 0xa);
    S16(o, 0x4a) = S16(s, 0xc);
    S16(o, 0x4c) = S16(s, 0xe);
    S16(o, 0x4e) = S16(s, 0x10);
    S16(o, 0x50) = S16(s, 0x12);
    S16(o, 0x52) = (s8)s[0x14];
    S16(o, 0x70) = 0x21;
    S16(o, 0x72) = 0;
    S16(o, 0x76) = (s8)s[2];
    S32(o, 0x9c) = func_arm9_02055810(o, S16(o, 0x76));
    S32(o, 0x124) = 0;
    S16(o, 0x120) = 0;
    j = 0;
    do {
        ((s32 *)o + j)[0x1e] = 0;
        j = j + 1;
    } while (j < 9);
    k = 0;
    do {
        ((u16 *)o + k)[0x50] = 0;
        k = k + 1;
    } while (k < 8);
    sub_02030f78(o + 0xb0, id);
}
