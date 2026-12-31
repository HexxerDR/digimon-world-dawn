#include "types.h"
#include "ov03_hb.h"

extern void sub_02007528(u8 *, s32, s32);
extern void sub_020075bc(void *, void *, s32);
extern s32 sub_0201fb80(void *);

void func_ov03_0224414C(u8 *a, u8 *b)
{
    u8 buf[4];
    s32 i;
    s32 j;
    sub_02007528(buf, 0, 4);
    for (i = 0; i < 4; i++) {
        sub_020075bc(a + i * 3, buf, 3);
        for (j = 0; j < 3; j++) {
            if (buf[j] != 0) {
                break;
            }
            buf[j] = 0x20;
        }
        b[i] = (u8)sub_0201fb80(buf);
    }
}
