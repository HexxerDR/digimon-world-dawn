#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_02082478(void);
s32 sub_0208117c(void);
void sub_02081110(void);

s32 func_arm9_0202B828(void)
{
    u8 *p;
    s32 r;
    p = func_arm9_02082478();
    r = 0;
    if (p != 0) {
        if (sub_0208117c() == 1) {
            if (*(s16 *)(p + 0x26) != -1) {
                sub_02081110();
                r = 1;
            }
        }
    }
    return r;
}
