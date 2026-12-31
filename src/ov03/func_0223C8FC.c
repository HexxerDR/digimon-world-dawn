#include "types.h"
#include "ov03_h.h"

extern u8 data_02253AE4;
extern u8 data_02253AEC;
extern u8 data_0224FE4C[];
s32 sub_0223cd38(s32);
void sub_0223ca04(void);

void func_ov03_0223C8FC(u8 a)
{
    data_02253AE4 = a;
    data_02253AEC = sub_0223cd38(data_0224FE4C[a]);
    sub_0223ca04();
}
