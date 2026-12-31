#include "types.h"
extern void func_ov03_022461C8(void);
extern void func_ov03_0224627C(void);

extern u8 *data_02253B64;
extern void sub_0224a320(void *, s32, s32 *, s32 *);
extern void sub_022464fc(void);
extern void sub_0224cc74(s32, void *);

void func_ov03_022462D8(s32 a)
{
    s32 arr[2];

    sub_0224a320((void *)*(s32 *)data_02253B64, 0, &arr[0], &arr[1]);
    arr[1] = arr[1] + 0xc;
    sub_022464fc();
    if (arr[1] < 0xc0) {
        return;
    }
    if (data_02253B64[0x1e] != 0) {
        sub_0224cc74(a, (void *)func_ov03_0224627C);
        return;
    }
    sub_0224cc74(a, (void *)func_ov03_022461C8);
}
