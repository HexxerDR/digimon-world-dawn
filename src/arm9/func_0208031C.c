#include "types.h"

u32 *sub_02080244(s32, s32);
s32 sub_020c6d68(s32, u32, s32);
void sub_020807b4(void);
s32 sub_0202a5f4(void);
u32 sub_020807f4(void);
void sub_020807cc(void);
void sub_020c6d28(s32, void *);
void sub_02007788(void *, u8 *);
void sub_02007860(void *, u8 *);
void sub_02007938(void *, u8 *);
extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];

static inline void Uncomp(u32 *h, u8 *dst)
{
    switch (*h & 0xf0) {
    case 0x10:
        sub_02007788(h, dst);
        break;
    case 0x20:
        sub_02007860(h, dst);
        break;
    case 0x30:
        sub_02007938(h, dst);
        break;
    }
}

s32 func_arm9_0208031C(u8 **out, s32 a, s32 b)
{
    u32 *blk;
    u32 size;
    u8 *res;
    u32 t;

    blk = sub_02080244(a, b);
    if (blk == 0) {
        return 0;
    }
    size = ((blk[0] >> 8) + 0xf) & ~0xf;
    res = (u8 *)sub_020c6d68(g_arm9_0218EA0C[0], size, 0x10);
    if (res) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        t = sub_020807f4();
        if (t <= g_arm9_0218EA10[0]) {
            t = g_arm9_0218EA10[0];
        }
        g_arm9_0218EA10[0] = t;
    }
    *out = res;
    if (*out == 0) {
        if (blk != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], blk);
        return 0;
    }
    Uncomp(blk, *out);
    if (blk != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], blk);
    return size;
}