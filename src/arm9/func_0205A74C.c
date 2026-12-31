#include "types.h"
#include "arm9_j.h"
extern u8 g_arm9_02170E60[]; extern u8 D_02170E60[];
extern s32 sub_0202a370(void); extern void sub_02049AE4(void); extern void sub_02049A70(void);
void func_arm9_0205A74C(void) { u8 *q = D_02170E60; g_arm9_02170E60[5] = 1; if (sub_0202a370() != 0) { q[7] = 1; } sub_02049AE4(); sub_02049A70(); }
