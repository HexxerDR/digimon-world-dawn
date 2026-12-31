#include "types.h"
#include "arm9_j.h"

extern u8 *sub_02082478(void);
extern s32 sub_0208117c(void);

s32 func_arm9_0202B868(void)
{
    u8 *p;
    s32 r;
    p = sub_02082478();
    r = 0;
    if (p != 0) {
        if (sub_0208117c() == 1) {
            if (*(s16 *)(p + 0x26) != -1) {
                r = 1;
            }
        }
    }
    return r;
}
