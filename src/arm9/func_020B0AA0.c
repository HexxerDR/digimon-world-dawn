#include "types.h"

void *sub_0209ba14(s32);
void sub_02019ad4(void *, void *, s32, s32);
extern u8 g_arm9_0212B348[];
extern u8 g_arm9_0212B350[];
extern u8 g_arm9_0212B35C[];
extern u8 g_arm9_0212B2F0[];

typedef struct {
    s32 count;
    s32 capacity;
    s32 elemsize;
    s32 growby;
    s32 extra;
    u8 *list;
} ArrCreateS;

/* ArrayCreate: allocate the header and the list (capacity 8 when 0); each failed alloc reports an error */
ArrCreateS *func_arm9_020B0AA0(s32 elemsize, s32 capacity, s32 extra)
{
    ArrCreateS *a;

    a = (ArrCreateS *)sub_0209ba14(0x18);
    if (a == 0) {
        sub_02019ad4(g_arm9_0212B348, g_arm9_0212B2F0, 0, 0x52);
    }
    if (elemsize == 0) {
        sub_02019ad4(g_arm9_0212B350, g_arm9_0212B2F0, 0, 0x53);
    }
    if (capacity == 0) {
        capacity = 8;
    }
    a->count = 0;
    a->capacity = capacity;
    a->elemsize = elemsize;
    a->growby = capacity;
    a->extra = extra;
    if (a->capacity != 0) {
        a->list = (u8 *)sub_0209ba14(a->capacity * a->elemsize);
        if (a->list == 0) {
            sub_02019ad4(g_arm9_0212B35C, g_arm9_0212B2F0, 0, 0x5e);
        }
    } else {
        a->list = 0;
    }
    return a;
}
