#include "types.h"
#include "arm9_j.h"
extern u8 data_0214affe[];

u32 sub_0208245c(void);
void sub_02047198(u32 a, u8 *p);

void func_arm9_02047180(void) {
    sub_02047198(sub_0208245c(), (u8 *)data_0214affe);
}
