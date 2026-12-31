#include "types.h"

extern u8 *sub_02244ca8(void);
extern s32 sub_0223cd7c(void);
extern s32 sub_0223d54c(void);
extern void sub_02244d90(s32);
extern void sub_0223c8fc(s32);
extern void sub_0223c460(void);
extern void sub_0223e08c(s32);

s32 func_ov03_0223E20C(void)
{
    s32 r;

    sub_02244ca8();
    r = sub_0223cd7c();
    if (r == 0xe)
    {
        return 0;
    }
    if (sub_0223d54c() == 0)
    {
        sub_02244d90(9);
        return 1;
    }
    sub_0223c8fc(r);
    switch (r)
    {
    case 0:
    case 1:
    case 4:
    case 5:
    case 6:
        break;
    case 2:
    case 3:
    case 7:
    case 8:
        sub_0223c460();
        break;
    }
    sub_0223e08c(r);
    return 1;
}
