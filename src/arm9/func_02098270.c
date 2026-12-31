#include "types.h"

extern u8 *g_arm9_021F5010;
extern u8 data_02097C70[];
extern void sub_02005C24(u8 *p);
extern s32 sub_02004EC0(u8 *p);
extern void sub_02005104(u8 *a, void *cb, u8 *b, u8 *c, s32 d, s32 e);
extern void sub_02004DB8(s32 a);

void func_arm9_02098270(void) {
    u8 *g;
    s32 r;
    g = g_arm9_021F5010;
    sub_02005C24(g + 0x13d8);
    g = g_arm9_021F5010;
    *(s32 *)(g + 0x1000 + 0x3f0) = 0;
    g = g_arm9_021F5010;
    if (*(s32 *)(g + 0x1000 + 0x384) != 0) {
        r = sub_02004EC0(g + 0x1318);
        if (r == 0) {
            return;
        }
    }
    g = g_arm9_021F5010;
    sub_02005104(g + 0x1318, data_02097C70, (u8 *)&g_arm9_021F5010, g + 0x1000, 0x1000, 0x10);
    g = g_arm9_021F5010;
    sub_02004DB8((s32)(g + 0x1318));
}
