#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    void (*f10)(void);
    s32 pad14;
    s32 pad18;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    s32 f34;
} O020D3598;

extern void sub_020d3680(void);
extern void sub_020d3660(void);
extern void sub_020d3634(O020D3598 *);
extern s32 g_arm9_021F814C[];

void func_arm9_020D3598(s32 a, s32 b, s32 c, s32 d)
{
    O020D3598 *o = (O020D3598 *)sub_02082320((char *)sub_020d3680, 0x110);
    o->f10 = sub_020d3660;
    o->f1c = a;
    o->f20 = b;
    o->f24 = c;
    o->f28 = d;
    o->f30 = -1;
    g_arm9_021F814C[1] = -1;
    o->f2c = 0;
    o->f34 = o->f28;
    sub_020d3634(o);
    g_arm9_021F814C[0] = sub_020824b8((u8 *)o);
}
