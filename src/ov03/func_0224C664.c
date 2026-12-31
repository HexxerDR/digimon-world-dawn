#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 *data_02253BD4;
extern void sub_0224c408(void);

void func_ov03_0224C664(u8 *p)
{
    s32 i = 0;
    sub_0224c408();
    if (p >= data_02253BD4 + 0x1a0) {
        i = 1;
    }
    sub_0224ab14(*(s32 *)(data_02253BD4 + i * 0x1a0 + 0x19c), (s32)p);
}
