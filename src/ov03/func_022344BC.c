#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253A74;
s32 sub_02249c68(void);
void sub_0224cc54(s32, s32);

void func_ov03_022344BC(s32 a)
{
    u8 *p;
    if (sub_02249c68() == 0) {
        return;
    }
    p = data_02253A74 + 0x1e000;
    p[0x2a1] = 1;
    sub_0224cc54(0, a);
}
