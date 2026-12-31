#include "types.h"

extern u16 data_02253AF0;
extern u8 *data_02253AF4;
extern u16 data_0224FE78[];
extern s32 sub_02000d98(s32, s32);
extern void sub_0224b01c(s32, s32);
extern void sub_0223d734(s32, s32);
extern void sub_022433bc(void *, s32, s32, s32);
extern void sub_0223d5e0(s32, s32);
extern void sub_02243414(void);
extern void sub_0224af54(s32);
extern void sub_0223d00c(void);

void func_ov03_0223D8D0(void)
{
    s32 a;
    s32 q;
    s32 k;

    a = sub_02000d98(data_02253AF0, 0x1d);
    sub_0224b01c(*(s32 *)(data_02253AF4 + 0x14), 0);
    q = a;
    for (k = 0; k < 5; k++) {
        sub_0223d734(q, k);
        q++;
    }
    sub_022433bc((u8 *)*(s32 *)(data_02253AF4 + 8) + data_0224FE78[a] * 2, 0, 0x1e, 0x13);
    for (k = 0; k < 5; k++) {
        sub_0223d5e0(a, k);
        a++;
    }
    sub_02243414();
    sub_0224af54(*(s32 *)(data_02253AF4 + 0x14));
    sub_0223d00c();
}
