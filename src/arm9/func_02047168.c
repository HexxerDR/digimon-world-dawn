#include "types.h"
#include "arm9_j.h"

u32 sub_0208245c(void);
void sub_02047198(u32 a, u8 *p);
extern u8 data_0214aff9[];

void func_arm9_02047168(void) {
    sub_02047198(sub_0208245c(), data_0214aff9);
}
