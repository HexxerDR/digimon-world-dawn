#include "types.h"

extern u16 data_02253AD0;
extern u8 *data_02253AD4;
extern void sub_02243a58(void);
extern void sub_0222fd60(void);
extern s32 sub_02000d40(s32, s32);
extern void sub_02238fd4(void);
extern void sub_02239298(void);
extern s32 sub_02000d98(s32, s32);
extern void sub_02243a88(void);
extern void sub_02243a70(void);
extern void sub_02238d8c(void);
extern void sub_0224cc54(s32, s32);

void func_ov03_02238E58(s32 a)
{
    s32 r;

    sub_02243a58();
    sub_0222fd60();
    data_02253AD0 = data_02253AD0 + 4;
    r = sub_02000d40(data_02253AD0, 0x1c);
    if (r >= 4) {
        sub_02238fd4();
        return;
    }
    data_02253AD0 = data_02253AD0 - r;
    sub_02239298();
    sub_02000d98(data_02253AD0 * data_02253AD4[0x53], *(u16 *)(data_02253AD4 + 0x40));
    sub_02243a88();
    sub_02243a70();
    sub_02238d8c();
    *(s32 *)(data_02253AD4 + 0x38) = 0;
    sub_0224cc54(0, a);
}
