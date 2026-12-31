#include "types.h"
#include "arm9_cb.h"

extern s32 sub_0208113c(void);
extern u32 sub_02080aac(void);

s32 func_arm9_020CCCD4(u32 f)
{
    if ((f & 1) != 0 && sub_0208113c() != 0) {
        return 1;
    }
    if ((f & 2) != 0 && (sub_02080aac() & 0xf0) != 0) {
        return 1;
    }
    if ((f & 4) != 0 && (sub_02080aac() & 0x300) != 0) {
        return 1;
    }
    return 0;
}
