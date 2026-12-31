#include "types.h"

extern s32 sub_0222f858(void);
extern void sub_02244d90(s32);
extern void sub_020a9970(long long *);
extern void sub_0222f824(s32);
extern void sub_02235dec(void);
extern void sub_02233b00(void *);
extern u8 data_02253A8C;
extern u8 data_02253A90;
extern u8 data_02236070[];

void func_ov03_02236098(void)
{
    long long t[2];
    s32 spare[3];
    s32 m;

    m = sub_0222f858();
    switch (m)
    {
    case 0:
        sub_02244d90(7);
        break;
    case 1:
        sub_020a9970(t);
        if (data_02253A8C != 0 && t[0] == 0)
        {
            sub_02244d90(9);
            sub_0222f824(-1);
            return;
        }
        sub_02244d90(6);
        sub_02235dec();
        data_02253A90 = 1;
        break;
    default:
        return;
    }
    sub_02233b00(data_02236070);
}

