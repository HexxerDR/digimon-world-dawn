#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253A48;
extern u8 data_02253A44;
extern s32 sub_0222a2dc(void *);

s32 func_ov03_02233850(void)
{
    if (sub_0222a2dc(data_02253A48) == 0) {
        data_02253A44 = 1;
        return 1;
    }
    {
        u8 v = data_02253A48[0x116];
        if (v == 1 || (u8)(v + 0xfd) <= 2) {
            return 0;
        }
    }
    return 2;
}
