#include "types.h"
#include "arm9_j.h"

void sub_020529c4(void);
void sub_02052964(void);
void sub_02052994(void);

void func_arm9_02074574(s32 x)
{
    switch (x) {
    case 0:
        sub_020529c4();
        break;
    case 1:
        sub_02052964();
        break;
    case 2:
        sub_02052994();
        break;
    default:
        sub_020529c4();
        break;
    }
}
