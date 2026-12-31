#include "types.h"
#include "ov09_k.h"

extern u8 g_02290B34[];

void sub_020cc7e0(u16, s32);
void sub_020cc7b4(u16, u16);
void sub_020cc81c(u16, s16, s16);
s32 sub_02055d70(void *, s32);
u32 sub_02080aac(void);
u32 sub_02080abc(void);
u32 sub_02080aec(void);
void sub_0204bfa4(s32);

u16 func_ov09_02288CDC(u8 *p)
{
    s32 r;
    u32 res;
    s32 hi;
    u32 lo;
    if (*(u16 *)(p + 0x7c) == 0) {
        sub_020cc7e0(3, 1);
        sub_020cc7e0(4, 1);
        sub_020cc7b4(3, 0);
        sub_020cc7b4(4, 2);
        *(u16 *)(p + 0x7c) = 1;
    } else if (*(u16 *)(p + 0x7c) == 1) {
        sub_020cc81c(3, 0x38, *(u16 *)(p + 0x84) * 0x10 + 0x40);
        sub_020cc81c(4, 200, *(u16 *)(p + 0x84) * 0x10 + 0x40);
        r = sub_02055d70(g_02290B34, 6);
        hi = r >> 8;
        res = 0xff;
        if (hi != 0xff) {
            if ((sub_02080aac() & 0xc0) == 0) {
                res = hi & 0xff;
                if (res <= 3) {
                    *(u16 *)(p + 0x84) = res;
                    res = 4;
                }
            }
        } else {
            lo = r & 0xff;
            if (lo != 0xff) {
                if ((sub_02080aac() & 0xc0) == 0) {
                    res = lo & 0xff;
                    if (res < 4) {
                        if (*(u16 *)(p + 0x84) != res) {
                            sub_0204bfa4(0);
                        }
                        *(u16 *)(p + 0x84) = res;
                    }
                    if (res == 5) {
                        res = 0xff;
                    }
                }
            } else {
                if ((sub_02080abc() & 1) != 0) {
                    res = 4;
                } else if ((sub_02080abc() & 2) != 0) {
                    res = 5;
                }
            }
        }
        if (res == 4) {
            sub_0204bfa4(1);
            return *(u16 *)(p + 0x84) & 0xff;
        }
        if (res == 5) {
            sub_0204bfa4(3);
            return 0xfe;
        }
        if ((sub_02080aec() & 0x40) != 0) {
            if (*(u16 *)(p + 0x84) == 0) {
                *(u16 *)(p + 0x84) = 4;
            }
            *(u16 *)(p + 0x84) = *(u16 *)(p + 0x84) - 1;
            sub_0204bfa4(0);
        } else {
            if ((sub_02080aec() & 0x80) != 0) {
                *(u16 *)(p + 0x84) = *(u16 *)(p + 0x84) + 1;
                if (*(u16 *)(p + 0x84) == 4) {
                    *(u16 *)(p + 0x84) = 0;
                }
                sub_0204bfa4(0);
            }
        }
    }
    return 0xff;
}
