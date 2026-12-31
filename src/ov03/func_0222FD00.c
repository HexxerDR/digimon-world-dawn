#include "types.h"
#include "ov03_hb.h"

extern u8 data_022539F0[];
extern u8 data_0224F7D4[];
extern void sub_0201dc40(void *, u8 *, s32);
extern s32 sub_02233a78(void);

u8 *func_ov03_0222FD00(u8 *src)
{
    s32 r;
    sub_0201dc40(data_022539F0, src, 0x3f);
    if (src[5] == 0x78) {
        return data_022539F0;
    }
    r = sub_02233a78();
    if (src[5] == 0x79 && r != 0) {
        return data_022539F0;
    }
    data_022539F0[5] = data_0224F7D4[r];
    return data_022539F0;
}
