#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u16 a, b, c, d;
} Q02037B28;

extern void sub_0204fbdc(u8);
extern void sub_0204ff5c(u8, s8, Q02037B28, s32, s32);
extern void sub_0204ff40(u8);

void func_arm9_02037B28(s32 sel, u8 *list, s8 arg) {
    s32 i;
    for (i = 0; i < 3; i++) {
        Q02037B28 q;
        sub_0204fbdc(list[i]);
        if (sel == i) {
            q.b = 0x1c;
        } else {
            q.b = 0x21;
        }
        q.a = 0;
        q.c = 0x20;
        q.d = 5;
        sub_0204ff5c(list[i], arg, q, 0, 0);
        sub_0204ff40(list[i]);
    }
}
