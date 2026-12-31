#include "types.h"
#include "arm9_d.h"
#include "nitro_hwreg.h"

typedef struct { s32 w0; u8 pad[0x74]; } Ent;
typedef struct { u8 pad[0x37a4]; Ent e[4]; } Buf;

extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern void sub_0202eb88(s32);
extern void sub_0204b62c(s32, s16, s16);
extern void sub_0204b64c(s32, s16, s16);
extern void sub_0204e82c(s32, s32);
extern void sub_0204e848(s32, s32);
extern void sub_020d3a8c(s32, s32, s32);
extern void sub_020d3aa4(s32);
extern void sub_0204ef08(s32, s32, s32);
extern u8 *sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern void sub_02007528(void *, s32, s32);
extern void sub_020075bc(u8 *, void *, s32);
extern s32 sub_020cd588(u8 *);
extern s32 sub_0203decc(u16);
extern void sub_020cd26c(u8 *, s32);
extern void sub_020304a0(u8 *);
extern void sub_020342dc(u8 *);
extern void sub_02034348(void);
extern void sub_020d9a9c(void (*)(void));
extern void func_arm9_020D8DDC(s32, s32, s32);
extern void g_arm9_020E3F3C(void);
extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
extern u8 g_arm9_02135A50[];
extern u8 g_arm9_021391FC[];
extern u8 g_arm9_021393DC[];

void func_arm9_020E3FEC(u8 *p, s32 flag)
{
    s32 i;
    u8 *o;
    s32 off;
    s32 n;
    s32 off2;
    s32 n2;
    u32 v;
    s32 r;

    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xb);
    {
        volatile u16 *reg = (volatile u16 *)REG_POWCNT_ADDR;
        *reg = *reg | 0x8000;
    }
    for (i = 0; i < 4; i++) {
        sub_0204b62c(i, 0, 0);
        sub_0204b64c(i, 0, 0);
    }
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_020d3a8c(1, 0, 2);
    sub_020d3aa4(0);
    sub_0204ef08(2, -1, 0xf);
    o = sub_020c6d68(g_arm9_0218EA0C[0], 0x3d6c, 4);
    if (o != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_arm9_0218EA10[0]) {
            v = g_arm9_0218EA10[0];
        }
        g_arm9_0218EA10[0] = v;
    }
    *(u8 **)(p + 0x24) = o;
    sub_02007528(o, 0, 0x3d6c);
    sub_020075bc(g_arm9_02135A50, *(u8 **)(p + 0x24) + 4, 0x37a0);
    sub_020075bc(g_arm9_021391FC, *(u8 **)(p + 0x24) + 0x37a4, 0x1e0);
    sub_020075bc(g_arm9_021393DC, *(u8 **)(p + 0x24) + 0x3984, 1000);
    if (flag == 0) {
        off = n = 0;
        for (; n < 4; n++) {
            Buf *b = *(Buf **)(p + 0x24);
            if (*(s32 *)((u8 *)b->e + off) == 0) break;
            r = sub_0203decc(sub_020cd588((u8 *)b + 0x37a4 + off));
            sub_020cd26c(*(u8 **)(p + 0x24) + 0x37a4 + off, r);
            off += 0x78;
        }
        off2 = n2 = 0;
        for (; n2 < 0x28; n2++) {
            u8 *q = *(u8 **)(p + 0x24) + 4;
            if (*(s32 *)(q + off2) != 0) {
                sub_020304a0(q + off2);
                sub_020342dc(q + off2);
                sub_02034348();
            }
            off2 += 0x164;
        }
    }
    sub_020d9a9c(g_arm9_020E3F3C);
    *(s32 *)(p + 0x28) = 0;
    func_arm9_020D8DDC(8, 0, 0);
    *(s32 *)(p + 0x1c) = 0;
}
