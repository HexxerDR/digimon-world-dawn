#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    s16 *p10;
} O020E5BB0;

extern O020E5BB0 *sub_021FA95C(void);
extern void sub_020e5c14(void);

void func_arm9_020E5BB0(void)
{
    s16 *p = sub_021FA95C()->p10;
    s32 i;
    sub_020e5c14();
    if (p == 0 || p[0] == -1) return;
    i = 0;
    do {
        if (p[i + 1] == 0) {
            func_arm9_0202EA98(p[i]);
        } else {
            func_arm9_0202EA00(p[i]);
        }
        i += 2;
    } while (p[i] != -1);
}
