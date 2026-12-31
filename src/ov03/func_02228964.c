#include "types.h"

s32 sub_022293b4(s32 v);
s32 func_0222880C(void *a, void *b, void *c);
s32 func_02228718(void *a, void *b, void *c);
s32 func_022286A8(void *a, void *b, void *c);

s32 func_ov03_02228964(s32 mode, void *a, void *b, void *c)
{
    switch (mode) {
    case 0:
        sub_022293b4(2);
        return func_0222880C(a, b, c);
    case 1:
        sub_022293b4(3);
        return func_02228718(a, b, c);
    case 2:
        sub_022293b4(5);
        return func_022286A8(a, b, c);
    }
    return -1;
}
