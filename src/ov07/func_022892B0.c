#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x4c];
    s32 h4c;
    s32 h50;
    u8 pad1[0x57 - 0x54];
    u8 b57;
    u8 b58;
} Obj022892B0;

void sub_020677e0(void);
void sub_0207ac0c(void);
void sub_02061c68(void);
void sub_022896c4(Obj022892B0 *);
void func_0202B404(s32);
void func_0204F99C(s32);
void sub_022899b0(void);
void sub_0203d3dc(void);

void func_ov07_022892B0(Obj022892B0 *o)
{
    sub_020677e0();
    sub_0207ac0c();
    sub_02061c68();
    sub_022896c4(o);
    if (o->h4c != -1) {
        func_0202B404(o->h4c);
        o->h4c = -1;
    }
    if (o->h50 != -1) {
        func_0202B404(o->h50);
        o->h50 = -1;
    }
    if (o->b57 != 0xff) {
        func_0204F99C(o->b57);
        o->b57 = 0xff;
    }
    if (o->b58 != 0xff) {
        func_0204F99C(o->b58);
        o->b58 = 0xff;
    }
    sub_022899b0();
    sub_0203d3dc();
}
