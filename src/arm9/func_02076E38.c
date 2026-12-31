#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    u8 pad1e[6];
    s16 *p24;
    s32 w28;
} O02076E38;

extern s32 g_arm9_02181C08[];
extern O02076E38 *sub_02082478(s32);
extern s32 sub_020824b8(s32);
extern void sub_02076cb0(O02076E38 *);
extern u32 sub_02080abc(void);
extern s32 sub_0208113c(void);
extern s32 sub_020801a8(s32, s32, s32, s32);
extern void sub_020677e0(void);
extern void sub_0202b404(s32);
extern void sub_02076d98(void);
extern void sub_02049AE4(void);
extern void sub_02077138(O02076E38 *, s32);
extern s32 sub_0202b828(s32);

void func_arm9_02076E38(s32 a, s32 b, s32 c)
{
    O02076E38 *o;
    s32 r;
    s32 f;
    s16 *p;

    o = sub_02082478(g_arm9_02181C08[3]);
    r = sub_020824b8(c);
    f = 0;
    if (a != -1) {
        p = o->p24;
        if (*p != a) {
            *p = a;
            f = 1;
        }
    }
    if (f == 1) {
        sub_02076cb0(o);
    }
    if (((sub_02080abc() & 1) != 0 && sub_0208113c() == 0) || sub_020801a8(0x38, 0xa8, 0x38, 0x10) != 0) {
        sub_020677e0();
        if (o->w28 != -1) {
            sub_0202b404(o->w28);
            o->w28 = -1;
        }
        sub_02076d98();
        if (*o->p24 != 0) {
            o->h1c = 0x2332;
            return;
        }
        sub_02049AE4();
        sub_02077138(o, 1);
        o->h1c = 0x3f2;
        return;
    }
    if (sub_0202b828(r) != 0) {
        sub_020677e0();
        if (o->w28 != -1) {
            sub_0202b404(o->w28);
            o->w28 = -1;
        }
        sub_02076d98();
        if (*o->p24 != 0) {
            o->h1c = 0x2332;
            return;
        }
        sub_02049AE4();
        sub_02077138(o, 1);
        o->h1c = 0x3f2;
        return;
    }
    if ((sub_02080abc() & 2) == 0 && sub_020801a8(0, 0xa8, 0x38, 0x10) == 0) {
        return;
    }
    o->h1c = 0x2332;
}
