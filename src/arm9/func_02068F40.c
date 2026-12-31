#include "types.h"
#include "arm9_big_arm9c.h"

extern u8 g_arm9_0217F258[];
extern u16 g_arm9_02100F14[];

void sub_0207c250(long, long);
void sub_0207c21c(long, long);
void sub_0207c2bc(long, long);
void sub_0207c284(long, long);
void *sub_0207c338(long);
void *sub_0207c2f4(long);
void sub_0206700c(long, long, long, long, long, long);
void *sub_0204fbdc(u8);
void sub_02050304(u8, long, long, long);
void sub_0205014c(u16, long, long, u16, long, long, long, long, u8, s8);
void sub_0204fe74(u8, s16, s16, long, long, long);
void sub_0204ff40(u8);
void sub_02067094(long, long, long, long, long);
void sub_02074534(u16);
void sub_02074574(u16);
void sub_02051bc4(u8 *);
void sub_0201A154(u8 *, long, long);
long sub_0203deb4(u16);
long sub_0203dcd4(u8);
s16 *sub_0204a05c(unsigned long);
void sub_02051330(void *);
long sub_02052a0c(void *, long, u16, long);
void sub_020525b0(void *, long, long, u8);
long sub_0203ddb4(u8);
void sub_0203dbac(s16, long, long);
long sub_0203c5e8(long);
long sub_020743d4(void *);

#define SH(o) (*(s16 *)(e + (o)))
#define UH(o) (*(u16 *)(e + (o)))
#define SW(o) (*(long *)(e + (o)))
#define UB(o) (*(u8 *)(e + (o)))
#define P8 (*(u8 **)(e + 8))

void func_arm9_02068F40(void)
{
    u8 *p;
    s16 cnt;
    long i;
    long r4;
    long r5;
    u8 *r6;
    u8 *e;
    u8 *r8;

    e = g_arm9_0217F258;
    for (r5 = 0; r5 < 2; r5++, e += 0x1b4) {
        if (!(UB(1) & 1)) continue;

        if (P8 == 0) {
            if (UH(0xe2) & 1) {
                sub_0207c250(SW(0xc), 16);
                sub_0207c250(SW(0x10), 16);
                sub_0207c250(SW(0x1c), 16);
                sub_0207c250(SW(0x20), 16);
                sub_0207c250(SW(0x24), 16);
            } else {
                sub_0207c21c(SW(0xc), 16);
                sub_0207c21c(SW(0x10), 16);
                sub_0207c21c(SW(0x14), 16);
                sub_0207c21c(SW(0x1c), 16);
                sub_0207c21c(SW(0x20), 16);
                sub_0207c21c(SW(0x24), 16);
            }
        } else {
            if (UH(0xe2) & 1) {
                sub_0207c2bc(SW(0xc), 16);
                sub_0207c2bc(SW(0x10), 16);
                sub_0207c2bc(SW(0x1c), 16);
                sub_0207c2bc(SW(0x20), 16);
                sub_0207c2bc(SW(0x24), 16);
            } else {
                sub_0207c284(SW(0xc), 16);
                sub_0207c284(SW(0x10), 16);
                sub_0207c284(SW(0x1c), 16);
                sub_0207c284(SW(0x20), 16);
                sub_0207c284(SW(0x24), 16);
            }
        }

        if (UB(0) == 0xff) {
            if (UH(0xe2) & 1) {
                p = sub_0207c338(SW(0xc));
                if (p != 0) {
                    *(s16 *)(p + 2) = SH(2) << 3;
                    *(s16 *)(p + 6) = SH(4) << 3;
                }
                sub_0206700c(((SH(2) + 6) << 3) + 2, (SH(4) + 10) << 3, SW(0x1c), SW(0x20), SW(0x24), 1);
            } else {
                p = sub_0207c2f4(SW(0xc));
                if (p != 0) {
                    *(s16 *)(p + 2) = SH(2) << 3;
                    *(s16 *)(p + 6) = SH(4) << 3;
                }
                sub_0206700c(((SH(2) + 6) << 3) + 2, (SH(4) + 10) << 3, SW(0x1c), SW(0x20), SW(0x24), 0);
            }
        } else {
            r6 = sub_0204fbdc(UB(0));
            sub_02050304(UB(0), 1, ((SH(2) + *(s16 *)(r6 + 0xe)) << 3) + 0x60,
                         ((SH(4) + *(s16 *)(r6 + 0x10)) << 3) + 0x40);
            sub_02050304(UB(0), 2, ((SH(2) + *(s16 *)(r6 + 0xe)) << 3) + 0x60,
                         ((SH(4) + *(s16 *)(r6 + 0x10)) << 3) + 0x50);
            if (UH(0xe2) & 1) {
                p = sub_0207c338(SW(0xc));
                if (p != 0) {
                    *(s16 *)(p + 2) = (s16)((*(s16 *)(r6 + 0xe) + SH(2)) << 3);
                    *(s16 *)(p + 6) = (s16)((*(s16 *)(r6 + 0x10) + SH(4)) << 3);
                }
                sub_0206700c((*(s16 *)(r6 + 0xe) + (SH(2) + 6)) << 3,
                             (*(s16 *)(r6 + 0x10) + (SH(4) + 10)) << 3,
                             SW(0x1c), SW(0x20), SW(0x24), 1);
            } else {
                p = sub_0207c2f4(SW(0xc));
                if (p != 0) {
                    *(s16 *)(p + 2) = (s16)((*(s16 *)(r6 + 0xe) + SH(2)) << 3);
                    *(s16 *)(p + 6) = (s16)((*(s16 *)(r6 + 0x10) + SH(4)) << 3);
                }
                sub_0206700c((*(s16 *)(r6 + 0xe) + (SH(2) + 6)) << 3,
                             (*(s16 *)(r6 + 0x10) + (SH(4) + 10)) << 3,
                             SW(0x1c), SW(0x20), SW(0x24), 0);
            }
        }

        /* tail */
        if (!(UB(1) & 2)) continue;
        UB(1) = (u8)(UB(1) & ~2);

        r4 = SH(0x1b0);
        if (r4 != -1) {
            sub_0205014c(g_arm9_02100F14[r4],
                         ((SH(2) + *(s16 *)(r6 + 0xe)) << 3) + 0x60,
                         ((SH(4) + *(s16 *)(r6 + 0x10)) << 3) + 0x40,
                         *(u16 *)(e + 0x16), 0, 0, 0, 0, UB(0), 1);
        } else {
            sub_02050304(UB(0), 1, 0x3e7, 0x3e7);
        }

        r4 = SH(0x1b2);
        if (r4 != -1) {
            sub_0205014c(g_arm9_02100F14[r4],
                         ((SH(2) + *(s16 *)(r6 + 0xe)) << 3) + 0x60,
                         ((SH(4) + *(s16 *)(r6 + 0x10)) << 3) + 0x50,
                         *(u16 *)(e + 0x18), 0, 0, 0, 0, UB(0), 2);
        } else {
            sub_02050304(UB(0), 2, 0x3e7, 0x3e7);
        }

        sub_0204fe74(UB(0), SH(2), SH(4), 0xe, 0xa, 0);
        if (P8 == 0) {
            sub_0204ff40(UB(0));
            continue;
        }

        if (UH(0xe2) & 1) {
            sub_02067094(SW(0x1c), SW(0x20), SW(0x24), *(u16 *)(P8 + 0x70), 1);
        } else {
            sub_02067094(SW(0x1c), SW(0x20), SW(0x24), *(u16 *)(P8 + 0x70), 0);
        }

        sub_02074534(UH(0xd0));
        if (SH(0xfa) != 0 && SH(0xfc) != 0) {
            sub_02051bc4(e + 0xe8);
            sub_0201A154(e + 0xe8, 0, 0x28);
        }
        if (*(u8 *)(P8 + 0x1d) == 0xff) {
            r4 = sub_0203deb4(0x10);
        } else {
            r4 = sub_0203dcd4(*(u8 *)(P8 + 0x1d));
        }
        SH(0xec) = SH(0xdc);
        SH(0xf2) = SH(0xde) + 1;
        UH(0xf4) = UH(0xe0);
        SH(0xfa) = 8;
        SH(0xfc) = 2;
        *(long *)(e + 0x104) = (long)sub_0204a05c(0x200);
        *(long *)(e + 0x108) = (long)sub_0204a05c(0x20);
        *(long *)(e + 0xe8) = UH(0xe2);
        sub_02051330(e + 0xe8);
        sub_02052a0c(e + 0xe8, r4, 0, 0x270f);
        sub_020525b0(e + 0xe8, SH(2) + 5, SH(4), UB(0));
        sub_02074574(UH(0xd0));
        sub_02074534(UH(0xd2));
        if (SH(0x122) != 0 && SH(0x124) != 0) {
            sub_02051bc4(e + 0x110);
            sub_0201A154(e + 0x110, 0, 0x28);
        }
        r4 = sub_0203ddb4(*(u8 *)(P8 + 0x1c));
        r8 = e + 0x110;
        *(s16 *)(r8 + 4) = SH(0xdc);
        *(s16 *)(r8 + 0xa) = SH(0xde) + 0x11;
        *(u16 *)(r8 + 0xc) = UH(0xe0);
        *(s16 *)(r8 + 0x12) = 8;
        *(s16 *)(r8 + 0x14) = 2;
        *(long *)(r8 + 0x1c) = (long)sub_0204a05c(0x200);
        *(long *)(r8 + 0x20) = (long)sub_0204a05c(0x20);
        *(long *)(e + 0x110) = UH(0xe2);
        sub_02051330(r8);
        sub_02052a0c(r8, r4, 0, 0x270f);
        sub_020525b0(r8, SH(2) + 5, SH(4) + 2, UB(0));
        sub_02074574(UH(0xd2));
        sub_02074534(UH(0xd4));

        if (SH(0x14a) != 0 && SH(0x14c) != 0) {
            sub_02051bc4(e + 0x138);
            sub_0201A154(e + 0x138, 0, 0x28);
        }
        for (i = 0, cnt = 0; i < 4; i++) {
            if (((s16 *)(P8 + 0x22))[i] != -1) cnt++;
        }
        sub_0203dbac(7, cnt, 1);
        r4 = sub_0203c5e8(sub_0203deb4(0xf2));
        sub_020743d4((void *)r4);
        r8 = e + 0x138;
        *(s16 *)(r8 + 4) = SH(0xdc);
        *(s16 *)(r8 + 0xa) = SH(0xde) + 0x21;
        *(u16 *)(r8 + 0xc) = UH(0xe0);
        *(s16 *)(r8 + 0x12) = 8;
        *(s16 *)(r8 + 0x14) = 2;
        *(long *)(r8 + 0x1c) = (long)sub_0204a05c(0x200);
        *(long *)(r8 + 0x20) = (long)sub_0204a05c(0x20);
        *(long *)(e + 0x138) = UH(0xe2);
        sub_02051330(r8);
        sub_02052a0c(r8, r4, 0, 0x270f);
        sub_020525b0(r8, SH(2) + 5, SH(4) + 4, UB(0));
        sub_02074574(UH(0xd4));
    }
}
