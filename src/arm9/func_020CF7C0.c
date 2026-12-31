#include "types.h"
#include "arm9_cb.h"

typedef struct T020CF7C0 T020CF7C0;
typedef s16 *(*Fn020CF7C0)(T020CF7C0 *, s16 *);

struct T020CF7C0 {
    u8 b0_0 : 1;
    u8 pad1[3];
    s32 w4;
    u8 pad8[0x2c];
    s16 h34;
    s16 h36;
};

typedef struct {
    u8 pad[0x1c];
    T020CF7C0 *w1c;
} O020CF7C0;

typedef struct {
    s32 w0;
    Fn020CF7C0 f4;
} Ent020CF7C0;

extern s32 g_arm9_021F7F80;
extern Ent020CF7C0 g_arm9_0212EAAC[];
extern O020CF7C0 *func_arm9_02082478_r(void);
extern s16 *sub_020d0610(s32, s32);

s32 func_arm9_020CF7C0(s32 a, s32 b)
{
    T020CF7C0 *t;
    s16 *p;
    Fn020CF7C0 f;
    s32 z;

    if (g_arm9_021F7F80 == 0) {
        return 0;
    }
    if (a < 0 || a >= 8) {
        return 0;
    }
    t = &func_arm9_02082478_r()->w1c[a];
    if (t->b0_0 == 0) {
        return 0;
    }
    p = sub_020d0610(t->w4, b);
    if (p == 0) {
        return 0;
    }
    t->h34 = 0;
    t->h36 = 0;
    while (p != 0) {
        f = g_arm9_0212EAAC[*p].f4;
        if (f == 0) {
            p = 0;
        } else {
            p = f(t, p);
        }
    }
    return 1;
}
