#include "types.h"

extern s32 *data_02253B88;
extern void sub_02248db8(void);
extern void sub_02248dd8(s32);
extern s32 sub_02248c74(void);
extern s32 sub_02248bb8(void);

void func_ov03_02248CE4(u8 *a)
{
    s32 val;
    u8 *g;
    if (*(u16 *)(a + 2) != 0) {
        sub_02248db8();
        sub_02248dd8(9);
        return;
    }
    g = (u8 *)data_02253B88 + 0x1000;
    val = *(s32 *)(g + 0x3ac);
    if (val != 0) {
        if (sub_02248c74() != 0) {
            return;
        }
        sub_02248dd8(9);
        return;
    }
    if (sub_02248bb8() != 0) {
        return;
    }
    sub_02248dd8(9);
}
