#include "types.h"
#include "arm9_j.h"

extern s32 tbl_02135A28[];

void func_arm9_02033028(s32 a, s32 b)
{
    s32 ta;
    s32 tb;
    if (a < 0) {
        return;
    }
    if (a > 7) {
        return;
    }
    if (b < 0) {
        return;
    }
    if (b > 7) {
        return;
    }
    ta = tbl_02135A28[a];
    tb = tbl_02135A28[b];
    tbl_02135A28[a] = tb;
    tbl_02135A28[b] = ta;
}
