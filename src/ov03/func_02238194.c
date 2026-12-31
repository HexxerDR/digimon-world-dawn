#include "types.h"
#include "ov03_hb.h"

extern u16 data_02253AC0;
extern u8 data_022383D8[];
void sub_0223847c(void);
void sub_02238478(void);
void sub_0223841c(void);
void sub_02244d2c(void);
void sub_02233b00(void *);

void func_ov03_02238194(void)
{
    sub_0223847c();
    sub_02238478();
    sub_0223841c();
    data_02253AC0 = data_02253AC0 + 1;
    if (data_02253AC0 < 0x438) {
        return;
    }
    sub_02244d2c();
    sub_02233b00(data_022383D8);
}
