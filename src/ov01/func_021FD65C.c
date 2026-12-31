#include "types.h"

extern u8 DAT_02200ACC[];
extern s8 DAT_02227714[];
extern u8 DAT_02200ACE[];
extern u8 DAT_02200AD0[];
extern u8 DAT_02200AD4[];
extern u8 DAT_02200AD2[];
extern u32 DAT_0221B488[];
extern u32 DAT_0218EA0C[];
extern u32 DAT_0221E1EC[];
extern s8 DAT_022278B4[];
extern u32 DAT_0221AE0C[];
extern u32 DAT_0221DB70[];
extern s8 DAT_02227574[];
extern u32 DAT_0221D4F4[];
extern u32 DAT_0221CE78[];
extern s8 DAT_02227A54[];
extern u32 DAT_0221C7FC[];
extern s8 DAT_02227094[];
extern u32 DAT_0221C180[];
extern u32 DAT_0221BB04[];

void sub_020807cc(void);
void sub_020c6d28(u32, u32);

static inline void Free021FD65C(u32 p)
{
    if (p != 0) {
        sub_020807cc();
    }
    sub_020c6d28(DAT_0218EA0C[0], p);
}

void func_ov01_021FD65C(u32 a0)
{
    u32 off;
    u32 i1;
    u32 i2;
    u32 i3;
    u32 i4;
    u32 i5;
    u32 p;

    off = a0 * 10;
    i1 = *(u16 *)(DAT_02200ACC + off);
    i2 = *(u16 *)(DAT_02200ACE + off);
    i3 = *(u16 *)(DAT_02200AD0 + off);
    i5 = *(u16 *)(DAT_02200AD4 + off);
    i4 = *(u16 *)(DAT_02200AD2 + off);

    DAT_02227714[i1] = DAT_02227714[i1] - 1;
    if (DAT_02227714[i1] <= 0) {
        DAT_02227714[i1] = 0;
        p = DAT_0221B488[i1];
        if (p != 0) {
            Free021FD65C(p);
            DAT_0221B488[i1] = 0;
            DAT_0221E1EC[i1] = 0;
        }
    }

    DAT_022278B4[i2] = DAT_022278B4[i2] - 1;
    if (DAT_022278B4[i2] <= 0) {
        DAT_022278B4[i2] = 0;
        p = DAT_0221AE0C[i2];
        if (p != 0) {
            Free021FD65C(p);
            DAT_0221AE0C[i2] = 0;
            DAT_0221DB70[i2] = 0;
        }
    }

    DAT_02227574[i3] = DAT_02227574[i3] - 1;
    if (DAT_02227574[i3] <= 0) {
        DAT_02227574[i3] = 0;
        p = DAT_0221D4F4[i3];
        if (p != 0) {
            Free021FD65C(p);
            DAT_0221D4F4[i3] = 0;
            DAT_0221CE78[i3] = 0;
        }
    }

    DAT_02227A54[i5] = DAT_02227A54[i5] - 1;
    if (DAT_02227A54[i5] <= 0) {
        DAT_02227A54[i5] = 0;
        p = DAT_0221C7FC[i5];
        if (p != 0) {
            Free021FD65C(p);
            DAT_0221C7FC[i5] = 0;
        }
    }

    DAT_02227094[i4] = DAT_02227094[i4] - 1;
    if (DAT_02227094[i4] <= 0) {
        DAT_02227094[i4] = 0;
        p = DAT_0221C180[i4];
        if (p != 0) {
            Free021FD65C(p);
            DAT_0221C180[i4] = 0;
            DAT_0221BB04[i4] = 0;
        }
    }
}