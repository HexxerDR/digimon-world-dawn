#include "types.h"

typedef struct BigCfgB {
    u16 a0;
    u16 pad02;
    s32 a4;
    s32 a8;
    s8 a0c;
    u8 pad0d[3];
    s32 a10;
    s32 a14;
    s32 a18;
    s32 a1c;
    u16 a20;
    u16 a22;
    u16 a24;
    u16 a26;
    u16 a28;
    u16 pad2a;
    s32 a2c;
} BigCfgB;

typedef struct BigObj {
    u8 pad00[0x1c];
    s16 f1c;
    s16 f1e;
    s8 f20;
    u8 f21;
    u8 f22[3];
    s8 f25;
    s8 f26;
    u8 f27;
    u8 f28;
    u8 pad29[3];
    u8 f2c[4];
    u8 pad30[8];
    s32 f38[3][3];
    void *f5c;
    s16 f60;
    u8 f62;
} BigObj;

void *sub_0208245C(void);
s32 sub_0204E95C(s32, s32, u8);
s32 sub_0204EF08(s32, s32, s32);
s32 sub_0204F510(BigCfgB *);
u8 *sub_0204FBDC(u8);
s32 sub_0202E4F8(s32, s16, s16, u16, s32, s32, s32, s16);
void sub_02037560(u8 *);
void sub_02037658(s32, s32, u8 *, u8 *, u8 *);
void sub_02037B28(s32, u8 *, s32);
s32 sub_0204D1B0(s16, s16, s16, s32, s32);
s32 sub_0202A7C4(s32, s32, void (*)(void));
void sub_02037334(void);
s32 sub_0202B93C(s32, s32, s32, s32, s32, s32);
void sub_02037CB4(s32, s32, s32, s32);
void sub_02037BE8(void);
void sub_02038484(void);

void func_arm9_02036EA4(void)
{
    BigObj *o;
    BigCfgB c;
    s32 i;
    s32 j;
    u8 *q;

    o = (BigObj *)sub_0208245C();
    if (o->f1e != 0) {
        o->f1e = o->f1e - 1;
        return;
    }
    switch (o->f1c) {
    case 0:
        o->f25 = 0;
        o->f26 = 0;
        o->f60 = 0;
        o->f20 = (s8)sub_0204E95C(0xcc, -1, o->f27);
        sub_0204EF08(6, -1, 0xe);
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                o->f38[i][j] = -1;
            }
        }

        c.a0 = 1;
        c.a4 = 4;
        c.a8 = 0;
        c.a0c = o->f20;
        c.a10 = 4;
        c.a14 = 0x18;
        c.a18 = 0x19;
        c.a1c = 3;
        c.a20 = 0;
        c.a22 = 0;
        c.a24 = -1;
        c.a26 = -1;
        c.a28 = -1;
        c.a2c = 0;
        o->f21 = (u8)sub_0204F510(&c);
        q = sub_0204FBDC(o->f21);

        q[0x2e] = (u8)sub_0202E4F8(0x15d, 0x78, 0x3ff, (u16)(o->f28 + 2), 0, 0, 0, 0);
        q[0x2f] = (u8)sub_0202E4F8(0x15d, 0x78, 0x477, (u16)(o->f28 + 2), 0, 0, 0, 1);
        q[0x30] = (u8)sub_0202E4F8(0x16e, 0, 0xc0, (u16)(o->f28 + 3), 0, 0, 0, 0);

        for (i = 0; i < 3; i++) {
            c.a0 = 1;
            c.a4 = 0;
            c.a8 = (i * 0x28 + 0x20) / 8;
            c.a0c = o->f20;
            c.a10 = 0;
            c.a14 = 0x21;
            c.a18 = 0x20;
            c.a1c = 5;
            c.a20 = 0;
            c.a22 = 0;
            c.a24 = 0x10;
            c.a26 = -1;
            c.a28 = -1;
            c.a2c = 0;
            o->f22[i] = sub_0204F510(&c);
            q = sub_0204FBDC(o->f22[i]);
            q[0x2e] = (u8)sub_0202E4F8(0x253, 0x3e7, 0x3e7, o->f28, 0, 0, 0, 0);
            q[0x2f] = (u8)sub_0202E4F8(0x93, 0x3e7, 0x3e7, (u16)(o->f28 + 1), 0, 0, 0, 0);
            q[0x30] = (u8)sub_0202E4F8(0x93, 0x3e7, 0x3e7, (u16)(o->f28 + 1), 0, 0, 0, 0);
        }

        sub_02037560(o->f2c);
        sub_02037658(o->f25, o->f21, o->f22, o->f2c, (u8 *)o->f38);
        sub_02037B28(o->f26, o->f22, o->f20);
        o->f62 = (u8)sub_0204D1B0((s16)(o->f27 * 16 + 9), 4, 8, 1, 0x2710);
        o->f1c = o->f1c + 1;

        break;
    case 1:
        o->f5c = (void *)sub_0202A7C4(0x38, 0, sub_02037334);
        sub_0202B93C(0, 0x20, 0x100, 0x28, 0, (s32)o->f5c);
        sub_0202B93C(0, 0x48, 0x100, 0x28, 0, (s32)o->f5c);
        sub_0202B93C(0, 0x70, 0x100, 0x28, 0, (s32)o->f5c);
        sub_02037CB4((s8)o->f2c[0], 5, 0, 0);
        o->f1c = 0x1f4;
        break;
    case 0x1f4:
        if (o->f60 == -4) {
            o->f1c = 0x2710;
        }
        break;
    case 0x2710:
        sub_02038484();
        sub_02037BE8();
        break;
    }
}



