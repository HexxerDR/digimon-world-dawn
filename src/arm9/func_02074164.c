#include "types.h"
#include "arm9_cb.h"

extern u16 g_arm9_0217EC5C[];
extern s16 g_02119200[];
extern void func_022292EC(s8, s16, s16);

void func_arm9_02074164(s32 a, s32 x, s32 y)
{
    u16 *g = g_arm9_0217EC5C;
    s32 id = sub_02073f8c(a);
    u16 *q;
    if (id == -1) return;
    q = g + id;
    q[0x18] = x;
    q[0x20] = y;
    func_022292EC(a, x + g_02119200[id * 2], y + g_02119200[id * 2 + 1]);
}
