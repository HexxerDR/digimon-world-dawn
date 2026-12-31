#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(void);
void sub_02054854(u8 a);
void func_arm9_0202EA00(s32 a);

void func_arm9_02045648(void) {
    s32 v = func_arm9_02049800();
    sub_02054854((u8)v);
    if ((v & 0x80) != 0) {
        func_arm9_0202EA00(0xc41);
    }
}
