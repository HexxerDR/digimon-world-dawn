#include "types.h"
#include "arm9_ca.h"

extern u32 sub_02080abc(void);
extern s32 sub_0208117c(void);
extern void sub_02081110(void);

s32 func_arm9_0202B8B0(u8 *p)
{
    s32 r = -1;
    if (p != 0) {
        if (sub_02080abc() & 1) {
            r = *(s16 *)(p + 0x28);
        } else if (sub_0208117c() == 1 && *(s16 *)(p + 0x26) != -1) {
            sub_02081110();
            r = *(s16 *)(p + 0x26);
        }
    }
    return r;
}
