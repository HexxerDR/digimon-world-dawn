#include "types.h"
#include "ov03_hb.h"

extern s32 sub_0201db5c(void *);
extern s32 sub_0201a1c0(void *, void *, s32);

s32 func_ov03_02249E74(u8 *a, u8 *b, s32 n)
{
    s32 la = sub_0201db5c(a);
    s32 lb = sub_0201db5c(b);
    if (la < n || lb < n) {
        return 0;
    }
    return sub_0201a1c0(a + (la - n), b + (lb - n), n) == 0;
}
