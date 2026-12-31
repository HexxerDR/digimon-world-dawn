#include "types.h"
#include "ov03_hb.h"

typedef struct {
    u8 pad[0x1a];
    s8 v;
} S_0224627C;

extern S_0224627C *data_02253B64;
extern u8 data_022461C8[];
extern void sub_020027f4(s32, s32);
extern void sub_0224cc74(s32, void *);

void func_ov03_0224627C(s32 a)
{
    data_02253B64->v = data_02253B64->v + 1;
    sub_020027f4(0x4000050, data_02253B64->v);
    if (data_02253B64->v < 0) {
        return;
    }
    sub_0224cc74(a, data_022461C8);
}
