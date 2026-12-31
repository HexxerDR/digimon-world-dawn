#include "types.h"
#include "ov02_b.h"

typedef struct Params02251100 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    Split32 unk14;
} Params02251100;

typedef struct State02251100 {
    u8 unk0[8];
    u8 *unk8;
    u8 *unkC;
    u8 unk10[0x20 - 0x10];
    s32 unk20;
} State02251100;

extern State02251100 data_ov02_0226003C;
/* one object: the second buffer is reached as symbol+0x1000, which CW keeps in a register across the call */
extern u8 data_0218CA0C[2][0x1000];
void func_02082478(s32 a);
s32 func_02028D40(s32 a, s32 b);
void func_0207EC20(void *dst, void *src, s32 a, s32 b, u16 c, u16 d);
s32 func_020025B4(void);
s32 func_020026C0(void);
void func_02049F5C(Params02251100 *p);

void func_ov02_02251100(void) {
    s32 q;
    s16 *x1;
    s16 *y1;
    s16 *x2;
    s16 *y2;
    u8 *b2;
    s16 xv;
    s16 yv;

    func_02082478(data_ov02_0226003C.unk20);
    GetCurrentTaskWork();
    {
    Params02251100 p = {0, 0, 0, 0, 0, {0}};
    func_ov02_022514C4();
    data_ov02_0218A870.unkC.h.hi = data_ov02_0218A870.unk8.h.hi;
    q = func_02028D40(data_ov02_0218A870.unk0.h.hi * 1000, data_ov02_0218A870.unk10 * 8 - 0x100);
    data_ov02_0218A870.unk4.h.hi = (u32)(q * (data_ov02_0218A870.unk12 * 8 - 0x100)) / 1000;
    x1 = &data_ov02_0218A870.unk0.h.hi;
    y1 = &data_ov02_0218A870.unk8.h.hi;
    x2 = &data_ov02_0218A870.unk4.h.hi;
    y2 = &data_ov02_0218A870.unkC.h.hi;
    if (*x1 < 0) {
        *x1 = 0;
    }
    if (*y1 < 0) {
        *y1 = 0;
    }
    if (*x1 > data_ov02_0218A870.unk10 * 8 - 0x100) {
        *x1 = data_ov02_0218A870.unk10 * 8 - 0x100;
    }
    if (*y1 > data_ov02_0218A870.unk14 * 8 - 0xC0) {
        *y1 = data_ov02_0218A870.unk14 * 8 - 0xC0;
    }
    if (*x2 < 0) {
        *x2 = 0;
    }
    if (*y2 < 0) {
        *y2 = 0;
    }
    if (*x2 > data_ov02_0218A870.unk12 * 8 - 0x100) {
        *x2 = data_ov02_0218A870.unk12 * 8 - 0x100;
    }
    if (*y2 > data_ov02_0218A870.unk16 * 8 - 0xC0) {
        *y2 = data_ov02_0218A870.unk16 * 8 - 0xC0;
    }
    if (data_ov02_0226003C.unk8 != NULL) {
        func_0207EC20(data_ov02_0226003C.unk8 + 0xC, data_0218CA0C[0], data_ov02_0218A870.unk0.h.hi >> 3,
                      data_ov02_0218A870.unk8.h.hi >> 3, data_ov02_0218A870.unk10, data_ov02_0218A870.unk14);
        p.unk4 = (s32)data_0218CA0C[0];
        p.unk8 = func_020025B4();
        p.unk14.h.lo = 0x1000;
        func_02049F5C(&p);
    }
    if (data_ov02_0226003C.unkC != NULL) {
        b2 = data_0218CA0C[1];
        func_0207EC20(data_ov02_0226003C.unkC + 0xC, b2, data_ov02_0218A870.unk4.h.hi >> 3,
                      data_ov02_0218A870.unkC.h.hi >> 3, data_ov02_0218A870.unk12, data_ov02_0218A870.unk16);
        p.unk4 = (s32)b2;
        p.unk8 = func_020026C0();
        p.unk14.h.lo = 0x1000;
        func_02049F5C(&p);
    }
    xv = data_ov02_0218A870.unk0.h.hi;
    yv = data_ov02_0218A870.unk8.h.hi;
    func_0204B62C(3, xv & 7, yv & 7);
    xv = data_ov02_0218A870.unk4.h.hi;
    yv = data_ov02_0218A870.unkC.h.hi;
    func_0204B62C(2, xv & 7, yv & 7);
    }
}
