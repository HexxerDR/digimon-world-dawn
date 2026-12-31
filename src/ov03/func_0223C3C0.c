#include "types.h"

extern u8 *sub_02244ca8(void);
extern s32 sub_020a9588(void *);
extern s32 sub_020a95b4(void *, void *);

s32 func_ov03_0223C3C0(void)
{
    u8 *p;

    p = sub_02244ca8();
    if (p[0x40] == 0)
    {
        return 0;
    }
    if (p[0xf6] == 0 && sub_020a9588(p + 0xc8) == 0)
    {
        if (sub_020a9588(p + 0xcc) == 0)
        {
            return 0;
        }
    }
    if (p[0xf5] == 0)
    {
        if (sub_020a9588(p + 0xc0) == 0)
        {
            return 0;
        }
        if (sub_020a9588(p + 0xc4) == 0)
        {
            return 0;
        }
        if (sub_020a95b4(p + 0xc0, p + 0xf0) == 0)
        {
            return 0;
        }
    }
    return 1;
}
