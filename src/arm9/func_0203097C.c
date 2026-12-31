#include "types.h"
#include "arm9_j.h"

typedef struct {
    u8 pad[0x260];
    u32 arr[10];
} Obj0203097C;

extern Obj0203097C g_arm9_021357C8;

void func_arm9_0203097C(void) {
    s32 i;
    for (i = 0; i < 10; i++) {
        g_arm9_021357C8.arr[i] = 0;
    }
}
