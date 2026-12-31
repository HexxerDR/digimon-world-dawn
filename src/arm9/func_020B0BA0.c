#include "types.h"

void *sub_0209b9f8(void *, s32);
void sub_02019ad4(void *, void *, s32, s32);
extern u8 g_arm9_0212B35C[];
extern u8 g_arm9_0212B2F0[];

typedef struct {
    u8 pad0[4];
    s32 capacity;
    s32 elemsize;
    s32 growby;
    u8 pad1[4];
    void *list;
} ArrGrowS;

/* newer-version template: ArrayGrow (capacity += growby; realloc list) */
void func_arm9_020B0BA0(ArrGrowS *a)
{
    a->capacity = a->capacity + a->growby;
    a->list = sub_0209b9f8(a->list, a->capacity * a->elemsize);
    if (a->list == 0) {
        sub_02019ad4(g_arm9_0212B35C, g_arm9_0212B2F0, 0, 0x41);
    }
}
