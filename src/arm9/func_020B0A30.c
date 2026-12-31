#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
void sub_020b0bfc(void *, s32);
void sub_0209b9e0(u8 *);
extern u8 g_arm9_0212B348[];
extern u8 g_arm9_0212B2F0[];

typedef struct {
    s32 count;
    s32 capacity;
    s32 elemsize;
    s32 growby;
    u8 pad0[4];
    u8 *list;
} ArrS;

/* newer-version template: ArrayDestroy-style teardown (element loop, free list, free array) */
void func_arm9_020B0A30(ArrS *a)
{
    s32 i;

    if (a == 0) {
        sub_02019ad4(g_arm9_0212B348, g_arm9_0212B2F0, 0, 0x69);
    }
    for (i = 0; i < a->count; i++) {
        sub_020b0bfc(a, i);
    }
    sub_0209b9e0(a->list);
    sub_0209b9e0((u8 *)a);
}
