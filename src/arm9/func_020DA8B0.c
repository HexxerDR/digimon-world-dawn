#include "types.h"
#include "arm9_cb.h"

typedef struct { u16 h0; u16 h2; } S_020DA8B0;
typedef void (*Fn_020DA8B0)(void *);

extern void sub_020dbbc8(void);
extern s32 sub_020da900(void);
extern u8 g_arm9_cb_0212F504[];
extern struct { u8 pad[0x18]; Fn_020DA8B0 fn; } g_arm9_cb_021F81E0;

void func_arm9_020DA8B0(S_020DA8B0 *p)
{
    Fn_020DA8B0 f;
    if (p->h2 != 0) {
        sub_020da2f8(p->h2);
        sub_020dbbc8();
        return;
    }
    if (sub_020da900() != 0) {
        return;
    }
    f = g_arm9_cb_021F81E0.fn;
    if (f != 0) {
        f(g_arm9_cb_0212F504);
    }
    sub_020dbbc8();
}
