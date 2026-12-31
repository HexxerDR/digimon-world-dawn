#include "types.h"
#include "ov03_hb.h"

typedef struct {
    u8 pad[0x14];
    u16 cnt;
    s8 v;
} S_0222F64C;

extern S_0222F64C *data_022539E8;
extern u8 data_0222F4BC[];
extern void sub_0224cc74(s32, void *);

void func_ov03_0222F64C(s32 a)
{
    data_022539E8->v = -1;
    data_022539E8->cnt = data_022539E8->cnt + 1;
    if (data_022539E8->cnt < 4) {
        return;
    }
    data_022539E8->cnt = 0;
    sub_0224cc74(a, data_0222F4BC);
}
