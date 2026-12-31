#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
extern u8 g_arm9_0212B2FC[];
extern u8 g_arm9_0212B2F0[];

typedef struct {
    s32 count;
    s32 capacity;
    s32 elemsize;
    s32 growby;
    u8 pad0[4];
    void *list;
} ArrS;

/* newer-version template: ArrayNth (bounds check, then list + elemsize * index); this version reports the error first */
void *func_arm9_020B09B8(ArrS *a, s32 index)
{
    if (index < 0 || index >= a->count) {
        sub_02019ad4(g_arm9_0212B2FC, g_arm9_0212B2F0, 0, 0x94);
    }
    if (index < 0 || index >= a->count) {
        return 0;
    }
    return (u8 *)a->list + a->elemsize * index;
}
