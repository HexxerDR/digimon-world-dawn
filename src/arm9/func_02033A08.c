#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u32 a : 10;
    u32 f : 10;
    u32 c : 12;
} B02033A08;

extern u8 *sub_02032BA4(s32);
extern s32 sub_020306a8(s32);
extern B02033A08 *sub_02033c34(s32);

s32 func_arm9_02033A08(s32 id, s32 d)
{
    B02033A08 *p;
    s16 v;
    if (sub_02032BA4(id)[0x3b] == 0) {
        id = sub_020306a8(sub_02030698(id));
    }
    p = sub_02033c34(id);
    v = p->a + d;
    if (v > 999)
        v = 999;
    else if (v < 0)
        v = 0;
    p->a = v;
    return p->a;
}

