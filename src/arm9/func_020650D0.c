#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad[0xec];
    s32 state;
    u8 *self;
    u8 pad2[0x28];
    s16 h118;
    s16 h11a;
    s16 h11c;
    s16 h11e;
    s16 h120;
    u8 b122;
} S_020650D0;

typedef struct {
    u8 pad[0xc];
    u16 h;
} G_020650D0;

extern G_020650D0 g_arm9_02170F38;
extern S_020650D0 *sub_02062338(void);

void func_arm9_020650D0(u16 a, s16 b, u8 c)
{
    S_020650D0 *p = sub_02062338();
    if (p == 0 || p->state == 6) return;
    p->self = (u8 *)p;
    {
        u8 *q = (u8 *)p + 0xf0;
        *(s16 *)(q + 0x28) = b;
        *(s16 *)(q + 0x2a) = 0;
        *(s16 *)(q + 0x2c) = 0;
        *(s16 *)(q + 0x2e) = 0;
        *(u8 *)(q + 0x32) = c;
        *(s16 *)(q + 0x30) = 0;
    }
    p->state = 6;
    g_arm9_02170F38.h = a;
}
