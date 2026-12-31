#include "types.h"
#include "arm9_d.h"

extern u32 *sub_0207dbfc(s32);
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, void *);
extern void sub_02007788(void *, s32);
extern void sub_02007860(void *, s32);
extern void sub_02007938(void *, s32);
extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];

static inline void Uncomp(u32 *h, s32 dst)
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

u32 func_arm9_0207DD30(s32 *out, s32 id)
{
    u32 *h;
    u32 size;
    s32 mem;
    u32 t;

    h = sub_0207dbfc(id);
    if (h == 0) {
        return 0;
    }
    size = ((*h >> 8) + 0xf) & ~0xf;
    mem = sub_020c6d68(g_arm9_0218EA0C[0], size, 0x10);
    if (mem != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        t = sub_020807f4();
        if (t <= g_arm9_0218EA10[0]) {
            t = g_arm9_0218EA10[0];
        }
        g_arm9_0218EA10[0] = t;
    }
    *out = mem;
    if (*out == 0) {
        if (h != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], h);
        return 0;
    }
    Uncomp(h, *out);

    if (h != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], h);
    return size;
}
