#include "types.h"
#include "arm9_cb.h"

extern void sub_0207ad14(s32);
extern void sub_020cf6bc(s32);
extern void sub_0204f99c(s32 a);
extern void sub_0204f384(s32);

typedef struct {
    s8 a;
    u8 b;
} Pr;

typedef struct {
    s32 w0;
    u8 pad4[8];
    Pr pr[2];
    s32 w10;
} Obj;

void func_arm9_020CA88C(Obj *o)
{
    s32 i;
    if (o->w0 >= 0) {
        sub_0207ad14(o->w0);
        o->w0 = -1;
    }
    if (o->w10 >= 0) {
        sub_020cf6bc(o->w10);
        o->w10 = -1;
    }
    for (i = 0; i < 2; i++) {
        if (o->pr[i].b != 0xff) {
            sub_0204f99c(o->pr[i].b);
            o->pr[i].b = 0xff;
        }
        if (o->pr[i].a >= 0) {
            sub_0204f384(o->pr[i].a);
            o->pr[i].a = -1;
        }
    }
}
