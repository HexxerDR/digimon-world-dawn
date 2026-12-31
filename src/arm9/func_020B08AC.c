#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
void sub_020b0ba0(void *);
u8 *sub_020b09b8(void *, s32);
s32 sub_0201a108(u8 *, u8 *, s32);
void sub_020b0b74(void *, void *, s32);
extern u8 g_arm9_0212B328[];
extern u8 g_arm9_0212B2F0[];

typedef struct {
    s32 count;
    s32 capacity;
    s32 elemsize;
    s32 growby;
    u8 pad0[4];
    u8 *list;
} ArrS;

/* ArrayInsertAt: bounds error report, grow when full, shift the tail up by one element with memmove, then store */
void func_arm9_020B08AC(ArrS *arr, void *elem, s32 index)
{
    s32 old;
    u8 *dst;
    u8 *src;

    if (index < 0 || index > arr->count) {
        sub_02019ad4(g_arm9_0212B328, g_arm9_0212B2F0, 0, 0xa7);
    }
    if (arr->count == arr->capacity) {
        sub_020b0ba0(arr);
    }
    arr->count = arr->count + 1;
    old = arr->count - 1;
    if (index < old) {
        dst = sub_020b09b8(arr, index + 1);
        src = sub_020b09b8(arr, index);
        sub_0201a108(dst, src, arr->elemsize * (old - index));
    }
    sub_020b0b74(arr, elem, index);
}
