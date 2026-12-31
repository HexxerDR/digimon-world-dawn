#include "types.h"
#include "ov12_n.h"

extern s32 g_arm9_022AB740;
extern s32 g_arm9_022AB700;
extern void sub_0204A3D0(void *);
extern void sub_0207AD14(s32);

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

extern Q022A7B0C *sub_02082478(s32);
extern void sub_02051BC4(void *);
extern void sub_0201A154(void *, s32, s32);
extern void sub_02061D5C(s32);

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

void func_ov12_022A7B0C(s32 idx) {
    S022A7B0C *s;
    Ov12Blk b;

    if (g_arm9_022AB740 == 0) {
        return;
    }
    s = &sub_02082478(g_arm9_022AB700)->p->s;
    if (s->e0[idx].a != 0 && s->e0[idx].b != 0) {
        sub_02051BC4(&s->e0[idx]);
        sub_0201A154(&s->e0[idx], 0, 0x28);
    }
    if (s->e1[idx].a != 0 && s->e1[idx].b != 0) {
        sub_02051BC4(&s->e1[idx]);
        sub_0201A154(&s->e1[idx], 0, 0x28);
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
    sub_0204A3D0(&b);
    if (s->w0[idx] != -1) {
        sub_0207AD14(s->w0[idx]);
        s->w0[idx] = -1;
    }
    if (s->w1[idx] != -1) {
        sub_0207AD14(s->w1[idx]);
        s->w1[idx] = -1;
    }
    if (s->w2[idx] != -1) {
        sub_0207AD14(s->w2[idx]);
        s->w2[idx] = -1;
    }
    if (s->w3[idx] == -1) {
        return;
    }
    sub_02061D5C(s->w3[idx]);
    s->w3[idx] = -1;
}
