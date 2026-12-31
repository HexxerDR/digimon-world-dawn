#include "types.h"
#include "arm9_j.h"

extern s32 tbl_02135A28[];

s32 sub_02032f74(void);

s32 func_arm9_02033000(s32 v) {
    s32 i = sub_02032f74();
    if (i == -1) {
        return -1;
    }
    tbl_02135A28[i] = v;
    return i;
}
