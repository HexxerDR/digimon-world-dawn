#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x308];
    s32 w308;
    s32 w30c;
    s32 w310;
} Sub02293F68;

typedef struct {
    u8 pad0[0x24];
    Sub02293F68 *sub;
    u8 pad1[0x7e - 0x28];
    u8 b7e;
} Obj02293F68;

extern s32 g_022A4828[];

void sub_0202a610(s32);
void sub_0202eb88(s32);
void func_021FC63C(s32, s32);
Obj02293F68 *func_02082478(s32);
void sub_02295cbc(void);
void sub_022960a8(Obj02293F68 *);
void func_0204E82C(s32, s32);
void func_0204E848(s32, s32);
void sub_0229644c(void);
void sub_020686c8(s32, s32);
void sub_0206871c(s32, s32);
u8 sub_020687d0(s32, s32, s32, s32);
s32 sub_0207aaa8(u16, s32, s32, s32, s32);
s32 sub_0207a944(u16, s32, s32, s32, u16);
void sub_0207c034(s32, s32, s32);
void func_022292B0(void);
void func_02229298(void);

void func_ov07_02293F68(void)
{
    Obj02293F68 *o;

    sub_0202a610(2);
    sub_0202eb88(9);
    func_021FC63C(0x100, -1);
    func_021FC63C(-1, 0x100);
    o = func_02082478(g_022A4828[0]);
    sub_02295cbc();
    sub_022960a8(o);
    func_0204E82C(2, 1);
    func_0204E848(2, 1);
    sub_0229644c();
    sub_020686c8(1, 2);
    sub_0206871c(0, 2);
    o->b7e = sub_020687d0(10, 1, 0, 0);
    o->sub->w30c = sub_0207aaa8(0x1e5, 0, 0, 0xf, 0);
    o->sub->w308 = sub_0207a944(0x16d, 0x10, 0xa8, 0xf, 0);
    sub_0207c034(o->sub->w308, 1, -1);
    o->sub->w310 = sub_0207a944(0x17d, 0xa4, 0xb0, 0xe, 0);
    func_022292B0();
    func_02229298();
}
