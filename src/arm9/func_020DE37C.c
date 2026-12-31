#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[4];
    u16 h4;
    u8 pad6[0x41a];
    u8 b420[1];
} O020DE37C;

extern O020DE37C *g_arm9_021FA884;
extern void sub_020de130(void);
extern void sub_020de074(void);
extern void sub_020de090(void);
extern void sub_0209fc04(u8 *, s32);
extern void sub_0209d230(void (*)(void), s32);
extern void sub_020a8a84(void (*)(void));
extern void sub_020a8a64(void (*)(void));

void func_arm9_020DE37C(s32 p)
{
    if (p != 0) return;
    sub_0209fc04(g_arm9_021FA884->b420, 0x10);
    sub_0209d230(sub_020de130, 0);
    sub_020a8a84(sub_020de074);
    sub_020a8a64(sub_020de090);
    g_arm9_021FA884->h4 |= 2;
}
