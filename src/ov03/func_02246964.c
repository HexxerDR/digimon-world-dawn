#include "types.h"
#include "ov03_hb.h"

typedef struct {
    u8 pad[0x1a];
    s8 v;
} S_02246964;

extern S_02246964 *data_02253B64;
extern u8 data_02246880[];
extern void sub_020027f4(s32, s32);
extern void sub_0224cc74(s32, void *);

void func_ov03_02246964(s32 a)
{
    data_02253B64->v = data_02253B64->v - 1;
    sub_020027f4(0x4000050, data_02253B64->v);
    if (data_02253B64->v > -12) {
        return;
    }
    sub_0224cc74(a, data_02246880);
}
