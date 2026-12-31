#include "types.h"

/* Thumb. Fills three words at out[0..2] from globals; out[1] = B - func_0222B5D4 unless B == -1. */
extern s32 data_022524E8;
extern s32 data_02250358;
extern s32 data_02252528;
extern s32 func_0222B5D4(void);

s32 func_ov03_0222B2F0(s32 *out) {
    out[0] = data_022524E8;
    if (data_02250358 == -1) {
        out[1] = -1;
    } else {
        s32 r = func_0222B5D4();
        out[1] = data_02250358 - r;
    }
    out[2] = data_02252528;
    return 1;
}
