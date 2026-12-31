#include "types.h"

typedef struct S { s32 a; u32 *b; } S;
extern S *data_02253AD8;
extern u8 data_0223AAE8[];
extern s32 sub_0224aecc(s32);
extern void sub_02231da0(void);
extern void sub_02244d90(s32);
extern void sub_02231d3c(s32);
extern void sub_02231d28(s32);
extern void sub_02233b00(void *);

void func_ov03_0223AB14(void)
{
    if (sub_0224aecc(1) != 0) {
        return;
    }
    if (sub_0224aecc(0) != 0) {
        return;
    }
    sub_02231da0();
    sub_02244d90(0x14);
    if (((u8 *)data_02253AD8)[0x29] == 0) {
        sub_02231d3c(0);
    }
    if (((u8 *)data_02253AD8)[0x29] == 0x20) {
        sub_02231d28(0);
    }
    sub_02233b00(data_0223AAE8);
}
