#include "types.h"
#include "ov16_g.h"

extern s32 D_022A5F60[];

void *sub_02082478(s32, s32);
u8 sub_02080aec(void *);
u8 sub_02080abc(u8);
s32 sub_0208117c(void);
void sub_0204bfa4(s32);
u16 sub_020502a0(u8, s8);
u16 sub_0202bf7c(u16);
void sub_02050368(u8, s8, s32);

typedef struct {
    u8 pad[0x29];
    u8 f29;
    s16 f2a;
    s16 f2c;
} Ov16G5844;

void func_ov16_022A5844(s32 param_1, s32 param_2)
{
    Ov16G5844 *p;
    s32 flags;
    s16 n;

    p = sub_02082478(D_022A5F60[0], param_2);
    n = p->f2c;
    flags = sub_02080abc(sub_02080aec(p));
    if (sub_0208117c() != 0 && param_1 > 1) {
        sub_0204bfa4(1);
        p->f2a = param_2 - 2;
    }
    if ((flags & 1) || sub_0202bf7c(sub_020502a0(p->f29, 0)) != 0) {
        sub_0204bfa4(1);
        p->f2a = param_2 - 2;
    } else if ((flags & 2) || sub_0202bf7c(sub_020502a0(p->f29, 1)) != 0) {
        sub_0204bfa4(3);
        p->f2a = 9999;
    } else {
        n = param_2 - 2;
    }
    if (n == p->f2c) {
        return;
    }
    if (n == 0) {
        sub_02050368(p->f29, 2, 5);
    } else {
        sub_02050368(p->f29, 2, 4);
    }
    if (n == 1) {
        sub_02050368(p->f29, 3, 3);
    } else {
        sub_02050368(p->f29, 3, 2);
    }
    if (n == 2) {
        sub_02050368(p->f29, 4, 7);
    } else {
        sub_02050368(p->f29, 4, 6);
    }
    p->f2c = n;
}
