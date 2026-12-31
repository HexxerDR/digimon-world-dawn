#include "types.h"

extern void sub_0224cc54(s32, s32);
extern void sub_0224a62c(s32);
extern void func_0224BAD4(void *);
extern u8 *data_022539E8;

void func_ov03_0222F3DC(s32 a)
{
    s32 i;
    s32 e;
    s32 v;

    sub_0224cc54(0, a);
    v = *(s32 *)(data_022539E8 + 0x10);
    if (v != 0) {
        sub_0224cc54(0, v);
    }
    for (i = 0; i < 2; i++) {
        e = ((s32 *)data_022539E8)[i];
        if (e != 0) {
            sub_0224a62c(e);
        }
    }
    sub_0224a62c(*(s32 *)(data_022539E8 + 8));
    func_0224BAD4((void *)&data_022539E8);
}
