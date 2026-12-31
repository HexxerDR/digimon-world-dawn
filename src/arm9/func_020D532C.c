#include "types.h"
#include "arm9_aa.h"

typedef struct {
    u8 pad0[0x30];
    u16 h30;
    u16 h32;
    u16 h34;
    u16 pad36;
    u8 *w38;
    s32 w3c;
} Obj532C;

extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
extern u8 g_arm9_021357E8[];
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern void sub_020d546c(Obj532C *);
extern s32 sub_020dce94(u8 *, s32);
extern void sub_020dca88(u8 *, s32, u8 *);
extern u16 *sub_020df8c8(u8 *, u8 *, u8);

void func_arm9_020D532C(Obj532C *o)
{
    u8 *buf;
    s32 i;
    s32 cnt;
    u32 v;
    s32 off;
    s32 off2;
    s32 j;
    u8 tmp[16];
    u16 *r;

    if (o->w38 != 0) {
        sub_020d546c(o);
    }
    o->w3c = 0;
    buf = (u8 *)sub_020c6d68(g_arm9_0218EA0C[0], 0x120, 4);
    if (buf != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_arm9_0218EA10[0]) {
            v = g_arm9_0218EA10[0];
        }
        g_arm9_0218EA10[0] = v;
    }
    o->w38 = buf;
    for (i = 0, off = 0; i < 0x10; i++, off += 0x12) {
        *(s16 *)(o->w38 + off) = -1;
    }
    cnt = 0;
    j = 0;
    off2 = 0;
    for (; j < 0x10; j++) {
        if (sub_020dce94(g_arm9_021357E8, j) >= 1) {
            sub_020dca88(g_arm9_021357E8, j, tmp);
            *(u16 *)(o->w38 + off2) = tmp[0] & 0xf;
            r = sub_020df8c8(tmp + 2, o->w38 + off2 + 2, tmp[1]);
            *r = 0xffff;
            off2 += 0x12;
            cnt++;
        }
    }
    o->w3c = cnt;
    o->h30 = 0;
    o->h32 = 0;
    o->h34 = 0;
}
