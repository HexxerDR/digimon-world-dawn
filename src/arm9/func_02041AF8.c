#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(s32 a);
void func_arm9_02080A80(void);
void sub_02081110(void);

void func_arm9_02041AF8(s32 p) {
    s32 v = func_arm9_02049800(p);
    func_arm9_02049800(p);
    if (v != 0) {
        return;
    }
    func_arm9_02080A80();
    sub_02081110();
}
