#include "types.h"

/* Thumb. Calls the function pointer stored in a global, passing the argument on. */
extern void (*data_022522F8)(s32);

void func_ov03_0222A3E4(s32 a)
{
    data_022522F8(a);
}
