#include "types.h"
#include "ov03_h.h"

extern u8 data_0224914C[];
extern u8 *data_02253B8C;
void sub_02249100(void);
void sub_02247d50(void *);

void func_ov03_022493C8(void)
{
    sub_02249100();
    sub_02247d50(data_0224914C);
    data_02253B8C[0xA90] = 8;
}
