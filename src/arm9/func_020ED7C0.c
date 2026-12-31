#include "types.h"

typedef struct {
    u8 pad0[0x44];
    s32 **f44;
    s32 **f48;
} O020ED7C0;

extern s32 sub_02030c34(void);
extern s32 sub_02030b2c(s32);

s32 func_arm9_020ED7C0(O020ED7C0 *o)
{
    if (sub_02030c34() > 1) return 0;
    if (o->f44 != 0 && sub_02030b2c((s32)o->f44[0]) >= 0) {
        if (o->f48 == 0) return 1;
    }
    if (o->f48 != 0 && sub_02030b2c((s32)o->f48[0]) >= 0) {
        if (o->f44 == 0) return 1;
    }
    return 0;
}
