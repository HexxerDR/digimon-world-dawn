#include "types.h"

typedef struct Hc5Hdr { u32 magic; u16 pad4; u16 ver; } Hc5Hdr;
typedef struct Hc5Out { u8 pad0[6]; s8 b6; s8 b7; } Hc5Out;

extern void sub_02006fdc(void);
void sub_020c9ce8(Hc5Hdr *);
u8 *sub_020c7b9c(Hc5Hdr *, u32);

static inline s32 hc5_magic(Hc5Hdr *p)
{
    if (p != 0 && p->magic == 0x4e465452) {
        return 1;
    }
    return 0;
}

static inline s32 hc5_ver(Hc5Hdr *p, u32 v)
{
    if (p != 0 && p->ver >= v) {
        return 1;
    }
    return 0;
}

static inline s32 hc5_ok(Hc5Hdr *p, u32 v)
{
    return hc5_magic(p) && hc5_ver(p, v);
}

s32 func_arm9_020C9DE0(Hc5Hdr *p, Hc5Out **out)
{
    s32 r4;
    u8 *q;

    if (p != 0 ? hc5_ok(p, 0x100) : 0) {
        r4 = 0;
    } else if (p != 0 ? hc5_ok(p, 1) : 0) {
        r4 = 1;
    } else {
        sub_02006fdc();
    }
    sub_020c9ce8(p);
    q = sub_020c7b9c(p, 0x46494e46);
    if (q == 0) {
        *out = 0;
        return 0;
    }
    *out = (Hc5Out *)(q + 8);
    if (r4 != 0) {
        (*out)->b7 = (*out)->b6;
        (*out)->b6 = 0;
    }
    return r4 + 1;
}
