#include "types.h"
#include "ov03_hb.h"

typedef struct {
    u8 b[4];
} B_022412C0;

extern B_022412C0 data_0224FFD0;
extern s8 data_02253B1C;
extern s32 data_02253B24;
extern void sub_02243320(s32, s32, s32);

void func_ov03_022412C0(void)
{
    B_022412C0 buf = data_0224FFD0;
    sub_02243320(data_02253B24, buf.b[data_02253B1C], buf.b[data_02253B1C]);
}
