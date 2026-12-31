#include "types.h"

extern void (*data_022522EC)(s32);

// Thumb; calls the function pointer stored in a global, passing the argument on.
void func_ov03_0222A3F8(s32 a)
{
    data_022522EC(a);
}

