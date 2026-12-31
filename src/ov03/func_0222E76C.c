#include "types.h"

extern s32 data_0225251C[];
extern s32 data_02252518[];
extern s32 data_0225254C[];

/* ring buffer push of 4 slots; index and count live in ov03 globals */
void func_ov03_0222E76C(s32 v)
{
    s32 cnt;
    s32 idx;
    s32 nxt;

    cnt = data_0225251C[0];
    idx = data_02252518[0];
    nxt = idx + 1;
    if (nxt == cnt) {
        return;
    }
    if (idx == cnt + 3) {
        return;
    }
    data_0225254C[idx] = v;
    data_02252518[0] = nxt;
    if (nxt >= 4) {
        data_02252518[0] = 0;
    }
}
