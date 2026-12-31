#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

typedef struct {
    u8 pad0[4];
    s16 cnt;
    u16 max;
    u8 pad8;
    u8 flag;
} Hb0224AC0C;

void func_ov03_0224AC0C(s32 a, Hb0224AC0C *p)
{
    p->cnt++;
    if (p->cnt < p->max) {
        return;
    }
    p->flag = 0;
    sub_0224cc54(1, a);
}
