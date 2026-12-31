/* Overlay 12, one source file: ov12_022a4ca0, 39 functions 0x022A4CA0-0x022AB6DC.
 * Built without -ipa file. check_file.py: CLEAN.
 * Bodies changed under K1, K2, K3 (022A5724, 022A68E4), K4 (022AB354) and by type corrections. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_game.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/arm9_args.h"

/* mb1 . Built without -ipa file. */
typedef struct {
    u32 w0;
    s32 w4;
    u16 h8;
    u16 ha;
    u16 hc;
    u16 he;
    s32 w10;
} Ov12Arg5A40;
typedef struct {
    u8 pad0[0x1c];
    u8 *p1c;
    void *p20;      /* 0x20: 4 bytes, filled by 022A59B8 */
    u8 pad24[4];
    s32 *p28;       /* 0x28: 0x164 bytes, filled by 022A59B8 */
    u8 pad2c[8];
    void *p34;
    void *p38;
    u8 pad3c[4];
    void *p40;
    u8 pad44[0x58 - 0x44];
    u16 h58;
    u16 h5a;
    s16 h5c;
    u8 pad5e[2];
    s32 w60;        /* 0x60: what 022A59B8 got, 0 to 2 */
    u8 pad64[0x6c - 0x64];
    u8 b6c;
    u8 pad6d[0x74 - 0x6d];
    s32 w74;
    s32 w78;
    s32 w7c;
    s32 w80;
    union { Ov12Arg5A40 f; Words5 words; } s84;
} Ov12Obj5A40;
typedef struct {
    s32 kind;
    u8 pad4[0xC];
    u16 area;
} Info022A66D4;
typedef struct {
    u8 pad0[0x1C];
    u8 *gfx;
} Ov12Gfx1C;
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
typedef struct Text022A76B4 {
    s32 bg;             /* 0x00 */
    s16 h4;
    s16 h6;
    s16 h8;
    s16 tile;           /* 0x0A */
    s16 color;          /* 0x0C */
    u8 padE[4];
    s16 w;              /* 0x12 */
    s16 h;              /* 0x14 */
    u8 pad16[6];
    s32 chr;            /* 0x1C */
    s32 map;            /* 0x20 */
    u8 pad24[4];
} Text022A76B4;
typedef struct Panel022A76B4 {
    s16 x[2];           /* 0x00 */
    s16 y[2];           /* 0x04 */
    s16 pal[2];         /* 0x08 */
    s16 sprPal[2];      /* 0x0C */
    Text022A76B4 name[2];   /* 0x10 */
    Text022A76B4 level[2];  /* 0x60 */
    s32 sprFrame[2];    /* 0xB0 */
    s32 sprType[2];     /* 0xB8 */
    s32 sprAttr[2];     /* 0xC0 */
    s32 sprIcon[2];     /* 0xC8 */
} Panel022A76B4;
typedef struct Scene022A76B4 {
    u8 pad0[0x48];
    Panel022A76B4 panel;
} Scene022A76B4;
typedef struct Task022A76B4 {
    u8 pad0[0x1C];
    Scene022A76B4 *scene;
} Task022A76B4;
typedef struct {
    u8 pad0[0x12];
    s16 a;
    s16 b;
    u8 pad16[0x28 - 0x16];
} E022A7B0C;
typedef struct {
    s16 h0[2];
    s16 h1[2];
    s16 h2[4];
    E022A7B0C e0[2];
    E022A7B0C e1[2];
    s32 w0[2];
    s32 w1[2];
    s32 w2[2];
    s32 w3[2];
} S022A7B0C;
typedef struct {
    u8 pad0[0x48];
    S022A7B0C s;
} P022A7B0C;
typedef struct {
    u8 pad0[0x1c];
    P022A7B0C *p;
} Q022A7B0C;
typedef struct Ov12BigObj2 {
    u8 pad_00[0x20];
    s32 *a20;
    s32 *a24;
    s32 *a28;
    s32 *a2c;
    s32 *a30;
    u8 pad_34[0x48 - 0x34];
    s32 a48;
    u8 pad_4c[0x58 - 0x4c];
    u16 f58;
    u16 state;
    s16 cnt;
} Ov12BigObj2;
typedef struct {
    u8 pad00[0x20];
    s32 f20;
    s32 *f24;
    s32 *f28;
    s32 *f2c;
    void *f30;
    u8 pad34[0x14];
    s32 f48;
    u8 pad4c[0xc];
    u16 f58;
    u16 state;
    s16 f5c;
} Big22;
struct Ov12St {
    u8 pad0[0x20];
    s32 *f20;
    s32 *f24;
    s32 *f28;
    s32 *f2c;
    void *f30;
    u8 pad1[0x14];
    s32 f48;
    u8 pad2[0x0c];
    u16 f58;
    u16 f5a;
    s16 f5c;
};
/* Comparison window of two monsters: state machine, with an up/down/equal arrow for each of the 8 values. */

typedef struct Gfx022AA9E4 {
    u8 unk0[0x124];
    s32 arrow[8];
} Gfx022AA9E4;
typedef struct Work022AA9E4 {
    u8 unk0[0x1C];
    Gfx022AA9E4 *gfx;
    u8 unk20[0x14];
    DigimonData *monA;
    DigimonData *monB;
    s32 sprite;
    u8 unk40[0x18];
    u16 unk58;
    u16 state;
    s16 timer;
    u8 unk5E[0x64 - 0x5E];
    s8 unk64;
    s8 unk65;
    s8 unk66;
    s8 unk67;
    u8 unk68;
    u8 unk69;
    u8 unk6A;
    u8 unk6B;
} Work022AA9E4;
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
typedef struct {
    u16 flags;
    u8 pad2[0xC];
    s16 h7;
    s16 h8;
    u8 pad12[0x1C];
    u8 b2e;
    u8 pad2f[3];
    u8 arr[8];
} Ov12Q;

/* Own data. */
const s16 g_arm9_022AB6DC[12] = {32, 48, 152, 32, 32, 96, 152, 32, 104, 144, 56, 16};
s32 g_arm9_022AB700 = -1;
s16 data_022AB704[16] = {88, 70, 88, 86, 88, 102, 88, 118, 88, 134, 60, 41, 116, 41, 123, 27};
s32 g_arm9_022AB740;

/* Own functions that are called before their definition with the definition's types. */
void func_ov12_022A5724(void);
void func_ov12_022A5A40(void);
void func_ov12_022A69B4(void);
void func_ov12_022A6A4C(void);
void func_ov12_022A6A9C(void);
void func_ov12_022A5914(void *self);
void func_ov12_022A68E4(void *rec, void *src);
void func_ov12_022A6954(void *rec, void *src);
void func_ov12_022A6B40(void *self);
void func_ov12_022A6D28(void *self);
void func_ov12_022A6E1C(s32 a, s32 b, u8 *q);
void func_ov12_022A74E0(s32 a, s32 b, void *c);
void func_ov12_022A76B4(s32 idx, DigimonData *mon, s32 x, s32 y, u16 tile, s32 pal, u16 sprPal);
void func_ov12_022A7B0C(s32 idx);
/* The object is void *: callers hold it under different structs.
 * second argument: handed over as 0 by 022A5A40, not read here. */
void func_ov12_022A7CB8(void *self, s32 unused);
void func_ov12_022A8140(void *self, s32 unused);
void func_ov12_022A85C8(void *self, s32 unused);
void func_ov12_022A8978(void *self, s32 unused);
void func_ov12_022A9164(void *self, s32 unused);
void func_ov12_022A99E4(void *self, s32 unused);
void func_ov12_022AA2BC(void *self, s32 unused);
void func_ov12_022AA6C8(void *self, s32 unused);
void func_ov12_022AA9E4(void *self, s32 unused);
void func_ov12_022A7358(void *self);
void func_ov12_022A7478(void *self);
void func_ov12_022A74C0(void *self);
void func_ov12_022A74D0(void *self);
void func_ov12_022AB0A4(void *self);
void func_ov12_022AB100(void *self);
void func_ov12_022AB12C(Work022AA9E4 *work);
void func_ov12_022AB2E8(void *self);
void func_ov12_022AB354(s32 a, s32 b, void *mon);

/* 0x022A4CA0 */
void func_ov12_022A4CA0(void) {
    u8 *s;
    u8 *p;
    u32 u;
    sub_02081cc4();
    sub_02081cdc();
    s = sub_02082320(func_ov12_022A5A40, 0x11D);
    *(s32 *)(s + 0x10) = (u32)func_ov12_022A5724;
    g_arm9_022AB700 = sub_020824b8(s);
    g_arm9_022AB740 = (s32)s;
    p = sub_020c6d68(g_0218EA0C, 324, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x1C) = (s32)p;
    sub_0201a154(p, 0, 0x144);
    *(s32 *)(*(u8 **)(s + 0x1C) + 0xF8) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0xFC) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0x100) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0x104) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0x108) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0x10C) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0x110) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0x114) = -1;
    p = sub_020c6d68(g_0218EA0C, 4, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x20) = (s32)p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p = sub_020c6d68(g_0218EA0C, 4, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x24) = (s32)p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p = sub_020c6d68(g_0218EA0C, 356, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x28) = (s32)p;
    sub_0201a154(p, 0, 0x164);
    *(s32 *)(*(u8 **)(s + 0x28) + 4) = -1;
    p = sub_020c6d68(g_0218EA0C, 356, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x2C) = (s32)p;
    sub_0201a154(p, -1, 0x164);
    *(s32 *)(*(u8 **)(s + 0x2C) + 4) = -1;
    *(s32 *)(s + 0x30) = *(s32 *)(s + 0x2C);
    p = sub_020c6d68(g_0218EA0C, 356, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x34) = (s32)p;
    sub_0201a154(p, 0, 0x164);
    *(s32 *)(*(u8 **)(s + 0x34) + 4) = -1;
    p = sub_020c6d68(g_0218EA0C, 356, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x38) = (s32)p;
    sub_0201a154(p, 0, 0x164);
    *(s32 *)(*(u8 **)(s + 0x38) + 4) = -1;
    p = sub_020c6d68(g_0218EA0C, 4, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x4C) = (s32)p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p = sub_020c6d68(g_0218EA0C, 4, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x50) = (s32)p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p = sub_020c6d68(g_0218EA0C, 4, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x54) = (s32)p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p = sub_020c6d68(g_0218EA0C, 31532, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x40) = (s32)p;
    sub_0201a154(p, 0, 0x7B2C);
    *(u16 *)(s + 0x58) = 0;
    *(u16 *)(s + 0x5C) = 0;
    *(s32 *)(s + 0x60) = 0;
    *(s32 *)(s + 0x48) = 0;
    *(s32 *)(s + 0x44) = 0;
    *(s8 *)(s + 0x64) = -1;
    *(s8 *)(s + 0x65) = -1;
    *(s8 *)(s + 0x66) = -1;
    *(s8 *)(s + 0x67) = -1;
    s[0x6C] = 1;
}

/* 0x022A51B4 */
void func_ov12_022A51B4(s32 mode) {
    u8 *s;
    u8 *p;
    u32 u;
    sub_02081cc4();
    sub_02081cdc();
    s = sub_02082320(func_ov12_022A5A40, 0x11D);
    *(s32 *)(s + 0x10) = (u32)func_ov12_022A5724;
    g_arm9_022AB700 = sub_020824b8(s);
    g_arm9_022AB740 = (s32)s;
    p = sub_020c6d68(g_0218EA0C, 324, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x1C) = (s32)p;
    sub_0201a154(p, 0, 0x144);
    *(s32 *)(*(u8 **)(s + 0x1C) + 0xF8) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0xFC) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0x100) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0x104) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0x108) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0x10C) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0x110) = -1;
    *(s32 *)(*(u8 **)(s + 0x1C) + 0x114) = -1;
    p = sub_020c6d68(g_0218EA0C, 4, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x20) = (s32)p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p = sub_020c6d68(g_0218EA0C, 4, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x24) = (s32)p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p = sub_020c6d68(g_0218EA0C, 356, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x28) = (s32)p;
    sub_0201a154(p, 0, 0x164);
    *(s32 *)(*(u8 **)(s + 0x28) + 4) = -1;
    p = sub_020c6d68(g_0218EA0C, 356, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x2C) = (s32)p;
    sub_0201a154(p, -1, 0x164);
    *(s32 *)(*(u8 **)(s + 0x2C) + 4) = -1;
    *(s32 *)(s + 0x30) = *(s32 *)(s + 0x2C);
    p = sub_020c6d68(g_0218EA0C, 356, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x34) = (s32)p;
    sub_0201a154(p, 0, 0x164);
    *(s32 *)(*(u8 **)(s + 0x34) + 4) = -1;
    p = sub_020c6d68(g_0218EA0C, 356, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x38) = (s32)p;
    sub_0201a154(p, 0, 0x164);
    *(s32 *)(*(u8 **)(s + 0x38) + 4) = -1;
    p = sub_020c6d68(g_0218EA0C, 4, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x4C) = (s32)p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p = sub_020c6d68(g_0218EA0C, 4, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x50) = (s32)p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p = sub_020c6d68(g_0218EA0C, 4, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x54) = (s32)p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p = sub_020c6d68(g_0218EA0C, 31532, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    *(s32 *)(s + 0x40) = (s32)p;
    sub_0201a154(p, 0, 0x7B2C);
    *(u16 *)(s + 0x58) = 0;
    *(u16 *)(s + 0x5C) = 0;
    *(s32 *)(s + 0x60) = 0;
    *(s32 *)(s + 0x48) = 0;
    *(s32 *)(s + 0x44) = 1;
    *(s8 *)(s + 0x64) = -1;
    *(s8 *)(s + 0x65) = -1;
    *(s8 *)(s + 0x66) = -1;
    *(s8 *)(s + 0x67) = -1;
    if (mode == 0) {
        s[0x6C] = 2;
    } else if (mode == 1) {
        s[0x6C] = 3;
    } else if (mode == 2) {
        s[0x6C] = 4;
    }
}

/* 0x022A56F4 */
u8 func_ov12_022A56F4(void) {
    return sub_020d5cd8() == 1;
}

/* 0x022A5710 */
void func_ov12_022A5710(void) {
    sub_020d5c40(5, 0);
}

/* 0x022A5724 */
void func_ov12_022A5724(void) {
    u8 *p;
    void *t;
    p = sub_0208245c();
    t = *(void **)(p + 0x1C);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, t);
    *(s32 *)(p + 0x1C) = 0;
    t = *(void **)(p + 0x20);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, t);
    *(s32 *)(p + 0x20) = 0;
    t = *(void **)(p + 0x24);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, t);
    *(s32 *)(p + 0x24) = 0;
    t = *(void **)(p + 0x28);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, t);
    *(s32 *)(p + 0x28) = 0;
    t = *(void **)(p + 0x2C);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, t);
    *(s32 *)(p + 0x2C) = 0;
    t = *(void **)(p + 0x34);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, t);
    *(s32 *)(p + 0x34) = 0;
    t = *(void **)(p + 0x38);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, t);
    *(s32 *)(p + 0x38) = 0;
    t = *(void **)(p + 0x4C);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, t);
    *(s32 *)(p + 0x4C) = 0;
    t = *(void **)(p + 0x50);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, t);
    *(s32 *)(p + 0x50) = 0;
    t = *(void **)(p + 0x54);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, t);
    *(s32 *)(p + 0x54) = 0;
    t = *(void **)(p + 0x40);
    if (t != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, t);
    *(s32 *)(p + 0x40) = 0;
    sub_020d9a9c(0);
    g_arm9_022AB700 = -1;
    g_arm9_022AB740 = 0;
}

/* 0x022A5914 */
void func_ov12_022A5914(void *self) {
    s32 *p = self;
    Ov12Gfx1C *g = self;
    sub_020e92e4();
    sub_02286090();
    sub_0202cb34();
    func_ov12_022A6D28(p);
    sub_0205b380();
    sub_0207ac0c();
    sub_0207ac30();
    sub_02061c68();
    sub_02061c88();
    sub_020604e8();
    sub_02060524();
    sub_0207f990(g->gfx);
    sub_0207f990(g->gfx + 0x18);
    sub_0207f990(g->gfx + 0x30);
    sub_0204d444(p[0x74 / 4]);
    sub_0204d444(p[0x78 / 4]);
    sub_0204d430(p[0x7C / 4]);
    sub_0204d430(p[0x80 / 4]);
    func_ov12_022A6A4C();
    func_ov12_022A6A9C();
}

/* 0x022A5998 */
u8 func_ov12_022A5998(void) {
    return g_arm9_022AB740 == 0;
}

/* 0x022A59B8 */
void func_ov12_022A59B8(s32 unused, s32 mode) {
    Ov12Obj5A40 *p;
    void *t;
    p = sub_02082478(g_arm9_022AB700);
    if (p == 0 || mode == 0) {
        return;
    }
    switch (mode) {
    case 1:
        t = sub_020d9aa8();
        sub_020075bc(t, p->p28, 0x164);
        if (p->p28[1] == -1) {
            p->w60 = 0;
        } else {
            p->w60 = 1;
        }
        break;
    case 2:
        t = sub_020d9aa8();
        p->w60 = 2;
        sub_020075bc(t, p->p20, 4);
        break;
    }
}

/* 0x022A5A40 */
void func_ov12_022A5A40(void)
{
    Ov12Obj5A40 *o;

    o = sub_0208245c();
    switch (o->h58) {
    case 0:
        sub_0204becc(0x1c);
        sub_0202a610(3);
        sub_0201a0e8(o->p40, &g_021357C8, 0x7b2c);
        sub_020d9a9c(func_ov12_022A59B8);
        o->h58 = 1;
        break;
    case 1:
        sub_020d9a74();
        o->h58 = 0x32;
        break;
    case 0x32:
        sub_0202eb88(9);
        sub_020603a0();
        sub_020603f0();
        sub_0204b62c(0, 0, 0);
        sub_0204b62c(1, 0, 0);
        sub_0204b62c(2, 0, 0);
        sub_0204b62c(3, 0, 0);
        sub_0204b64c(0, 0, 0);
        sub_0204b64c(1, 0, 0);
        sub_0204b64c(2, 0, 0);
        sub_0204b64c(3, 0, 0);
        sub_0204e82c(3, 2);
        sub_0204e848(2, 1);
        func_ov12_022A69B4();
        o->h58++;
        break;
    case 0x33:
        *(volatile u16 *)0x4000304 |= 0x8000;
        sub_0207f158(o->p1c, 0xbc, 0, 0);
        sub_0207f194(o->p1c + 0x18, 0xbc, 0, 0);
        o->w74 = sub_0204d180(1, 0xc, 6, 1, 0x2710);
        o->w78 = sub_0204d180(0x11, 8, 6, 1, 0x2710);
        o->w7c = sub_0204d1b0(1, 0xc, 6, 1, 0x2710);
        o->w80 = sub_0204d1b0(0x11, 8, 6, 1, 0x2710);
        if (o->b6c == 4) {
            sub_020075bc((u8 *)sub_020d9c24() + 4, o->p34, 0x164);
            sub_020075bc((u8 *)sub_020d9c24() + 0x168, o->p38, 0x164);
            o->h58 = 0x1f6;
        } else {
            sub_0205b350(0, 0xf);
            o->s84.f.w0 = 0x7f;
            o->s84.f.w4 = 0;
            o->s84.f.h8 = 0;
            o->s84.f.ha = 0;
            o->s84.f.hc = 0;
            o->s84.f.he = 0;
            o->s84.f.w10 = 0;
            o->h58 = 0x3c;
            o->h5c = 0;
        }
        break;
    case 0x3c:
        if (o->h5c++ < 2) {
            break;
        }
        sub_020e8fec(o->s84.words, 10, 1, 0);
        sub_02285174(0, 10, 0);
        o->h58++;
        o->h5c = 0;
        break;
    case 0x3d:
        if (o->h5c++ < 4) {
            break;
        }
        o->h5a = 0;
        o->h5c = 0;
        o->h58 = 0x64;
        switch (o->b6c) {
        case 1:
            o->h58 = 0x64;
            break;
        case 2:
            o->h58 = 0x78;
            break;
        case 3:
            o->h58 = 0x8c;
            break;
        case 0:
        case 4:
            break;
        }
        break;
    case 0x64:
        func_ov12_022A7CB8(o, 0);
        break;
    case 0x65:
        o->h58 = 0xc8;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x66:
        o->h58 = 0x44c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x67:
        o->h58 = 0x3c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x6d:
        o->h58 = 0x578;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x78:
        func_ov12_022A8140(o, 0);
        break;
    case 0x79:
        o->h58 = 0xdc;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x7a:
        o->h58 = 0x44c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x7b:
        o->h58 = 0x3c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x81:
        o->h58 = 0x578;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x8c:
        func_ov12_022A85C8(o, 0);
        break;
    case 0x8d:
        o->h58 = 0xf0;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x8e:
        o->h58 = 0x44c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x8f:
        o->h58 = 0x3c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x95:
        o->h58 = 0x578;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0xc8:
        func_ov12_022A8978(o, 0);
        break;
    case 0xc9:
        o->h58 = 0x3c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0xca:
        o->h58 = 0x190;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0xd1:
        o->h58 = 0x578;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0xdc:
        func_ov12_022A9164(o, 0);
        break;
    case 0xdd:
        o->h58 = 0x3c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0xde:
        o->h58 = 0x44c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0xe5:
        o->h58 = 0x578;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0xf0:
        func_ov12_022A99E4(o, 0);
        break;
    case 0xf1:
        o->h58 = 0x3c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0xf2:
        o->h58 = 0x1f4;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0xf9:
        o->h58 = 0x578;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x12c:
        func_ov12_022AA2BC(o, 0);
        break;
    case 0x12d:
        switch (o->b6c) {
        case 1:
            o->h58 = 0x190;
            break;
        case 2:
            o->h58 = 0x44c;
            break;
        case 3:
            o->h58 = 0x1f4;
            break;
        }
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x12e:
        o->h58 = 0x270f;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x190:
        func_ov12_022AA6C8(o, 0);
        break;
    case 0x191:
        o->h58 = 0x3c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x192:
        o->h58 = 0x44c;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x199:
        o->h58 = 0x578;
        o->h5a = 0;
        o->h5c = 0;
        break;
    case 0x1f4:
        o->h58 = 0x1f7;
        break;
    case 0x1f5:
        if (sub_0205b318() == 0) {
            break;
        }
        o->h58++;
        break;
    case 0x1f6:
        func_ov12_022AA9E4(o, 0);
        break;
    case 0x1f7:
        func_ov12_022A5914(o);
        o->h58++;
        break;
    case 0x1f8:
        sub_020823d8(o);
        break;
    case 0x258:
        sub_0205b32c();
        o->h58++;
        break;
    case 0x259:
        if (sub_0205b318() != 0) {
            o->h58 = 0x270f;
        }
        break;
    case 0x3e8:
        if (o->h5c++ < 5) {
            break;
        }
        o->h58++;
        break;
    case 0x3e9:
        o->h5c = 0;
        o->h58 = 0x270f;
        break;
    case 0x44c:
        o->h5c = 0;
        o->h58++;
        break;
    case 0x44d:
        if (o->h5c++ < 10) {
            break;
        }
        func_ov12_022A5914(o);
        o->h5c = 0;
        o->h58++;
        break;
    case 0x44e:
        o->h58 = 0x270f;
        break;
    case 0x514:
        sub_020e92e4();
        sub_02286090();
        sub_0202cb34();
        sub_02061c68();
        sub_02061c88();
        sub_020604e8();
        sub_02060524();
        o->h58 = 0x578;
        break;
    case 0x578:
        func_ov12_022A5914(o);
        o->h58 = 0x57a;
        break;
    case 0x57a:
        if (sub_020d9a54() == 1) {
            sub_0201a0e8(&g_021357C8, o->p40, 0x7b2c);
            sub_020d9a2c();
        }
        o->h58 = 0x270f;
        break;
    case 0x270f:
        func_ov12_022A5914(o);
        o->h58 = 0x2711;
        break;
    case 0x2711:
        sub_020823d8(o);
        o->h58++;
        break;
    }
}

/* 0x022A66D4 */
void func_ov12_022A66D4(DigimonData *p, void *src)
{
    s32 t;
    s32 div;
    s32 up;
    s16 old;
    Info022A66D4 *info;

    t = p->id;
    sub_020075bc(src, p, sizeof(*p));
    p->id = t;
    if (!(p->flags & 0x80)) {
        div = 10;
        if ((info = sub_020d9b24())->kind == 1) {
            if (sub_020cc8c4() == 1 && ((info = sub_020d9b24())->area & 0xF) == 0) {
                div = 5;
            }
            if (sub_020cc8cc() == 1 && ((info = sub_020d9b24())->area & 0xF) == 1) {
                div = 5;
            }
        }
        p->hpMax += p->hpMax / div;
        if (p->hpMax >= 9999) {
            p->hpMax = 9999;
        }
        p->hp = p->hpMax;
        p->mpMax += p->mpMax / div;
        if (p->mpMax >= 9999) {
            p->mpMax = 9999;
        }
        p->mp = p->mpMax;
        p->stat[0] += (s16)(p->stat[0] / div);
        if (p->stat[0] >= 999) {
            p->stat[0] = 999;
        }
        p->stat[1] += (s16)(p->stat[1] / div);
        if (p->stat[1] >= 999) {
            p->stat[1] = 999;
        }
        p->stat[2] += (s16)(p->stat[2] / div);
        if (p->stat[2] >= 999) {
            p->stat[2] = 999;
        }
        p->stat[3] += (s16)(p->stat[3] / div);
        if (p->stat[3] >= 999) {
            p->stat[3] = 999;
        }
        old = p->unk52;
        up = old / div;
        p->unk52 += (s16)up;
        if (p->unk52 >= 99) {
            p->unk52 = 99;
        }
        if (up > 0 && p->level < 99 && p->level == old) {
            p->unk9C = sub_02055810(p, p->level);
        }
    }
    sub_02030b7c(p, 0x80);
    sub_02033208(p->species);
    sub_020330b8(p->species);
    sub_020d9ac4();
}

/* 0x022A68E4 */
void func_ov12_022A68E4(void *rec, void *src) {
    s32 *p1 = rec;
    u8 *p2 = src;
    s32 *q;
    s32 t;
    sub_02033208(*(s32 *)(p2 + 4));
    q = sub_02032b4c(sub_02030c64(*(s32 *)(p2 + 4)));
    t = *q;
    sub_0201a0e8(q, p2, 0x164);
    *q = t;
    q[0x4A] = *(s32 *)(p2 + 0x128);
    q[0x49] = sub_0205b330();
    sub_02030b7c(q, 2);
    sub_02030b7c(p1, 4);
    sub_020cd744(p1[0]);
    sub_020d9ac4();
}

/* 0x022A6954 */
void func_ov12_022A6954(void *rec, void *src) {
    s32 *p1 = rec;
    u8 *p2 = src;
    s32 *q;
    q = sub_02032ae4(*(s32 *)(p2 + 0x128));
    sub_0201a0e8(q, p2, 0x164);
    q[0] = *(s32 *)(p2 + 0x128);
    q[0x4A] = 0;
    q[0x49] = 0;
    sub_02030bb0(q, 4);
    sub_02030bb0(q, 2);
    sub_02030d14(p1[0]);
    sub_020d9ac4();
}

/* 0x022A69B4 */
void func_ov12_022A69B4(void) {
    sub_0204edbc(2, 0, 0xE);
    sub_0204edbc(1, 1, 0xE);
    sub_0204edbc(4, 3, 0xE);
    sub_0204edbc(5, 2, 0xE);
    sub_0204ef08(2, 4, 0xE);
    sub_0204ef08(1, 5, 0xE);
    sub_0204ef08(5, 6, 0xE);
    sub_0204ef08(0, 7, 0xF);
    sub_0204ef08(4, 8, 0xF);
}

/* 0x022A6A4C */
void func_ov12_022A6A4C(void) {
    sub_0204f208(2);
    sub_0204f208(1);
    sub_0204f208(4);
    sub_0204f208(5);
    sub_0204f25c(2);
    sub_0204f25c(1);
    sub_0204f25c(5);
    sub_0204f25c(0);
    sub_0204f25c(4);
}

/* 0x022A6A9C */
void func_ov12_022A6A9C(void) {
    u16 *q;
    sub_020074a4(0, (void *)0x6000000, 0x80000);
    sub_020074a4(0, (void *)0x6400000, 0x40000);
    sub_020074a4(0, (void *)0x7000000, 0x400);
    sub_020014f8();
    sub_020014e4();
    sub_020014c0();
    sub_0200149c();
    sub_020074a4(0, (void *)0x6200000, 0x20000);
    sub_020074a4(0, (void *)0x6600000, 0x20000);
    sub_020074a4(0, (void *)0x7000400, 0x400);
    sub_0200144c();
    sub_02001438();
    sub_02001410();
    sub_020013e8();
    q = (u16 *)REG_BLDCNT_ADDR;
    *q = 0;
    q[0x800] = 0;
}

/* 0x022A6B40 */
void func_ov12_022A6B40(void *self) {
    u8 *p = self;
    const s16 *t;
    s32 i;
    s32 j;
    u8 *q;
    t = g_arm9_022AB6DC;
    *(s16 *)(*(u8 **)(p + 0x4C)) = 0;
    *(s32 *)(p + 0x70) = sub_0202a7c4(0x30, *(s16 *)(*(u8 **)(p + 0x4C)), func_ov12_022A6E1C);
    for (i = 0, j = 0; i < 3; i++, j += 4) {
        sub_0202b93c(t[j], t[j + 1], t[j + 2], t[j + 3], 0, *(s32 *)(p + 0x70));
    }
    q = (u8 *)sub_02082478(*(s32 *)(p + 0x70));
    func_ov12_022A76B4(0, *(DigimonData **)(p + 0x30), 7, 6, 0, 2, 0);
    sub_0207f324(*(u8 **)(p + 0x1C) + 0x30, 0xBA, 1, 10, 4, 6, 0, 0x1B, 0x18, 4, 0x40, 0x40);
    sub_0207f710(*(u8 **)(p + 0x1C) + 0x30, 1, 10, 4, 0xC, 0, 0x20, 0x18, 4, 0x40, 0x40);
    sub_0207f710(*(u8 **)(p + 0x1C) + 0x30, 1, 10, 0xC, 0x12, 8, 0x25, 8, 4, 0x40, 0x40);
    q[0x50] = 0;
    sub_0207ef4c(0xC, 4, sub_0203df2c(0x34), 0, 0x38);
    sub_0207ef4c(0xC, 10, sub_0203df2c(0x35), 0, 0x58);
}

/* 0x022A6D28 */
void func_ov12_022A6D28(void *self) {
    s32 *p = self;
    Ov12Gfx1C *g = self;
    Ov12Blk b;
    if (p[0x70 / 4] != -1) {
        sub_0202b404(p[0x70 / 4]);
        p[0x70 / 4] = -1;
    }
    func_ov12_022A7B0C(0);
    func_ov12_022A7B0C(1);
    sub_0207f990(g->gfx + 0x30);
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
    sub_0204a3d0(&b);
    b.f6 = 4;
    b.f8 = 0xC;
    sub_0204a3d0(&b);
    b.f6 = 0xC;
    b.f8 = 0x12;
    sub_0204a3d0(&b);
    sub_0207eee8(0xC, 4, 0x1C, 2);
    sub_0207eee8(0xC, 10, 0x1C, 2);
}

/* 0x022A6E1C */
void func_ov12_022A6E1C(s32 a, s32 b, u8 *q) {
    s32 r;
    s32 changed;
    u8 *p;
    DigimonData *x;
    u16 *h;
    p = (u8 *)sub_02082478(g_arm9_022AB700);
    r = sub_020824b8(q);
    changed = 0;
    sub_0208118c();
    sub_0208119c();
    if (a != -1) {
        h = *(u16 **)(p + 0x4C);
        if (*h != a) {
            *h = a;
            changed = 1;
        }
    }
    if (q[0x50] == 0) {
        x = *(DigimonData **)(p + 0x28);
        if (x->species != -1) {
            func_ov12_022A76B4(1, x, 7, 0xC, 0x14, 2, 1);
            q[0x50] = 1;
        } else {
            func_ov12_022A7B0C(1);
            q[0x50] = 2;
        }
    } else if (q[0x50] == 1) {
        if (*(s32 *)(p + 0x60) != 1 && *(s32 *)(*(u8 **)(p + 0x28) + 4) == -1) {
            func_ov12_022A7B0C(1);
            if (**(u16 **)(p + 0x4C) == 1) {
                sub_02286030(0);
            }
            q[0x50] = 2;
        }
    } else if (q[0x50] == 2) {
        x = *(DigimonData **)(p + 0x28);
        if (x->species != -1) {
            func_ov12_022A76B4(1, x, 7, 0xC, 0x14, 2, 1);
            if (**(u16 **)(p + 0x4C) == 1) {
                sub_02286030(*(void **)(p + 0x28));
            }
            q[0x50] = 1;
        }
    }
    if (changed == 1) {
        switch (**(u16 **)(p + 0x4C)) {
        case 0:
            sub_02286030(*(void **)(p + 0x30));
        sub_0207f710(*(u8 **)(p + 0x1C) + 0x30, 1, 10, 4, 6, 0, 27, 24, 4, 0x40, 0x40);
        sub_0207f710(*(u8 **)(p + 0x1C) + 0x30, 1, 10, 4, 12, 0, 32, 24, 4, 0x40, 0x40);
        sub_0207f710(*(u8 **)(p + 0x1C) + 0x30, 1, 10, 12, 18, 8, 37, 8, 4, 0x40, 0x40);
            break;
        case 1:
            if (q[0x50] == 1) {
                sub_02286030(*(void **)(p + 0x28));
            } else {
                sub_02286030(0);
            }
        sub_0207f710(*(u8 **)(p + 0x1C) + 0x30, 1, 10, 4, 6, 0, 32, 24, 4, 0x40, 0x40);
        sub_0207f710(*(u8 **)(p + 0x1C) + 0x30, 1, 10, 4, 12, 0, 27, 24, 4, 0x40, 0x40);
        sub_0207f710(*(u8 **)(p + 0x1C) + 0x30, 1, 10, 12, 18, 8, 37, 8, 4, 0x40, 0x40);
            break;
        case 2:
            sub_02286030(0);
        sub_0207f710(*(u8 **)(p + 0x1C) + 0x30, 1, 10, 4, 6, 0, 32, 24, 4, 0x40, 0x40);
        sub_0207f710(*(u8 **)(p + 0x1C) + 0x30, 1, 10, 4, 12, 0, 32, 24, 4, 0x40, 0x40);
        sub_0207f710(*(u8 **)(p + 0x1C) + 0x30, 1, 10, 12, 18, 0, 37, 8, 4, 0x40, 0x40);
            break;
        }
    }
    if ((sub_02080abc() & 1) != 0 || sub_0202b828(r) != 0) {
        if (**(u16 **)(p + 0x4C) == 0) {
            func_ov12_022A6D28(p);
            *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 2;
            sub_0207eee8(0x10, 4, 0xC, 2);
            sub_0207eee8(0x10, 10, 0xC, 2);
            return;
        }
        if (**(u16 **)(p + 0x4C) == 2) {
            if (*(s32 *)(*(u8 **)(p + 0x28) + 4) != -1) {
                func_ov12_022A6D28(p);
                *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
                return;
            }
            return;
        }
        return;
    }
    if ((sub_02080abc() & 2) != 0) {
        func_ov12_022A6D28(p);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 2;
        return;
    }
}

/* 0x022A7358 */
void func_ov12_022A7358(void *self) {
    u8 *p = self;
    s32 i;
    *(s16 *)(*(u8 **)(p + 0x4C)) = 0;
    *(s32 *)(*(u8 **)(p + 0x1C) + 0x118) = sub_0202e4f8(0x218, 0x38, 0xA0, 9, 0, 0, 0, 1);
    *(s32 *)(*(u8 **)(p + 0x1C) + 0x11C) = sub_0202e4f8(0x218, 0x78, 0xA0, 9, 0, 0, 0, 2);
    *(s32 *)(*(u8 **)(p + 0x1C) + 0x120) = sub_0202e4f8(0x218, 0xB8, 0xA0, 9, 0, 0, 0, 4);
    *(s16 *)(*(u8 **)(p + 0x4C)) = 0;
    *(s32 *)(p + 0x70) = sub_0202a7c4(0, *(s16 *)(*(u8 **)(p + 0x4C)), func_ov12_022A74E0);
    for (i = 0; i < 3; i++) {
        sub_0202ba14((s16)((s32 *)(*(u8 **)(p + 0x1C) + 0x118))[i], 0, *(s32 *)(p + 0x70));
    }
    *(s16 *)((u8 *)sub_02082478(*(s32 *)(p + 0x70)) + 0x50) = 0;
}

/* 0x022A7478 */
void func_ov12_022A7478(void *self) {
    u8 *p = self;
    s32 i;
    if (*(s32 *)(p + 0x70) != -1) {
        sub_0202b404(*(s32 *)(p + 0x70));
        *(s32 *)(p + 0x70) = -1;
    }
    for (i = 0; i < 3; i++) {
        sub_0207ad14(((s32 *)(*(u8 **)(p + 0x1c) + 0x118))[i]);
    }
}

/* 0x022A74C0 */
void func_ov12_022A74C0(void *self) {
    u8 *p = self;
    sub_0202b7b8(*(s32 *)(p + 0x70));
}

/* 0x022A74D0 */
void func_ov12_022A74D0(void *self) {
    u8 *p = self;
    sub_0202b7d4(*(s32 *)(p + 0x70));
}

/* 0x022A74E0 */
void func_ov12_022A74E0(s32 a, s32 b, void *c) {
    s32 r;
    u8 *p;
    s32 changed;
    u16 *q;
    p = (u8 *)sub_02082478(g_arm9_022AB700);
    r = sub_020824b8(c);
    changed = 0;
    if (a != -1) {
        q = *(u16 **)(p + 0x4C);
        if (*q != a) {
            changed = 1;
            *q = a;
        }
    }
    if (changed == 1) {
        switch (**(u16 **)(p + 0x4C)) {
        case 0:
            sub_0207c078(*(s32 *)(*(u8 **)(p + 0x1C) + 0x118), 1, -1);
            sub_0207c078(*(s32 *)(*(u8 **)(p + 0x1C) + 0x11C), 2, -1);
            sub_0207c078(*(s32 *)(*(u8 **)(p + 0x1C) + 0x120), 4, -1);
            break;
        case 1:
            sub_0207c078(*(s32 *)(*(u8 **)(p + 0x1C) + 0x118), 0, -1);
            sub_0207c078(*(s32 *)(*(u8 **)(p + 0x1C) + 0x11C), 3, -1);
            sub_0207c078(*(s32 *)(*(u8 **)(p + 0x1C) + 0x120), 4, -1);
            break;
        case 2:
            sub_0207c078(*(s32 *)(*(u8 **)(p + 0x1C) + 0x118), 0, -1);
            sub_0207c078(*(s32 *)(*(u8 **)(p + 0x1C) + 0x11C), 2, -1);
            sub_0207c078(*(s32 *)(*(u8 **)(p + 0x1C) + 0x120), 5, -1);
            break;
        }
    }
    if ((sub_02080abc() & 1) == 0 && sub_0202b828(r) == 0) {
        return;
    }
    switch (**(u16 **)(p + 0x4C)) {
    case 0:
        if (*(u16 *)(p + 0x5A) != 0x16) return;
        func_ov12_022A74C0(p);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        return;
    case 1:
        if (*(u16 *)(p + 0x5A) != 0xD) return;
        func_ov12_022A74C0(p);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        return;
    case 2:
        func_ov12_022A7478(p);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 2;
        return;
    }
}

/* 0x022A76B4 */
void func_ov12_022A76B4(s32 idx, DigimonData *mon, s32 x, s32 y, u16 tile, s32 pal, u16 sprPal)
{
    Task022A76B4 *task;
    Text022A76B4 *text;
    Panel022A76B4 *panel;
    u16 *str;
    u16 *levelStr;
    s32 w;
    s32 iconY;
    s32 sprY;
    s32 iconX;
    s32 sprX;

    if (g_arm9_022AB740 == 0 || mon == 0) {
        return;
    }
    task = sub_02082478(g_arm9_022AB700);
    panel = &task->scene->panel;
    panel->x[idx] = x;
    panel->y[idx] = y;
    panel->pal[idx] = pal;
    panel->sprPal[idx] = sprPal;

    if (panel->name[idx].w != 0 && panel->name[idx].h != 0) {
        sub_02051bc4(&panel->name[idx]);
        sub_0201a154(&panel->name[idx], 0, sizeof(Text022A76B4));
    }
    text = &panel->name[idx];
    str = sub_020304ec(mon);
    w = sub_020743d4(str);
    text->h4 = 2;
    text->tile = tile + 1;
    text->color = 1;
    text->w = w;
    text->h = 2;
    text->chr = (s32)sub_0204a05c(text->w * 64);
    text->map = (s32)sub_0204a05c(text->w * 4);
    text->bg = 1;
    sub_02051330(text);
    sub_02052a0c(text, str, 0, 9999);
    sub_02052474(x + 3, y + 1, text);

    if (panel->sprFrame[idx] != -1) {
        sub_0207ad14(panel->sprFrame[idx]);
        panel->sprFrame[idx] = -1;
    }
    iconY = y * 8 + 0x18;
    iconX = x * 8;
    sprY = (s16)iconY;
    sprX = (s16)(iconX + 0x70);
    panel->sprFrame[idx] = sub_0207aaa8(0x1EF, sprX, sprY, pal, 0);
    sub_0207d358(panel->sprFrame[idx], 0);
    sub_0207d298(panel->sprFrame[idx], 0);

    if (panel->sprType[idx] != -1) {
        sub_0207ad14(panel->sprType[idx]);
        panel->sprType[idx] = -1;
    }
    panel->sprType[idx] = sub_0207aaa8(0x93, sprX, sprY, pal, 0);
    sub_0207c078(panel->sprType[idx], sub_020cce50(mon->stage, 0), -1);
    sub_0207d358(panel->sprType[idx], 1);
    sub_0207d298(panel->sprType[idx], 0);

    if (panel->level[idx].w != 0 && panel->level[idx].h != 0) {
        sub_02051bc4(&panel->level[idx]);
        sub_0201a154(&panel->level[idx], 0, sizeof(Text022A76B4));
    }
    text = &panel->level[idx];
    levelStr = sub_0204a05c(6);
    sub_0203d86c(mon->level, 2, levelStr, 0);
    w = sub_020743d4(levelStr);
    text->h4 = 2;
    text->tile = tile + 0x11;
    text->color = 5;
    text->w = w;
    text->h = 2;
    text->chr = (s32)sub_0204a05c(text->w * 64);
    text->map = (s32)sub_0204a05c(text->w * 4);
    text->bg = 3;
    sub_02051330(text);
    sub_02052a0c(text, levelStr, 0, 9999);
    sub_02052474(x + 0x11, y + 2, text);

    if (panel->sprAttr[idx] != -1) {
        sub_0207ad14(panel->sprAttr[idx]);
        panel->sprAttr[idx] = -1;
    }
    panel->sprAttr[idx] = sub_02033448(mon->unk1A, sprX, sprY, pal, 0xFFFF);
    sub_0207d298(panel->sprAttr[idx], 0);

    if (panel->sprIcon[idx] != -1) {
        sub_02061d5c(panel->sprIcon[idx]);
        panel->sprIcon[idx] = -1;
    }
    panel->sprIcon[idx] = sub_02060a74(sub_02030698(mon->species), iconX, iconY, sprPal);
    sub_02066e84(panel->sprIcon[idx], 0);
    sub_02061b58(panel->sprIcon[idx], 0x40000);
}

/* 0x022A7B0C */
void func_ov12_022A7B0C(s32 idx) {
    Q022A7B0C *task;
    S022A7B0C *s;
    Ov12Blk b;

    if (g_arm9_022AB740 == 0) {
        return;
    }
    task = sub_02082478(g_arm9_022AB700);
    s = &task->p->s;
    if (s->e0[idx].a != 0 && s->e0[idx].b != 0) {
        sub_02051bc4(&s->e0[idx]);
        sub_0201a154(&s->e0[idx], 0, 0x28);
    }
    if (s->e1[idx].a != 0 && s->e1[idx].b != 0) {
        sub_02051bc4(&s->e1[idx]);
        sub_0201a154(&s->e1[idx], 0, 0x28);
    }
    b.f0 = 2;
    b.f2 = 0;
    b.f4 = 0;
    b.f6 = s->h0[idx];
    b.f8 = s->h1[idx];
    b.fa = 0;
    b.fc = 0;
    b.fe = 0x18;
    b.f10 = 4;
    b.f14 = 0;
    b.f18 = 0x20;
    b.f1a = 0x20;
    sub_0204a3d0(&b);
    if (s->w0[idx] != -1) {
        sub_0207ad14(s->w0[idx]);
        s->w0[idx] = -1;
    }
    if (s->w1[idx] != -1) {
        sub_0207ad14(s->w1[idx]);
        s->w1[idx] = -1;
    }
    if (s->w2[idx] != -1) {
        sub_0207ad14(s->w2[idx]);
        s->w2[idx] = -1;
    }
    if (s->w3[idx] == -1) {
        return;
    }
    sub_02061d5c(s->w3[idx]);
    s->w3[idx] = -1;
}

/* 0x022A7CB8 */
void func_ov12_022A7CB8(void *self, s32 unused) {
    u8 *p = self;
    s32 r;
    s32 *q;
    if (*(u16 *)(p + 0x5A) < 0x2328) {
        r = sub_020d99ec();
        if (r != 0) {
            if ((r & 1) != 0) {
                sub_020d9a2c();
            }
            *(u16 *)(p + 0x5A) = 0x2328;
        }
    }
    switch (*(u16 *)(p + 0x5A)) {
    case 0:
        if (sub_020d9a90() == 1) {
            return;
        }
        sub_0201a154(*(void **)(p + 0x2C), 0, 0x164);
        *(s32 *)(*(u8 **)(p + 0x2C) + 4) = -1;
        sub_020d9a84(*(void **)(p + 0x2C), 0x164, 1);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 1:
        if (sub_020d9a90() != 1) {
            *(u16 *)(p + 0x5A) = 5;
        }
        break;
    case 5:
        r = sub_020e9320();
        if (r == 1) {
            *(u16 *)(p + 0x5A) = 10;
            return;
        }
        if (r == 2) {
            *(u16 *)(p + 0x5A) = 0x14;
        }
        break;
    case 10:
        q = sub_020e9400();
        if (q != 0) {
            *(s32 *)(p + 0x48) = *q;
        }
        sub_020e9424(p + 0x84);
        sub_020e92e4();
        sub_02286090();
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 11:
        switch (sub_0205b2b8(sub_02032ae4(*(s32 *)(p + 0x48)))) {
        case 0:
            *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 1;
            return;
        case 1:
            *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 1;
            return;
        case 2:
            sub_0202c1a8(0x8A, 1, 10, 8, 10, 2);
            *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
            return;
        case 3:
            sub_0202c1a8(0x8B, 1, 10, 8, 10, 2);
            *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
            return;
        case 4:
            sub_0202c1a8(0x8C, 1, 10, 8, 10, 2);
            *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
            return;
        case 5:
            sub_0202c1a8(0x8D, 1, 10, 8, 10, 2);
            *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
            return;
        case -1:
            sub_02006fdc();
            return;
        }
        break;
    case 12:
        if (sub_0202cbf8() == 1) {
            return;
        }
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 3;
        *(u16 *)(p + 0x5C) = 0;
        break;
    case 0x14:
        sub_020e92e4();
        sub_02286090();
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 0x15:
        sub_0202c1a8(0x6B, 1, 10, 8, 10, 0);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 0x16:
        switch (sub_0202cbc4()) {
        case 0:
            sub_0202cb34();
            *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 2;
            *(u16 *)(p + 0x5C) = 0;
            return;
        case 1:
            sub_0202cb34();
            *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 3;
            *(u16 *)(p + 0x5C) = 0;
            return;
        }
        break;
    case 0x2328:
        sub_020e92e4();
        sub_02286090();
        sub_0202cb34();
        if (sub_020d9a54() == 1) {
            *(u16 *)(p + 0x5A) = 0x270F;
        } else {
            *(u16 *)(p + 0x5A) = 0x2332;
        }
        break;
    case 0x2332:
        sub_0202c1ec(sub_0203df14(0x42), 1, 8, 10, 2);
        *(u16 *)(p + 0x5A) = 0x233C;
        break;
    case 0x233C:
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        *(u16 *)(p + 0x5A) = 0x270F;
        break;
    case 0x270F:
        *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 9;
        break;
    }
}

/* 0x022A8140 */
void func_ov12_022A8140(void *self, s32 unused) {
    u8 *p = self;
    s32 r;
    s32 *q;
    if (*(u16 *)(p + 0x5A) < 0x2328) {
        r = sub_020d99ec();
        if (r != 0) {
            if ((r & 1) != 0) {
                sub_020d9a2c();
            }
            *(u16 *)(p + 0x5A) = 0x2328;
        }
    }
    switch (*(u16 *)(p + 0x5A)) {
    case 0:
        if (sub_020d9a90() == 1) {
            return;
        }
        sub_0201a154(*(void **)(p + 0x2C), 0, 0x164);
        *(s32 *)(*(u8 **)(p + 0x2C) + 4) = -1;
        sub_020d9a84(*(void **)(p + 0x2C), 0x164, 1);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 1:
        if (sub_020d9a90() != 1) {
            *(u16 *)(p + 0x5A) = 5;
        }
        break;
    case 5:
        r = sub_020e9320();
        if (r == 1) {
            *(u16 *)(p + 0x5A) = 10;
            return;
        }
        if (r == 2) {
            *(u16 *)(p + 0x5A) = 0x14;
        }
        break;
    case 10:
        q = sub_020e9400();
        if (q != 0) {
            *(s32 *)(p + 0x48) = *q;
        }
        sub_020e9424(p + 0x84);
        sub_020e92e4();
        sub_02286090();
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 11:
        switch (sub_0205b2b8(sub_02032ae4(*(s32 *)(p + 0x48)))) {
        case 0:
            *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 1;
            return;
        case 1:
            *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 1;
            return;
        case 2:
            sub_0202c1a8(0x8F, 1, 10, 8, 10, 2);
            *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
            return;
        case 3:
            sub_0202c1a8(0x90, 1, 10, 8, 10, 2);
            *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
            return;
        case 4:
            sub_0202c1a8(0x91, 1, 10, 8, 10, 2);
            *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
            return;
        case 5:
            sub_0202c1a8(0x92, 1, 10, 8, 10, 2);
            *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
            return;
        case -1:
            sub_02006fdc();
            return;
        }
        break;
    case 12:
        if (sub_0202cbf8() == 1) {
            return;
        }
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 3;
        *(u16 *)(p + 0x5C) = 0;
        break;
    case 0x14:
        sub_020e92e4();
        sub_02286090();
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 0x15:
        sub_0202c1a8(0x75, 1, 10, 8, 10, 0);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 0x16:
        switch (sub_0202cbc4()) {
        case 0:
            sub_0202cb34();
            *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 2;
            *(u16 *)(p + 0x5C) = 0;
            return;
        case 1:
            sub_0202cb34();
            *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 3;
            *(u16 *)(p + 0x5C) = 0;
            return;
        }
        break;
    case 0x2328:
        sub_020e92e4();
        sub_02286090();
        sub_0202cb34();
        if (sub_020d9a54() == 1) {
            *(u16 *)(p + 0x5A) = 0x270F;
        } else {
            *(u16 *)(p + 0x5A) = 0x2332;
        }
        break;
    case 0x2332:
        sub_0202c1ec(sub_0203df14(0x42), 1, 8, 10, 2);
        *(u16 *)(p + 0x5A) = 0x233C;
        break;
    case 0x233C:
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        *(u16 *)(p + 0x5A) = 0x270F;
        break;
    case 0x270F:
        *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 9;
        break;
    }
}

/* 0x022A85C8 */
void func_ov12_022A85C8(void *self, s32 unused) {
    u8 *p = self;
    s32 r;
    s32 *q;
    if (*(u16 *)(p + 0x5A) < 0x2328) {
        r = sub_020d99ec();
        if (r != 0) {
            if ((r & 1) != 0) {
                sub_020d9a2c();
            }
            *(u16 *)(p + 0x5A) = 0x2328;
        }
    }
    switch (*(u16 *)(p + 0x5A)) {
    case 0:
        if (sub_020d9a90() == 1) {
            return;
        }
        sub_0201a154(*(void **)(p + 0x2C), 0, 0x164);
        *(s32 *)(*(u8 **)(p + 0x2C) + 4) = -1;
        sub_020d9a84(*(void **)(p + 0x2C), 0x164, 1);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 1:
        if (sub_020d9a90() != 1) {
            *(u16 *)(p + 0x5A) = 5;
        }
        break;
    case 5:
        r = sub_020e9320();
        if (r == 1) {
            *(u16 *)(p + 0x5A) = 10;
            return;
        }
        if (r == 2) {
            *(u16 *)(p + 0x5A) = 0x14;
        }
        break;
    case 10:
        q = sub_020e9400();
        if (q != 0) {
            *(s32 *)(p + 0x48) = *q;
        }
        sub_020e9424(p + 0x84);
        sub_020e92e4();
        sub_02286090();
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 11:
        q = sub_02032ae4(*(s32 *)(p + 0x48));
        if (q[0x124 / 4] != sub_0205b330()) {
            sub_0202c1a8(0x88, 1, 10, 8, 10, 2);
            *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
            return;
        }
        *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 1;
        break;
    case 12:
        if (sub_0202cbf8() == 1) {
            return;
        }
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 3;
        *(u16 *)(p + 0x5C) = 0;
        break;
    case 0x14:
        sub_020e92e4();
        sub_02286090();
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 0x15:
        sub_0202c1a8(0x75, 1, 10, 8, 10, 0);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 0x16:
        switch (sub_0202cbc4()) {
        case 0:
            sub_0202cb34();
            *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 2;
            *(u16 *)(p + 0x5C) = 0;
            return;
        case 1:
            sub_0202cb34();
            *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 3;
            *(u16 *)(p + 0x5C) = 0;
            return;
        }
        break;
    case 0x2328:
        sub_020e92e4();
        sub_02286090();
        sub_0202cb34();
        if (sub_020d9a54() == 1) {
            *(u16 *)(p + 0x5A) = 0x270F;
        } else {
            *(u16 *)(p + 0x5A) = 0x2332;
        }
        break;
    case 0x2332:
        sub_0202c1ec(sub_0203df14(0x42), 1, 8, 10, 2);
        *(u16 *)(p + 0x5A) = 0x233C;
        break;
    case 0x233C:
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        *(u16 *)(p + 0x5A) = 0x270F;
        break;
    case 0x270F:
        *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 9;
        break;
    }
}

/* 0x022A8978 */
void func_ov12_022A8978(void *self, s32 unused)
{
    Ov12BigObj2 *p = self;
    s32 r;
    s32 v;
    s32 *q;
    s16 t;

    r = sub_020d99ec();
    switch (p->state) {
    case 0:
        q = (s32 *)sub_02032ae4(p->a48);
        sub_020075bc(q, p->a2c, 0x164);
        p->a2c[0] = 0;
        v = q[0];
        p->a2c[74] = v;
        sub_02285088(p->a2c, 10, 0);
        p->state++;
        return;
    case 1:
        if (r != 0) {
            if (r & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        if (sub_020d9a90() == 1) {
            return;
        }
        sub_020d9a84(p->a30, 0x164, 1);
        p->state++;
        return;
    case 2:
        if (r != 0) {
            if (r & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        v = (sub_020d9a90() == 0);
        if (v == 1) {
            return;
        }
        func_ov12_022A6B40(p);
        p->state = 10;
        return;
    case 10:
        if (r == 0) {
            return;
        }
        if (r & 1) {
            sub_020d9a2c();
        }
        func_ov12_022A6D28(p);
        p->state = 0x2328;
        return;
    case 11:
        p->state = 0x14;
        return;
    case 12:
        sub_02286090();
        p->state = 0x1e;
        return;
    case 20:
        sub_02286090();
        p->state++;
        return;
    case 21:
        sub_0203db84(0, sub_020304ec(p->a30));
        sub_0203db84(1, sub_020304ec(p->a28));
        sub_0202c1a8(0x64, 1, 10, 8, 10, 0);
        p->state++;
        return;
    case 22:
        if (r != 0) {
            if (r & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        if (p->a28[1] == -1) {
            sub_0202cb34();
            p->state = 0;
        }
        switch (sub_0202cbc4()) {
        case 0:
            sub_0202cb34();
            p->state = 0x32;
            return;
        case 1:
            sub_0202cb34();
            p->state = 0;
            return;
        }
        return;
    case 30:
        p->f58++;
        return;
    case 50:
        if (sub_020d9a90() == 1) {
            return;
        }
        p->a24[0] = 1;
        sub_020d9a84(p->a24, 4, 2);
        sub_0202c1a8(0x65, 1, 10, 8, 10, 2);
        p->state++;
        return;
    case 51:
        if (r != 0) {
            if (r & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        if (sub_020d9a90() == 1) {
            return;
        }
        p->state++;
        return;
    case 52:
        if (r != 0) {
            if (r & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        if (p->a28[1] == -1 || (sub_02080abc() & 2)) {
            sub_0202cb34();
            p->state = 0x5a;
            return;
        }
        if (p->a20[0] != 1) {
            return;
        }
        sub_0202c1a8(0x67, 1, 10, 8, 10, 2);
        p->state++;
        p->cnt = 0;
        return;
    case 53:
        t = p->cnt;
        p->cnt = t + 1;
        if (t <= 0x3c) {
            return;
        }
        p->state = 0x3c;
        p->cnt = 0;
        return;
    case 60:
        if (r != 0) {
            if (r & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        if (sub_020d9a90() == 1) {
            return;
        }
        p->a24[0] = 2;
        sub_020d9a84(p->a24, 4, 2);
        p->state++;
        p->cnt = 0;
        return;
    case 61:
        if (p->a20[0] == 2) {
            p->state = 0x46;
            return;
        }
        t = p->cnt;
        p->cnt = t + 1;
        if (t < 0x1e) {
            return;
        }
        p->state = 0x5a;
        p->cnt = 0;
        return;
    case 70:
        if (r != 0) {
            if (r & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        func_ov12_022A66D4(sub_02032ae4(p->a48), p->a28);
        sub_0202cb34();
        p->f58 += 2;
        p->cnt = 0;
        p->state = 0;
        return;
    case 90:
        if (sub_020d9a90() == 1) {
            return;
        }
        p->a24[0] = 0;
        sub_020d9a84(p->a24, 4, 2);
        sub_0202c1a8(0x66, 1, 10, 8, 10, 2);
        p->state++;
        return;
    case 91:
        if (r != 0) {
            if (r & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        if (sub_020d9a90() == 1) {
            return;
        }
        if (!(sub_02080abc() & 1)) {
            if (sub_0208114c() == 0) {
                return;
            }
        }
        sub_0202cb34();
        p->state++;
        return;
    case 92:
        p->state = 0;
        return;
    case 0x2328:
        sub_020e92e4();
        sub_02286090();
        sub_0202cb34();
        if (sub_020d9a54() == 1) {
            p->state = 0x270f;
            return;
        }
        p->state = 0x2332;
        return;
    case 0x2332:
        sub_0202c1ec(sub_0203df14(0x42), 1, 8, 10, 2);
        p->state = 0x233c;
        return;
    case 0x233c:
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        p->state = 0x270f;
        return;
    case 0x270f:
        p->f58 += 9;
        break;
    }
}

/* 0x022A9164 */
void func_ov12_022A9164(void *self, s32 unused)
{
    Big22 *p = self;
    s32 v;
    void *r5;
    s32 x;
    s16 c;

    v = sub_020d99ec();
    switch (p->state) {
    case 0:
        r5 = sub_02032ae4(p->f48);
        sub_020075bc(r5, p->f2c, 0x164);
        ((s32 *)p->f2c)[0] = 0;
        ((s32 *)p->f2c)[0x4a] = *(s32 *)r5;
        sub_02285088((s32 *)p->f2c, 0xa, 0);
        p->state++;
        return;
    case 1:
        if (v != 0) {
            if (v & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        if (sub_020d9a90() == 1) {
            return;
        }
        sub_020d9a84(p->f30, 0x164, 1);
        p->state++;
        return;
    case 2:
        if (v != 0) {
            if (v & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        x = (sub_020d9a90() == 0);
        if (x == 1) {
            return;
        }
        func_ov12_022A6B40(p);
        p->state = 0xa;
        return;
    case 0xa:
        if (v == 0) {
            return;
        }
        if (v & 1) {
            sub_020d9a2c();
        }
        func_ov12_022A6D28(p);
        p->state = 0x2328;
        return;
    case 0xb:
        p->state = 0x14;
        return;
    case 0xc:
        sub_02286090();
        p->state = 0x1e;
        return;
    case 0x14:
        sub_02286090();
        p->state++;
        return;
    case 0x15:
        sub_0203db84(0, sub_020304ec(p->f30));
        sub_0202c1a8(0x6e, 1, 10, 8, 10, 0);
        p->state++;
        return;
    case 0x16:
        if (v != 0) {
            if (v & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        if (p->f28[1] == -1) {
            sub_0202cb34();
            p->state = 0;
        }
        switch (sub_0202cbc4()) {
        case 0:
            sub_0202cb34();
            p->state = 0x32;
            return;
        case 1:
            sub_0202cb34();
            p->state = 0;
            return;
        }
        return;
    case 0x1e:
        p->f58++;
        return;
    case 0x32:
        if (sub_020d9a90() == 1) {
            return;
        }
        p->f24[0] = 1;
        sub_020d9a84(p->f24, 4, 2);
        sub_0202c1a8(0x6f, 1, 10, 8, 10, 2);
        p->state++;
        return;
    case 0x33:
        if (v != 0) {
            if (v & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        } else {
            if (sub_020d9a90() == 1) {
                return;
            }
            p->state++;
            return;
        }
    case 0x34:
        if (v != 0) {
            if (v & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        if (p->f28[1] == -1 || (sub_02080abc() & 2) != 0) {
            sub_0202cb34();
            p->state = 0x5a;
            return;
        }
        if (((s32 *)p->f20)[0] != 1) {
            return;
        }
        sub_0202c1a8(0x67, 1, 10, 8, 10, 2);
        p->state++;
        p->f5c = 0;
        return;
    case 0x35:
        c = p->f5c;
        p->f5c = c + 1;
        if (c <= 0x3c) {
            return;
        }
        p->f5c = 0;
        p->state++;
        return;
    case 0x36:
        sub_0203db84(0, sub_020304ec(p->f30));
        sub_0203db84(1, sub_0205b340());
        sub_0202c1a8(0x72, 1, 10, 8, 10, 2);
        p->f5c = 0;
        p->state++;
        return;
    case 0x37:
        c = p->f5c;
        p->f5c = c + 1;
        if (c <= 0xb4) {
            return;
        }
        p->f5c = 0;
        p->state = 0x3c;
        return;
    case 0x3c:
        if (v != 0) {
            if (v & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        if (sub_020d9a90() == 1) {
            return;
        }
        p->f24[0] = 2;
        sub_020d9a84(p->f24, 4, 2);
        p->state++;
        p->f5c = 0;
        return;
    case 0x3d:
        if (((s32 *)p->f20)[0] == 2) {
            p->state = 0x46;
            return;
        }
        c = p->f5c;
        p->f5c = c + 1;
        if (c < 0x1e) {
            return;
        }
        p->state = 0x5a;
        p->f5c = 0;
        return;
    case 0x46:
        if (v != 0) {
            if (v & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        func_ov12_022A68E4(sub_02032ae4(p->f48), p->f28);
        p->f58 += 2;
        p->f5c = 0;
        p->state = 0;
        return;
    case 0x5a:
        if (sub_020d9a90() == 1) {
            return;
        }
        p->f24[0] = 0;
        sub_020d9a84(p->f24, 4, 2);
        sub_0202c1a8(0x70, 1, 10, 8, 10, 2);
        p->state++;
        return;
    case 0x5b:
        if (v != 0) {
            if (v & 1) {
                sub_020d9a2c();
            }
            p->state = 0x2328;
            return;
        }
        if (sub_020d9a90() == 1) {
            return;
        }
        if ((sub_02080abc() & 1) == 0) {
            if (sub_0208114c() == 0) {
                return;
            }
        }
        sub_0202cb34();
        p->state++;
        return;
    case 0x5c:
        p->state = 0;
        return;
    case 0x2328:
        sub_020e92e4();
        sub_02286090();
        sub_0202cb34();
        x = sub_020d9a54();
        if (x == 1) {
            p->state = 0x270f;
            return;
        }
        p->state = 0x2332;
        return;
    case 0x2332:
        sub_0202c1ec(sub_0203df14(0x42), 1, 8, 10, 2);
        p->state = 0x233c;
        return;
    case 0x233c:
        x = sub_0202cbc4();
        if (x == -1) {
            return;
        }
        sub_0202cb34();
        p->state = 0x270f;
        return;
    case 0x270f:
        p->f58 += 9;
        break;
    }
}

/* 0x022A99E4 */
void func_ov12_022A99E4(void *self, s32 unused) {
    struct Ov12St *p = self;
    s32 r;
    u16 st;
    s32 v;

    r = sub_020d99ec();
    st = p->f5a;
    switch (st) {
    case 0:
        sub_020075bc(sub_02032ae4(p->f48), p->f2c, 0x164);
        *p->f2c = 0;
        sub_02285088(p->f2c, 0xa, 0);
        p->f5a++;
        return;
    case 1:
        if (r != 0) {
            if (r & 1) {
                sub_020d9a2c();
            }
            p->f5a = 0x2328;
            return;
        }
        if (sub_020d9a90() == 1) {
            return;
        }
        sub_020d9a84(p->f30, 0x164, 1);
        p->f5a++;
        return;
    case 2:
        if (r != 0) {
            if (r & 1) {
                sub_020d9a2c();
            }
            p->f5a = 0x2328;
            return;
        }
        v = (sub_020d9a90() == 0);
        if (v == 1) {
            return;
        }
        func_ov12_022A6B40(p);
        p->f5a = 0xa;
        return;
    case 0xa:
        if (r == 0) {
            return;
        }
        if (r & 1) {
            sub_020d9a2c();
        }
        func_ov12_022A6D28(p);
        p->f5a = 0x2328;
        return;
    case 0xb:
        p->f5a = 0x14;
        return;
    case 0xc:
        sub_02286090();
        p->f5a = 0x1e;
        return;
    case 0x14:
        sub_02286090();
        p->f5a++;
        return;
    case 0x15:
        sub_0203db84(0, sub_020304ec(p->f30));
        sub_0203db84(1, sub_0205b340());
        sub_0202c1a8(0x77, 1, 0xa, 8, 0xa, 0);
        p->f5a++;
        return;
    case 0x16: {

        if (r != 0) {
            if (r & 1) {
                sub_020d9a2c();
            }
            p->f5a = 0x2328;
            return;
        }
        if (p->f28[1] == -1) {
            sub_0202cb34();
            p->f5a = 0;
        }
        switch (sub_0202cbc4()) {
        case 0:
            sub_0202cb34();
            p->f5a = 0x32;
            return;
        case 1:
            sub_0202cb34();
            p->f5a = 0;
            return;
        }
        return;
    }
    case 0x1e:
        p->f58++;
        return;
    case 0x32:
        if (sub_020d9a90() == 1) {
            return;
        }
        *p->f24 = 1;
        sub_020d9a84(p->f24, 4, 2);
        sub_0202c1a8(0x65, 1, 0xa, 8, 0xa, 2);
        p->f5a++;
        return;
    case 0x33:
        if (r != 0) {
            if (r & 1) {
                sub_020d9a2c();
            }
            p->f5a = 0x2328;
            return;
        }
        if (sub_020d9a90() == 1) {
            return;
        }
        p->f5a++;
        return;
    case 0x34:
        if (r != 0) {
            if (r & 1) {
                sub_020d9a2c();
            }
            p->f5a = 0x2328;
            return;
        }
        if (p->f28[1] == -1 || (sub_02080abc() & 2)) {
            sub_0202cb34();
            p->f5a = 0x5a;
            return;
        }
        if (*p->f20 != 1) {
            return;
        }
        sub_0202c1a8(0x67, 1, 0xa, 8, 0xa, 2);
        p->f5a++;
        p->f5c = 0;
        return;
    case 0x35: {
        s16 t = p->f5c;

        p->f5c = t + 1;
        if (t <= 0x3c) {
            return;
        }
        p->f5c = 0;
        p->f5a++;
        return;
    }
    case 0x36:
        sub_0203db84(0, sub_020304ec(p->f28));
        sub_0202c1a8(0x7b, 1, 0xa, 8, 0xa, 2);
        p->f5c = 0;
        p->f5a++;
        return;
    case 0x37: {
        s16 t = p->f5c;

        p->f5c = t + 1;
        if (t <= 0xb4) {
            return;
        }
        p->f5c = 0;
        p->f5a = 0x3c;
        return;
    }
    case 0x3c:
        if (r != 0) {
            if (r & 1) {
                sub_020d9a2c();
            }
            p->f5a = 0x2328;
            return;
        }
        if (sub_020d9a90() == 1) {
            return;
        }
        *p->f24 = 2;
        sub_020d9a84(p->f24, 4, 2);
        p->f5a++;
        p->f5c = 0;
        return;
    case 0x3d: {
        s16 t;

        if (*p->f20 == 2) {
            p->f5a = 0x46;
            return;
        }
        t = p->f5c;
        p->f5c = t + 1;
        if (t < 0x1e) {
            return;
        }
        p->f5a = 0x5a;
        p->f5c = 0;
        return;
    }
    case 0x46:
        if (r != 0) {
            if (r & 1) {
                sub_020d9a2c();
            }
            p->f5a = 0x2328;
            return;
        }
        {
            s32 *a;

            a = sub_02032ae4(p->f28[0x4a]);
            sub_020075bc(a, (u8 *)sub_020d9c24() + 4, 0x164);
            *(s32 *)((u8 *)sub_020d9c24() + 4) = 0;
            a = p->f28;
            sub_020075bc(a, (u8 *)sub_020d9c24() + 0x168, 0x164);
        }
        *(s32 *)((u8 *)sub_020d9c24() + 0x168) = 0;
        *(s32 *)sub_020d9c24() = 1;
        func_ov12_022A6954(sub_02032ae4(p->f48), p->f28);
        p->f58 += 2;
        p->f5c = 0;
        p->f5a = 0;
        return;
    case 0x5a:
        if (sub_020d9a90() == 1) {
            return;
        }
        *p->f24 = 0;
        sub_020d9a84(p->f24, 4, 2);
        sub_0202c1a8(0x70, 1, 0xa, 8, 0xa, 2);
        p->f5a++;
        return;
    case 0x5b:
        if (r != 0) {
            if (r & 1) {
                sub_020d9a2c();
            }
            p->f5a = 0x2328;
            return;
        }
        if (sub_020d9a90() == 1) {
            return;
        }
        if (!(sub_02080abc() & 1)) {
            if (sub_0208114c() == 0) {
                return;
            }
        }
        sub_0202cb34();
        p->f5a++;
        return;
    case 0x5c:
        p->f5a = 0;
        return;
    case 0x2328:
        sub_020e92e4();
        sub_02286090();
        sub_0202cb34();
        if (sub_020d9a54() == 1) {
            p->f5a = 0x270f;
            return;
        }
        p->f5a = 0x2332;
        return;
    case 0x2332:
        sub_0202c1ec(sub_0203df14(0x42), 1, 8, 0xa, 2);
        p->f5a = 0x233c;
        return;
    case 0x233c:
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        p->f5a = 0x270f;
        return;
    case 0x270f:
        p->f58 += 9;
        break;
    }
}

/* 0x022AA2BC */
void func_ov12_022AA2BC(void *self, s32 unused) {
    u8 *p = self;
    s32 r;
    s32 t;
    r = sub_020d99ec();
    switch (*(u16 *)(p + 0x5A)) {
    case 0:
        if (sub_020d9a90() == 1) {
            return;
        }
        **(s32 **)(p + 0x24) = 3;
        sub_020d9a84(*(void **)(p + 0x24), 4, 2);
        *(u16 *)(p + 0x5A) = 5;
        break;
    case 5:
        if (r != 0) {
            if ((r & 1) != 0) {
                sub_020d9a2c();
            }
            sub_0202cb34();
            *(u16 *)(p + 0x5A) = 100;
            return;
        }
        if (sub_020d9a90() == 1) {
            return;
        }
        if (**(s32 **)(p + 0x20) == 3) {
            *(u16 *)(p + 0x5A) = 10;
            *(u16 *)(p + 0x5C) = 0;
            return;
        }
        if (*(s32 *)(p + 0x60) == 0 || *(s32 *)(p + 0x60) == 2) {
            return;
        }
        sub_0202cb34();
        *(u16 *)(p + 0x5A) = 100;
        break;
    case 10:
        sub_020d3598(0x11, 10, 8, 0x1E);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 11:
        t = sub_020d3618();
        if (t == -1) {
            return;
        }
        if (r != 0) {
            if ((r & 1) != 0) {
                sub_020d9a2c();
            }
            sub_0202cb34();
            *(u16 *)(p + 0x5A) = 100;
            return;
        }
        if (t == 1) {
            *(u16 *)(p + 0x5A) = 0x14;
            return;
        }
        if (t == 2) {
            *(u16 *)(p + 0x5A) = 12;
        }
        break;
    case 12:
        if (sub_020d9a90() == 1) {
            return;
        }
        **(s32 **)(p + 0x24) = 5;
        sub_020d9a84(*(void **)(p + 0x24), 4, 2);
        break;
    case 13:
        sub_020d9a90();
        break;
    case 0x14:
        if (sub_020d9a90() == 1) {
            return;
        }
        **(s32 **)(p + 0x24) = 4;
        sub_020d9a84(*(void **)(p + 0x24), 4, 2);
        *(u16 *)(p + 0x5A) = 0x15;
        break;
    case 0x15:
        if (r != 0) {
            if ((r & 1) != 0) {
                sub_020d9a2c();
            }
            sub_0202cb34();
            *(u16 *)(p + 0x5A) = 100;
            return;
        }
        if (sub_020d9a90() == 1) {
            return;
        }
        t = **(s32 **)(p + 0x20);
        if (t == 4) {
            *(u16 *)(p + 0x5A) = 0x1E;
            *(u16 *)(p + 0x5C) = 0;
            return;
        }
        if (t == 5) {
            sub_0202cb34();
            *(u16 *)(p + 0x5A) = 100;
            return;
        }
        if (*(s32 *)(p + 0x60) == 0 || *(s32 *)(p + 0x60) == 2) {
            return;
        }
        sub_0202cb34();
        *(u16 *)(p + 0x5A) = 100;
        break;
    case 0x1E:
        sub_0201a0e8(*(void **)(p + 0x40), &g_021357C8, 0x7B2C);
        *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 1;
        *(u16 *)(p + 0x5A) = 0;
        *(u16 *)(p + 0x5C) = 0;
        break;
    case 100:
        if (*(u8 *)(p + 0x6C) == 1) {
            sub_0202c1a8(0x6C, 1, 10, 8, 10, 2);
        }
        *(u16 *)(p + 0x5C) = 0;
        *(u16 *)(p + 0x5A) = 0x6E;
        break;
    case 0x6E: {
        s16 c = *(s16 *)(p + 0x5C);
        *(s16 *)(p + 0x5C) = c + 1;
        if (c < 0x78) {
            return;
        }
        sub_0202cb34();
        t = sub_020d9a54();
        sub_0201a0e8(&g_021357C8, *(void **)(p + 0x40), 0x7B2C);
        if (t != 0) {
            sub_020d9a2c();
        }
        sub_020d9ac4();
        *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 2;
        *(u16 *)(p + 0x5A) = 0;
        *(u16 *)(p + 0x5C) = 0;
        break;
    }
    }
}

/* 0x022AA6C8 */
void func_ov12_022AA6C8(void *self, s32 unused) {
    u8 *p = self;
    s32 r;
    r = sub_020d99ec();
    switch (*(u16 *)(p + 0x5A)) {
    case 0:
        sub_0202c1a8(0x69, 1, 10, 8, 10, 0);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 1:
        if (r != 0) {
            sub_020d9a2c();
            *(u16 *)(p + 0x5A) = 0x270F;
            return;
        }
        switch (sub_0202cbc4()) {
        case 0:
            sub_0202cb34();
            *(u16 *)(p + 0x5A) = 10;
            *(u16 *)(p + 0x5C) = 0;
            **(s32 **)(p + 0x24) = 6;
            return;
        case 1:
            sub_0202cb34();
            *(u16 *)(p + 0x5A) = 10;
            *(u16 *)(p + 0x5C) = 0;
            **(s32 **)(p + 0x24) = 8;
            return;
        }
        break;
    case 10:
        if (sub_020d9a90() == 1) {
            return;
        }
        sub_020d9a84(*(void **)(p + 0x24), 4, 2);
        sub_0202c1a8(0x65, 1, 10, 8, 10, 2);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 11:
        if (r != 0) {
            sub_020d9a2c();
            *(u16 *)(p + 0x5A) = 0x270F;
            return;
        }
        if (sub_020d9a90() == 1) {
            return;
        }
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        break;
    case 12:
        if (r != 0) {
            sub_020d9a2c();
            *(u16 *)(p + 0x5A) = 0x270F;
            return;
        }
        if (**(s32 **)(p + 0x20) != 6 && **(s32 **)(p + 0x20) != 8) {
            return;
        }
        sub_0202cb34();
        r = **(s32 **)(p + 0x24);
        if (r == 6 && r == **(s32 **)(p + 0x20)) {
            *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
            *(u16 *)(p + 0x5C) = 0;
            return;
        }
        *(u16 *)(p + 0x5A) = 0x14;
        *(u16 *)(p + 0x5C) = 0;
        break;
    case 13:
        *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 1;
        break;
    case 0x14:
        sub_0202c1a8(0x66, 1, 10, 8, 10, 2);
        *(u16 *)(p + 0x5A) = *(u16 *)(p + 0x5A) + 1;
        *(u16 *)(p + 0x5C) = 0;
        break;
    case 0x15: {
        s16 t = *(s16 *)(p + 0x5C);
        *(s16 *)(p + 0x5C) = t + 1;
        if (t < 0x3C) {
            return;
        }
        sub_0202cb34();
        *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 2;
        *(u16 *)(p + 0x5C) = 0;
        break;
    }
    case 0x270F:
        sub_0202cb34();
        *(u16 *)(p + 0x58) = *(u16 *)(p + 0x58) + 9;
        break;
    }
}

/* 0x022AA9E4 */
void func_ov12_022AA9E4(void *self, s32 unused)
{
    Work022AA9E4 *work = self;
    s32 i;
    s32 n;

    switch (work->state) {
    case 0:
        sub_0204f25c(4);
        sub_0204e848(3, 2);
        work->state++;
        work->timer = 0;
        break;
    case 1:
        func_ov12_022A7358(work);
        func_ov12_022A74C0(work);
        sub_0204ef08(4, 9, 14);
        work->state = 10;
        work->timer = 0;
        break;
    case 10:
        if (work->timer++ < 4) {
            break;
        }
        sub_02285088(work->monA, 10, 0);
        work->state++;
        work->timer = 0;
        break;
    case 11:
        if (work->timer++ < 4) {
            break;
        }
        func_ov06_022850FC(work->monB, 10, 0);
        for (i = 0, n = 0; i < 8; n += 2, i++) {
            work->gfx->arrow[i] = sub_0207aaa8(0x166, data_022AB704[n], data_022AB704[n + 1], 12, 0);
            if (i == 0) {
                if (work->monB->stat[0] > work->monA->stat[0]) {
                    sub_0207c078(work->gfx->arrow[i], 0, -1);
                } else if (work->monB->stat[0] < work->monA->stat[0]) {
                    sub_0207c078(work->gfx->arrow[i], 1, -1);
                } else {
                    sub_0207c250(work->gfx->arrow[i], 0x10);
                }
            } else if (i == 1) {
                if (work->monB->stat[1] > work->monA->stat[1]) {
                    sub_0207c078(work->gfx->arrow[i], 0, -1);
                } else if (work->monB->stat[1] < work->monA->stat[1]) {
                    sub_0207c078(work->gfx->arrow[i], 1, -1);
                } else {
                    sub_0207c250(work->gfx->arrow[i], 0x10);
                }
            } else if (i == 2) {
                if (work->monB->stat[2] > work->monA->stat[2]) {
                    sub_0207c078(work->gfx->arrow[i], 0, -1);
                } else if (work->monB->stat[2] < work->monA->stat[2]) {
                    sub_0207c078(work->gfx->arrow[i], 1, -1);
                } else {
                    sub_0207c250(work->gfx->arrow[i], 0x10);
                }
            } else if (i == 3) {
                if (work->monB->stat[3] > work->monA->stat[3]) {
                    sub_0207c078(work->gfx->arrow[i], 0, -1);
                } else if (work->monB->stat[3] < work->monA->stat[3]) {
                    sub_0207c078(work->gfx->arrow[i], 1, -1);
                } else {
                    sub_0207c250(work->gfx->arrow[i], 0x10);
                }
            } else if (i == 4) {
                if (work->monB->unk52 > work->monA->unk52) {
                    sub_0207c078(work->gfx->arrow[i], 0, -1);
                } else if (work->monB->unk52 < work->monA->unk52) {
                    sub_0207c078(work->gfx->arrow[i], 1, -1);
                } else {
                    sub_0207c250(work->gfx->arrow[i], 0x10);
                }
            } else if (i == 5) {
                if (work->monB->hpMax > work->monA->hpMax) {
                    sub_0207c078(work->gfx->arrow[i], 0, -1);
                } else if (work->monB->hpMax < work->monA->hpMax) {
                    sub_0207c078(work->gfx->arrow[i], 1, -1);
                } else {
                    sub_0207c250(work->gfx->arrow[i], 0x10);
                }
            } else if (i == 6) {
                if (work->monB->mpMax > work->monA->mpMax) {
                    sub_0207c078(work->gfx->arrow[i], 0, -1);
                } else if (work->monB->mpMax < work->monA->mpMax) {
                    sub_0207c078(work->gfx->arrow[i], 1, -1);
                } else {
                    sub_0207c250(work->gfx->arrow[i], 0x10);
                }
            } else if (i == 7) {
                if (work->monB->level > work->monA->level) {
                    sub_0207c078(work->gfx->arrow[i], 0, -1);
                } else if (work->monB->level < work->monA->level) {
                    sub_0207c078(work->gfx->arrow[i], 1, -1);
                } else {
                    sub_0207c250(work->gfx->arrow[i], 0x10);
                }
            }
        }
        work->sprite = sub_02060a74((u16)sub_02030698(work->monB->species), 0x80, 0x24, 1);
        sub_02066e84(work->sprite, 0);
        sub_02061b58(work->sprite, 0x40000);
        work->state++;
        work->timer = 0;
        break;
    case 12:
        if (work->timer++ < 4) {
            break;
        }
        func_ov12_022A74D0(work);
        work->state++;
        work->timer = 0;
        break;
    case 14:
        sub_02286090();
        func_ov06_02286138();
        sub_02061d5c(work->sprite);
        for (i = 0; i < 8; i++) {
            sub_0207ad14(work->gfx->arrow[i]);
        }
        work->state = 20;
        break;
    case 15:
        sub_02286090();
        func_ov06_02286138();
        work->state = 9999;
        break;
    case 20:
        func_ov12_022AB0A4(work);
        func_ov12_022AB12C(work);
        work->state++;
        break;
    case 21:
        func_ov12_022AB354(work->unk68, work->unk69, work->monA);
        func_ov12_022AB354(work->unk6A, work->unk6B, work->monB);
        func_ov12_022A74D0(work);
        work->state++;
        break;
    case 23:
        func_ov12_022AB2E8(work);
        func_ov12_022AB100(work);
        work->state = 10;
        break;
    case 24:
        func_ov12_022AB2E8(work);
        func_ov12_022AB100(work);
        work->state = 9999;
        break;
    case 9999:
        sub_0204f25c(4);
        work->unk58++;
        break;
    }
}

/* 0x022AB0A4 */
void func_ov12_022AB0A4(void *self) {
    u8 *p = self;
    *(s8 *)(p + 0x64) = sub_0204e8d4(0x62, -1, 7);
    *(s8 *)(p + 0x65) = sub_0204e8d4(0x5E, -1, 8);
    *(s8 *)(p + 0x66) = sub_0204e95c(0x62, -1, 6);
    *(s8 *)(p + 0x67) = sub_0204e95c(0x5E, -1, 7);
}

/* 0x022AB100 */
void func_ov12_022AB100(void *self) {
    u8 *p = self;
    sub_0204f4a4(*(s8 *)(p + 0x64));
    sub_0204f4a4(*(s8 *)(p + 0x65));
    sub_0204f4a4(*(s8 *)(p + 0x66));
    sub_0204f4a4(*(s8 *)(p + 0x67));
}

/* 0x022AB12C */
void func_ov12_022AB12C(Work022AA9E4 *work) {
    Ov12Req b;

    b.a0 = 0;
    b.a4 = 1;
    b.a8 = 2;
    b.ac = work->unk64;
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
    work->unk68 = sub_0204f510(&b);

    b.a0 = 0;
    b.a4 = 0x13;
    b.a8 = 2;
    b.ac = work->unk65;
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
    work->unk69 = sub_0204f510(&b);

    b.a0 = 1;
    b.a4 = 1;
    b.a8 = 2;
    b.ac = work->unk66;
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
    work->unk6A = sub_0204f510(&b);

    b.a0 = 1;
    b.a4 = 0x13;
    b.a8 = 2;
    b.ac = work->unk67;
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
    work->unk6B = sub_0204f510(&b);
}

/* 0x022AB2E8 */
void func_ov12_022AB2E8(void *self) {
    u8 *p = self;
    if (p[0x68] != 0xFF) {
        sub_0204f99c(p[0x68]);
        p[0x68] = 0xFF;
    }
    if (p[0x69] != 0xFF) {
        sub_0204f99c(p[0x69]);
        p[0x69] = 0xFF;
    }
    if (p[0x6A] != 0xFF) {
        sub_0204f99c(p[0x6A]);
        p[0x6A] = 0xFF;
    }
    if (p[0x6B] != 0xFF) {
        sub_0204f99c(p[0x6B]);
        p[0x6B] = 0xFF;
    }
}

/* 0x022AB354 */
void func_ov12_022AB354(s32 a, s32 b, void *mon) {
    u8 *p = mon;
    Ov12Q *q;
    s32 i;
    s32 off;
    s32 sum;
    s32 y;
    s32 off2;
    s32 i2;
    q = sub_0204fbdc(a);
    sub_0204fbdc(b);
    sub_0203dbac(0, *(s32 *)(p + 0x78), 6);
    sub_0203dbac(1, *(s32 *)(p + 0x7C), 6);
    sub_0203dbac(2, *(s32 *)(p + 0x80), 6);
    sub_0203dbac(3, *(s32 *)(p + 0x84), 6);
    sub_0203dbac(4, *(s32 *)(p + 0x88), 6);
    sub_0203dbac(5, *(s32 *)(p + 0x8C), 6);
    sub_0203dbac(6, *(s32 *)(p + 0x90), 6);
    sub_0203dbac(7, *(s32 *)(p + 0x94), 6);
    sub_02051724(a, 3, 1, 0xD, 0x10, sub_0203bfac(7), 0, 2, 0x88);
    if ((q->flags & 1) != 0) {
        q->b2e = sub_0202e4f8(0x1FA, (s16)(q->h7 * 8 + 0x90), (s16)(q->h8 * 8 + 0x10), 6, 0, 0x80, 2, 0);
        i = 0;
        off = 0;
        do {
            y = q->h8 * 8 + 0x18;
            q->arr[i] = sub_0202e4f8(0x1D3, (s16)(q->h7 + 0x10), (s16)(y + off), 7, 0, 0, 0, i);
            i++;
            off += 0x10;
        } while (i < 8);
    } else {
        q->b2e = sub_0202e4a0(0x1FA, (s16)(q->h7 * 8 + 0x90), (s16)(q->h8 * 8 + 0x10), 6, 0, 0x80, 2, 0);
        i2 = 0;
        off2 = 0;
        do {
            y = q->h8 * 8 + 0x18;
            q->arr[i2] = sub_0202e4a0(0x1D3, (s16)(q->h7 + 0x10), (s16)(y + off2), 7, 0, 0, 0, i2);
            i2++;
            off2 += 0x10;
        } while (i2 < 8);
    }
    sum = 0;
    i = 0;
    do {
        sum += ((s32 *)(p + 0x78))[i];
        i++;
    } while (i < 9);
    sub_0203dbac(0, sum, 6);
    sub_02051724(b, 3, 3, 9, 2, sub_0203bfac(8), 0, 2, 0x88);
    sub_0203dbac(0, *(s32 *)(p + 0x9C), 6);
    sub_02051724(b, 3, 9, 9, 2, sub_0203bfac(8), 0x12, 2, 0x88);
    sub_0203dbac(0, *(s16 *)(p + 0x52), 2);
    sub_02051724(b, 3, 0xF, 9, 2, sub_0203bfac(9), 0x24, 2, 0x88);
}
