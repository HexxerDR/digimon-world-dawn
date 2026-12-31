#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 w0;
    u16 f0 : 6;
    u16 f6 : 1;
    u16 f7 : 1;
    u16 f8 : 8;
    u8 pad6[0x1a];
    u8 b20[0x1219];
    u8 b1239;
} O020DDF40;

extern O020DDF40 *g_arm9_021FA884;
extern s32 sub_020a8dbc(s32);
extern void sub_020a8b6c(s32, void *, s32, s32);

void func_arm9_020DDF40(u8 *p)
{
    O020DDF40 *o = g_arm9_021FA884;
    if (o->b1239 == 0xff) {
        return;
    }
    if (sub_020a8dbc(o->b1239) == 0) {
        return;
    }
    if (g_arm9_021FA884->f6 == 1 || g_arm9_021FA884->f7 == 1) {
        return;
    }
    if (sub_020dc5d0((s32)o->b20, p[2], (u8 *)g_arm9_021FA884 + 0x420) != 1) {
        return;
    }
    sub_020a8b6c(1 << g_arm9_021FA884->b1239, o->b20, 0x70, 1);
}
