#include "types.h"
#include "ov03_h.h"

extern s32 *data_022539E4;

void sub_0224cc48(s32, s32);
void sub_0224c4b8(s32);
void func_0224BAD4(void *);

void func_ov03_0222F198(void)
{
    sub_0224cc48(1, data_022539E4[0]);
    sub_0224c4b8(data_022539E4[1]);
    func_0224BAD4(&data_022539E4);
}
