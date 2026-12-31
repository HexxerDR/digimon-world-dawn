#include "types.h"
#include "arm9_j.h"

u16 *sub_0204F4FC(u32 a);
void sub_0204F4A4(u32 a);

void func_arm9_0204F4B0(u32 p) {
    for (;;) {
        if (*sub_0204F4FC(p) == 0) {
            return;
        }
        sub_0204F4A4(p);
    }
}
