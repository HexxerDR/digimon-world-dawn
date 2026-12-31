#include "types.h"
#include "arm9_cb.h"

extern s32 sub_020db468(void);

s32 func_arm9_020DEFF4(u8 *p)
{
    s32 r = 5;
    if (p[2] != 10) return 0;
    switch (sub_020db468()) {
    case 12:
        r = 1;
        break;
    case 20:
        r = 2;
        break;
    case 21:
        r = 3;
        break;
    case 23:
        r = 1;
        break;
    }
    return r;
}
