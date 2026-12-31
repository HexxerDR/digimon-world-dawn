#include "types.h"
extern void func_ov03_022451C8(void);

extern u8 *data_02253B5C;
extern u8 data_02250128[];
extern void sub_0224a320(void *, s32, s32 *, s32 *);
extern void sub_0224a3cc(s32, s32, s32, s32);
extern void sub_0224cc74(s32, void *);

void func_ov03_022452A0(s32 p)
{
    s32 a;
    s32 b;
    s32 x;
    s32 ip;

    sub_0224a320(*(void **)(data_02253B5C + 0x10), 0, &a, &b);
    x = a - 8;
    a = x;
    ip = *(u16 *)(data_02250128 + 0xc);
    if (x > ip) {
        sub_0224a3cc(*(s32 *)(data_02253B5C + 0x10), -1, x, *(u16 *)(data_02250128 + 0x12));
        return;
    }
    a = ip;
    sub_0224a3cc(*(s32 *)(data_02253B5C + 0x10), -1, ip, *(u16 *)(data_02250128 + 0x12));
    sub_0224cc74(p, (void *)func_ov03_022451C8);
}
