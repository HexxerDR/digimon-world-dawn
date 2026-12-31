#include "types.h"
#include "ov03_hb.h"

typedef struct {
    s32 h;
    u16 a;
    u16 b;
    u8 pad8;
    u8 f;
} S_0224AC50;

extern S_0224AC50 *data_02253BA0;
extern u8 data_0224AC0C[];
extern s32 sub_0224cd08(s32, void *, void *, s32);

s32 func_ov03_0224AC50(u16 a)
{
    S_0224AC50 *p = data_02253BA0;
    if (p->f != 0) {
        return 0;
    }
    p->h = sub_0224cd08(1, data_0224AC0C, p, 200);
    p->a = 0;
    p->b = a;
    p->f = 1;
    return 1;
}
