#include "types.h"
#include "arm9_j.h"

extern s32 g_arm9_02181C08[];

u32 sub_0208245c(void);
void sub_02049a58(void);

void func_arm9_020772D0(void) {
    sub_0208245c();
    g_arm9_02181C08[1] = 0;
    sub_02049a58();
}
