#include "types.h"
#include "ov08_x.h"

typedef struct { u16 v[60]; } Ov08Tbl78;
extern Ov08Tbl78 g_0228BE30;

s32 func_0203DF2C(u16);
s32 func_0203D720(s16);
void func_0203DB84(s32, s32);
s32 func_02030714(s32);
s32 func_0203DD40(u16);
void func_0203C5E8(s32);

void func_ov08_022875F4(s32 a, s32 b)
{
    Ov08Tbl78 t = g_0228BE30;
    s32 r = func_0203DF2C(t.v[a]);
    if (b != -1) {
        func_0203DB84(0, func_0203D720(b));
        func_0203DB84(1, func_0203DD40(func_02030714(b)));
    }
    func_0203C5E8(r);
}
