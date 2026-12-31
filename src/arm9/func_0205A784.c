#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_02170E60[];

void sub_02049AE4(void);
void sub_02049A70(void);

void func_arm9_0205A784(void) {
    g_arm9_02170E60[4] = 1;
    sub_02049AE4();
    sub_02049A70();
}
