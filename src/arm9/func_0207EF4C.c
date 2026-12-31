#include "types.h"
#include "arm9_d.h"

typedef struct {
    s32 f0;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
    u16 fe;
    u16 f10;
    s16 f12;
    s16 f14;
    u16 f16;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
} Req;

extern void sub_020529ac(void);
extern s32 sub_020743d4(s32);
extern u16 sub_0207ee70(void);
extern s32 sub_020804bc(s32, s32);
extern u32 sub_0204A05C(u32);
extern void sub_02051330(Req *);
extern s32 sub_02052a0c(Req *, s32, u16, s32);
extern void sub_02052474(s32, s16, Req *);
extern void sub_020529c4(void);
extern void sub_02051BC4(Req *);

void func_arm9_0207EF4C(s32 a, s16 b, s32 c, s32 d, u16 e)
{
    Req r;
    Req *p = &r;
    s32 n;

    if (d != 0) {
        sub_020529ac();
    }
    n = sub_020743d4(c);
    p->f4 = sub_0207ee70();
    p->fc = d;
    p->fa = e + 1;
    if (d == 0) {
        n = sub_020804bc(0, c) + 1;
    }
    p->f12 = n;
    p->f14 = 2;
    p->f1c = sub_0204A05C(p->f12 << 6);
    p->f20 = sub_0204A05C(p->f12 << 2);
    p->f0 = 1;
    sub_02051330(p);
    sub_02052a0c(p, c, 0, 0x270f);
    sub_02052474(a, b, p);
    if (d != 0) {
        sub_020529c4();
    }
    if (r.f12 != 0 && r.f14 != 0) {
        sub_02051BC4(&r);
        __clear(&r, sizeof(Req));
    }
}
