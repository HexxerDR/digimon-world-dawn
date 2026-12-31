#include "types.h"
#include "ov07_oc.h"

extern s32 g_0218EA0C;
extern s32 g_022A4828[];

#define FREE_AT(i) do { \
    h = p[(i)]; \
    if (h != 0) func_020807CC(); \
    func_020C6D28(g_0218EA0C, h); \
} while (0)

void func_ov07_0229409C(void)
{
    s32 *p;
    s32 h;
    p = (s32 *)func_0208245C();
    FREE_AT(9);
    FREE_AT(10);
    FREE_AT(11);
    FREE_AT(12);
    FREE_AT(13);
    FREE_AT(14);
    FREE_AT(15);
    FREE_AT(16);
    FREE_AT(17);
    h = p[18];
    if (h != 0) func_020807CC();
    func_020C6D28(g_0218EA0C, h);
    g_022A4828[0] = -1;
    g_022A4828[1] = 0;
    sub_0203d3dc();
}
