#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 w0;
    s32 w4;
    u8 b8_0 : 1;
    u8 pad9[1];
    u8 ba;
} O020DBF34;

extern O020DBF34 * volatile g_arm9_021FA820[];
extern s32 sub_020de564(void);
extern s32 sub_020dd364(void);
extern void sub_020dd19c_r(void *, s32);
extern void sub_020dd21c_r(void *);

s32 func_arm9_020DBF34(s32 a, s32 n)
{
    s32 r;
    O020DBF34 *q;
    if (g_arm9_021FA820[1]->ba != 0) {
        return 0;
    }
    switch (a) {
    default:
        return 0;
    case 0:
        r = 0;
        break;
    case 1:
        r = sub_020de564();
        break;
    case 2:
        r = sub_020dd364();
        break;
    }
    g_arm9_021FA820[1]->w4 = r;
    g_arm9_021FA820[1]->w0 = a;
    q = g_arm9_021FA820[1];
    q->b8_0 = (a == 2);
    if (n > 0) {
        sub_020dd19c_r((u8 *)g_arm9_021FA820[1] + 8, n);
    } else {
        sub_020dd21c_r((u8 *)g_arm9_021FA820[1] + 8);
    }
    return 1;
}
