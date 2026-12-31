#include "types.h"

/* Thumb. Callback of func_ov03_0222A89C (merged into its function-list entry): forwards to 0x0200594C. */
extern u8 data_0225230C[];
extern void func_0200594C(void *h, u32 v, u32 n);

void func_ov03_0222A9A0(u32 v) {
    func_0200594C(data_0225230C, v, 0);
}
