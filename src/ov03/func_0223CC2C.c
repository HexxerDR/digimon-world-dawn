#include "types.h"

extern void sub_02243a58(void);
extern void sub_0222fd60(void);
extern s32 sub_02000d40(s32, s32);
extern void sub_0223d8d0(void);
extern void sub_0223d00c(void);
extern void sub_02243a88(s32);
extern void sub_02243a70(void);
extern void sub_0223c938(void);
extern void sub_0224cc54(s32, s32);
extern u16 data_02253AF0;
extern u8 *data_02253AF4;

void func_ov03_0223CC2C(s32 p)
{
    s32 r5;
    s32 t;

    sub_02243a58();
    sub_0222fd60();
    if (data_02253AF0 > 6)
    {
        data_02253AF0 = data_02253AF0 - 6;
    }
    else
    {
        data_02253AF0 = 0;
    }
    r5 = sub_02000d40(data_02253AF0, 0x1d);
    if (r5 == 0x17)
    {
        sub_0223d8d0();
        return;
    }
    if (r5 > 0x17)
    {
        data_02253AF0 = data_02253AF0 + (0x1d - r5);
        r5 = 0;
    }
    sub_0223d00c();
    if (r5 != 0)
    {
        return;
    }
    t = (s32)(data_02253AF0 * 0x37) / 145;
    sub_02243a88(t);
    sub_02243a70();
    sub_0223c938();
    *(s32 *)(data_02253AF4 + 0x38) = 0;
    sub_0224cc54(0, p);
}
