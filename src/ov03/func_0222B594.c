#include "types.h"

/* Thumb thunk: calls the function whose pointer is stored in the global at 0x022524BC, passing its argument on. */
extern void (*data_022524BC[])(s32);

void func_ov03_0222B594(s32 a) {
    data_022524BC[0](a);
}
