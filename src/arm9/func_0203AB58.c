#include "types.h"
#include "arm9_j.h"

extern u8 g_0213D914[];
void sub_0204F4A4(u32 a);

void func_arm9_0203AB58(void) {
    s8 v = *(s8 *)(g_0213D914 + 1);
    if (v == -1) {
        return;
    }
    sub_0204F4A4((u32)v);
    *(s8 *)(g_0213D914 + 1) = -1;
}
