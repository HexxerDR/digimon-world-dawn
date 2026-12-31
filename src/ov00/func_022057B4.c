#include "types.h"
#include "ov00_t.h"

extern s32 D_02217624[];
extern s32 D_0218EA0C;
extern s32 D_02217614[];
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, s32);

static inline void Pre(s32 p)
{
    if (p != 0) {
        sub_020807cc();
    }
}

void func_ov00_022057B4(void)
{
    s32 *arr = D_02217624;
    s32 i = 0;
    s32 p;
    do {
        p = arr[i];
        if (p != 0) {
            Pre(p);
            sub_020c6d28(D_0218EA0C, p);
            arr[i] = 0;
        }
        i = i + 1;
    } while (i < 8);
    p = D_02217614[3];
    if (p == 0) return;
    Pre(p);
    sub_020c6d28(D_0218EA0C, p);
    D_02217614[3] = 0;
}
