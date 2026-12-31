#include "types.h"
#include "ov03_hb.h"

typedef struct S { s32 a; u32 *b; } S;
extern S *data_02253AD8;
extern u8 data_0223AB14[];
extern s32 sub_022469c4(void);
extern void sub_02233b00(void *);

void func_ov03_0223A204(void)
{
    if (sub_022469c4() != 0) {
        return;
    }
    *data_02253AD8->b &= 0xc1fffcff;
    sub_02233b00(data_0223AB14);
}
