#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u16 h0;
    u8 pad2[0xc];
    u16 he;
    u8 pad10[0x10];
    s32 w20;
} G_02060494;

extern char g_arm9_cb_02063268[];
extern G_02060494 g_arm9_cb_02170F38;
extern s32 sub_0204b90c(u8, s32);

void func_arm9_02060494(s32 a)
{
    u8 *o = sub_02082320(g_arm9_cb_02063268, 0x121);
    g_arm9_cb_02170F38.w20 = sub_020824b8(o);
    *(s32 *)(o + 0x10) = 0;
    g_arm9_cb_02170F38.h0 = a;
    g_arm9_cb_02170F38.he = sub_0204b90c(4, a);
}
