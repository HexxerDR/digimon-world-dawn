#include "types.h"
#include "ov02_b.h"

typedef struct Res02250BE0 {
    u8 unk0[8];
    u32 unk8;
    s32 unkC;
    s32 unk10;
} Res02250BE0;

typedef struct State02250BE0 {
    u8 unk0[8];
    u16 *unk8;
    u16 *unkC;
    Res02250BE0 *unk10;
    Res02250BE0 *unk14;
    Res02250BE0 *unk18;
    Res02250BE0 *unk1C;
    u8 unk20[4];
    void *unk24;
    void *unk28;
    u8 unk2C[0x3C - 0x2C];
    void *unk3C;
    void *unk40;
} State02250BE0;

typedef struct Params02250BE0 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    Split32 unk14;
} Params02250BE0;

extern State02250BE0 data_ov02_0226003C;
extern u8 data_ov02_02255540[];
extern u8 data_0218CA0C[2][0x1000];
void func_0207D958(s32 a, void *p, s32 b, s32 c);
void func_0207EE30(void *p);
void func_0207D9BC(s32 a, void *p, s32 b, s32 c, void *buf, s32 d, s32 e, s32 w, s32 h);
void func_0207EC20(void *dst, void *src, s32 a, s32 b, u16 c, u16 d);
void func_0204CBA0_u32(s32 a, u32 b, s32 c);
s32 func_020025B4(void);
s32 func_020026C0(void);
s32 func_02028D40(s32 a, s32 b);
void func_02049F5C(Params02250BE0 *p);

void func_ov02_02250BE0(void) {
    Params02250BE0 p = {0, 0, 0, 0, 0, {0}};
    Res02250BE0 *r;
    u16 *q;
    s32 d;

    r = data_ov02_0226003C.unk18;
    if (r != NULL) {
        func_0207D958(3, r, 0, r->unk10);
        if (data_ov02_0226003C.unk40 != NULL) {
            func_0207EE30(data_ov02_0226003C.unk40);
            data_ov02_0226003C.unk40 = NULL;
        }
    }
    r = data_ov02_0226003C.unk14;
    if (r != NULL) {
        func_0207D958(2, r, 0, r->unk10);
        if (data_ov02_0226003C.unk28 != NULL) {
            func_0207EE30(data_ov02_0226003C.unk28);
            data_ov02_0226003C.unk28 = NULL;
        }
    }
    r = data_ov02_0226003C.unk1C;
    if (r != NULL) {
        func_0204CBA0_u32(0, r->unk8 >> 1, r->unkC);
        func_0204CBA0_u32(0xF0, 0x10, (s32)data_ov02_02255540);
        if (data_ov02_0226003C.unk3C != NULL) {
            func_0207EE30(data_ov02_0226003C.unk3C);
            data_ov02_0226003C.unk3C = NULL;
        }
    }
    r = data_ov02_0226003C.unk10;
    if (r != NULL) {
        func_0204CBA0_u32(0, r->unk8 >> 1, r->unkC);
        if (data_ov02_0226003C.unk24 != NULL) {
            func_0207EE30(data_ov02_0226003C.unk24);
            data_ov02_0226003C.unk24 = NULL;
        }
    }
    q = data_ov02_0226003C.unk8;
    if (q != NULL) {
        data_ov02_0218A870.unk10 = q[0];
        data_ov02_0218A870.unk14 = q[1];
        func_0207D9BC(3, q, 0, 0, data_0218CA0C[0], 0, 0, data_ov02_0218A870.unk10, data_ov02_0218A870.unk14);
        q = data_ov02_0226003C.unk8;
        data_ov02_0218A870.unk10 = q[0];
        data_ov02_0218A870.unk14 = 0x20;
        func_0207EC20(q + 6, data_0218CA0C[0], 0, 0, data_ov02_0218A870.unk10, data_ov02_0218A870.unk14);
        p.unk4 = (s32)data_0218CA0C[0];
        p.unk8 = func_020025B4();
        p.unk14.h.lo = 0x1000;
        func_02049F5C(&p);
    }
    q = data_ov02_0226003C.unkC;
    if (q != NULL) {
        data_ov02_0218A870.unk12 = q[0];
        data_ov02_0218A870.unk16 = q[1];
        func_0207D9BC(2, q, 0, 0, data_0218CA0C[1], 0, 0, data_ov02_0218A870.unk12, data_ov02_0218A870.unk16);
        q = data_ov02_0226003C.unkC;
        data_ov02_0218A870.unk12 = q[0];
        data_ov02_0218A870.unk16 = 0x20;
        d = func_02028D40(data_ov02_0218A870.unk0.h.hi * 1000, data_ov02_0218A870.unk10 * 8 - 0x100);
        data_ov02_0218A870.unk4.h.hi = (u32)(d * (data_ov02_0218A870.unk12 * 8 - 0x100)) / 1000;
        func_0207EC20(q + 6, data_0218CA0C[1], 0, 0, data_ov02_0218A870.unk12, data_ov02_0218A870.unk16);
        p.unk4 = (s32)data_0218CA0C[1];
        p.unk8 = func_020026C0();
        p.unk14.h.lo = 0x1000;
        func_02049F5C(&p);
    }
}
