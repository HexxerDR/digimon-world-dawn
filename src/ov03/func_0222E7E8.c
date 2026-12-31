#include "types.h"

/* AtermApc_InitEventBuf (pokebw2 dwcutil atermset.c) */
u32 func_02006B84(void);
void func_02006B98(u32 e);
extern int data_0225251C;
extern int data_02252518;
extern int data_0225254C[4];

void func_ov03_0222E7E8(void)
{
    u32 irq = func_02006B84();
    int i;

    data_02252518 = 0;
    data_0225251C = 0;
    for (i = 0; i < 4; i++) {
        data_0225254C[i] = 0;
    }
    func_02006B98(irq);
}
