#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0xc];
    s32 h;
    u16 *tbl;
} G022A4880;

typedef struct {
    u8 pad[0x39];
    u8 lvl;
} Ent022A0A40;

typedef struct {
    u8 pad0[0x63];
    s8 a;
    u8 pad1[2];
    s16 b;
} Obj022A0A40;

extern G022A4880 g_022A4880;

void sub_022a0ad0(void);
void func_0207AD14(s32);
Ent022A0A40 *func_022A2E4C(s32);
u32 sub_020cb73c(void);
s32 sub_0207aaa8(u16, s32, s32, s32, s32);

void func_ov07_022A0A40(Obj022A0A40 *o)
{
    u32 v;

    sub_022a0ad0();
    func_0207AD14(g_022A4880.h);
    g_022A4880.h = -1;
    if (func_022A2E4C(g_022A4880.tbl[o->b + o->a])->lvl > 0x14) {
        v = 0x191;
    } else {
        v = sub_020cb73c();
    }
    g_022A4880.h = sub_0207aaa8(v, 0x18, 0x38, 7, 0);
}
