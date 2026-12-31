#include "types.h"
#include "arm9_j.h"

void sub_020529ac(void);
void sub_0205294c(void);
void sub_0205297c(void);

void func_arm9_02074534(s32 x)
{
    switch (x) {
    case 0:
        sub_020529ac();
        break;
    case 1:
        sub_0205294c();
        break;
    case 2:
        sub_0205297c();
        break;
    default:
        sub_020529ac();
        break;
    }
}
