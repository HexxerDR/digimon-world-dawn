#include "types.h"
#include "arm9_d.h"

typedef struct {
    u32 flags;
    u32 w4;
    u16 h8;
    u8 pad_a[2];
    s32 id;
    u16 h10;
    u16 h12;
    u8 pad_14[2];
    s16 h16;
    s16 h18;
    s16 h1a;
    u8 pad_1c[0xc];
    u8 b28;
    u8 b29;
    s16 h2a;
} Ent58C64;

extern Ent58C64 g_arm9_0216CF6C[];
extern void sub_0207a6a4(u16, s16, s16, u16, u16, s32);
extern s32 sub_0207a944(u16, s16, s16, u16, u16);
extern void sub_0207a7f0(u16, s16, s16, u16, u16, s32);
extern s32 sub_0207aaa8(u16, s16, s16, u16, u16);

s32 func_arm9_02058C64(u16 a, s16 b, s16 c, u16 d, u16 e, s32 id)
{
    s32 i;
    Ent58C64 *p;
    u32 ok;

    p = g_arm9_0216CF6C;
    for (i = 0; i < 0x100; i++) {
        ok = (p->flags & 1) != 0;
        if (ok == 0) {
            p->flags = 0;
            p->flags |= 1;
            p->h8 = a;
            p->h16 = b;
            p->h18 = 0;
            p->h1a = c;
            p->h18 = 0;
            p->h10 = d;
            p->h12 = e;
            p->b28 = 0;
            p->b29 = 0;
            p->h2a = 0;
            p->id = id;
            if (id < 0x80 || id == 0xff) {
                if (p->id != 0xff) {
                    sub_0207a6a4(p->h8, p->h16, p->h1a, p->h10, p->h12, p->id);
                } else {
                    p->id = sub_0207a944(p->h8, p->h16, p->h1a, p->h10, p->h12);
                }
            } else {
                if (p->id != 0xfe) {
                    sub_0207a7f0(p->h8, p->h16, p->h1a, p->h10, p->h12, p->id - 0x80);
                } else {
                    p->id = sub_0207aaa8(p->h8, p->h16, p->h1a, p->h10, p->h12) + 0x80;
                }
                p->flags |= 0x80000000;
            }
            p->flags |= 0x80000;
            return p->id;
        }
        p++;
    }
    return -1;
}
