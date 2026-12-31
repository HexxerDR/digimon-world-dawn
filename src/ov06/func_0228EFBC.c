#include "types.h"
#include "ov06_s.h"

typedef struct { u8 a; u8 b; u8 c; u8 d; } Q0228EFBC;
typedef struct { u8 pad0[0x24]; s32 f24; u8 pad28[4]; s32 f2c; } Obj0228EFBC;
extern s32 sub_0208118c(void);
extern s32 sub_0208119c(void);
extern void sub_020ccd2c(Q0228EFBC, s32, s32, s32);

void func_ov06_0228EFBC(Obj0228EFBC *o)
{
    s32 x = sub_0208118c();
    s32 y = sub_0208119c();
    Q0228EFBC q;
    q.a = o->f24 * 9 + 2;
    q.b = 12;
    q.c = 10;
    q.d = 2;
    sub_020ccd2c(q, o->f2c, x, y);
}

