#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad[0x44];
    s32 *w44;
    s32 *w48;
    u8 pad2[0x14];
    s32 w60;
    s32 w64;
} O020ED72C;

extern u32 sub_02030c20_r(s32 *);

s32 func_arm9_020ED72C(O020ED72C *o)
{
    s32 *a = o->w44;
    if (a == 0 || o->w48 == 0) {
        if (o->w64 == 1) {
            if (sub_02030c20_r(a) & 0x10) {
                return 1;
            }
        }
        return 0;
    }
    if (sub_02030c20_r(a) & 0x10) {
        if (sub_02030b2c(*o->w48) >= 0) {
            return 1;
        }
    }
    if (sub_02030c20_r(o->w48) & 0x10) {
        if (sub_02030b2c(*o->w44) >= 0) {
            return 1;
        }
    }
    return 0;
}

