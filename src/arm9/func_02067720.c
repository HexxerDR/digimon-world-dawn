#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x50];
    s16 *p50;
    s16 h54;
    u16 h56;
    s16 h58;
    u16 h5a;
} O_02067720;

extern s32 g_arm9_cb_0217EA10[];

void func_arm9_02067720(s32 k, s32 unused, O_02067720 *o)
{
    u16 m = o->h56;
    if ((m & sub_02080abc()) != 0 || (sub_0208117c() != 0 && k == 0)) {
        *o->p50 = o->h54;
        if (g_arm9_cb_0217EA10[2] == -1) {
            return;
        }
        sub_0202b404(g_arm9_cb_0217EA10[2]);
        g_arm9_cb_0217EA10[2] = -1;
        return;
    }
    m = o->h5a;
    if ((m & sub_02080abc()) != 0 || (sub_0208117c() != 0 && k == 1)) {
        *o->p50 = o->h58;
        if (g_arm9_cb_0217EA10[2] == -1) {
            return;
        }
        sub_0202b404(g_arm9_cb_0217EA10[2]);
        g_arm9_cb_0217EA10[2] = -1;
    }
}
