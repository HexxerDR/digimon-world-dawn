#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
void sub_020b0a30(s32);
void sub_0209b9e0(u8 *);
extern u8 g_arm9_0212B378[];
extern u8 g_arm9_0212B36C[];

typedef struct {
    s32 *arr;
    s32 count;
} ListS;

/* destroy: element loop, free the array, free the object; NULL reports an error and returns */
void func_arm9_020B0F6C(ListS *p)
{
    s32 i;

    if (p == 0) {
        sub_02019ad4(g_arm9_0212B378, g_arm9_0212B36C, 0, 0x51);
    }
    if (p == 0) {
        return;
    }
    for (i = 0; i < p->count; i++) {
        sub_020b0a30(p->arr[i]);
    }
    sub_0209b9e0((u8 *)p->arr);
    sub_0209b9e0((u8 *)p);
}
