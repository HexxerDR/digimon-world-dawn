#include "types.h"

typedef struct {
    u8 pad0[4];
    u16 h4;
    u8 pad6[0x21a];
    u8 b220[4];
    u32 v224;
    u8 pad228[0x28];
    u8 a250;
    u8 a251;
} Cb20DE090Obj;

extern void *g_arm9_021FA884;
extern u8 g_arm9_0212F848[];
extern u8 g_arm9_0212F844[];

void sub_020dc72c(void *);

void func_arm9_020DE090(void)
{
    Cb20DE090Obj *p;

    p = (Cb20DE090Obj *)g_arm9_021FA884;
    if (p->v224 == 0x80000000) {
        if (p->a250 == g_arm9_0212F848[0] && p->a251 == g_arm9_0212F848[1]) {
            p->h4 |= 0x100;
            return;
        }
        if (p->a250 == g_arm9_0212F844[0] && p->a251 == g_arm9_0212F844[1]) {
            p->h4 &= ~0x100;
            return;
        }
    }
    sub_020dc72c(p->b220);
    p = (Cb20DE090Obj *)g_arm9_021FA884;
    p->h4 |= 0x80;
}
