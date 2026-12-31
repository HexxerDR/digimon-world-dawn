#include "types.h"

s32 sub_0208118c(void);
s32 sub_0208119c(void);
s32 sub_0208117c(void);

s32 func_arm9_020801A8(s32 x, s32 y, s32 w, s32 h)
{
    s16 a;
    s16 b;

    a = (s16)sub_0208118c();
    b = (s16)sub_0208119c();
    if (sub_0208117c() != 0)
    {
        if (x <= a)
        {
            if (x + w >= a)
            {
                if (y <= b)
                {
                    if (y + h >= b)
                    {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
