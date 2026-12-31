#include "types.h"

/* Thumb, CodeWarrior 1.2/sp2 family. Swaps the first two arguments, then tail-calls 0x020075BC. */
extern void sub_020075bc(void *, void *, s32);

void func_ov03_02228010(void *a, void *b, s32 c) {
    sub_020075bc(b, a, c);
}
