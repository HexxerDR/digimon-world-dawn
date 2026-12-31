#include "types.h"
#include "ov07_i.h"

void func_020529C4(void);
void func_02052964(void);
void func_020529F4(void);

void func_ov07_0229031C(s32 mode)
{
    switch (mode) {
    case 0:
        func_020529C4();
        return;
    case 1:
        func_02052964();
        return;
    case 2:
        func_020529F4();
        return;
    default:
        func_020529C4();
        return;
    }
}
