#include "types.h"
#include "ov07_i.h"

void func_020529AC(void);
void func_0205294C(void);
void func_020529DC(void);

void func_ov07_022902DC(s32 mode)
{
    switch (mode) {
    case 0:
        func_020529AC();
        return;
    case 1:
        func_0205294C();
        return;
    case 2:
        func_020529DC();
        return;
    default:
        func_020529AC();
        return;
    }
}
