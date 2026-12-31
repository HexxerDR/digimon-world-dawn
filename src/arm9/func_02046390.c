#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 pad0[0x20];
    u16 h20;
    u16 h22;
} S_02046390;

extern void sub_0207d47c(s32);
extern void sub_0207d4e4(s32);
extern void sub_0207d4b0(s32);
extern void sub_0207d518(s32);

void func_arm9_02046390(S_02046390 *s)
{
    s32 m = func_arm9_02049800((s32)s);
    if (s->h20 != 0xffff) {
        if (m == 1) {
            sub_0207d47c(s->h20);
        } else {
            sub_0207d4e4(s->h20);
        }
    }
    if (s->h22 == 0xffff) {
        return;
    }
    if (m == 1) {
        sub_0207d4b0(s->h20);
        return;
    }
    sub_0207d518(s->h20);
}
