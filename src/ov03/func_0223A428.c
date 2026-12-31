#include "types.h"

typedef struct S { s32 a; u32 *b; } S;
extern S *data_02253AD8;
extern s32 data_0224FD80[];
extern u8 data_0223AB14[];
extern u8 data_0223A6CC[];
extern s32 sub_022469c4(void);
extern void sub_02233b00(void *);
extern void sub_02233a88(s32 *, s32);

void func_ov03_0223A428(void)
{
    s32 tbl[2];
    s32 out;
    u32 *p;
    tbl[0] = data_0224FD80[0];
    tbl[1] = data_0224FD80[1];
    if (sub_022469c4() != 0) {
        return;
    }
    if (((u8 *)data_02253AD8)[0x2a] == 0) {
        p = data_02253AD8->b;
        *p = *p & 0xc1fffcff;
        sub_02233b00(data_0223AB14);
        return;
    }
    sub_02233a88(&out, 0);
    ((void (*)(void *))tbl[out])((u8 *)data_02253AD8 + 8);
    sub_02233b00(data_0223A6CC);
}
