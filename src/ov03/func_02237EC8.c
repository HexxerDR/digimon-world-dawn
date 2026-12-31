#include "types.h"
#include "ov03_h.h"

extern u8 data_02253AB8;
extern u8 data_02237E38[];
void sub_022344f8(void);
void sub_0222f7c8(void);
void sub_0224ac50(s32);
void sub_02233b00(void *);

void func_ov03_02237EC8(void)
{
    if (data_02253AB8 == 0) {
        sub_022344f8();
    }
    sub_0222f7c8();
    sub_0224ac50(8);
    sub_02233b00(data_02237E38);
}
