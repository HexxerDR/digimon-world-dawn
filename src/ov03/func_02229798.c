#include "types.h"

extern s32 data_0225152C[];
extern s32 data_02251524[];
extern void func_ov03_0222A3E4(void);

// Thumb; if a handle is set, releases it through 0x0222A3E4 and clears the slot (two slots).
void func_ov03_02229798(void)
{
    if (data_0225152C[0] != 0) {
        func_ov03_0222A3E4();
        data_0225152C[0] = 0;
    }
    if (data_02251524[0] != 0) {
        func_ov03_0222A3E4();
        data_02251524[0] = 0;
    }
}
