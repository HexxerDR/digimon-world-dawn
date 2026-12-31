#include "types.h"

u8 *func_ov03_0224CC7C(s32 list, s32 callback, s32 arg, u32 priority, u8 freeArg);

/* task.c of the DWC utility (pokebw2 lib/dwcutilui): DWCi_TSKlForm, the task does not free its argument */
u8 *func_ov03_0224CD08(s32 list, s32 callback, s32 arg, u32 priority)
{
    return func_ov03_0224CC7C(list, callback, arg, priority, 0);
}
