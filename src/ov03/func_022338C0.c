#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253A48;
extern u8 data_02253A44;
extern void sub_0222a7e0(void);
extern void sub_02244450(void *);
extern void func_0224BAD4(void *);

void func_ov03_022338C0(s32 a)
{
    sub_0222a7e0();
    if (a != 0 && data_02253A48[0x116] == 0 && data_02253A44 == 1) {
        sub_02244450(data_02253A48 + 0x117);
    }
    func_0224BAD4(&data_02253A48);
}
