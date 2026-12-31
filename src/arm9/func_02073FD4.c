#include "types.h"
extern s32 sub_02073f8c(s32);
extern void func_022292E0(s8);

typedef struct {
    u16 a[8];
    s32 b[8];
    u16 c[8];
    u16 d[8];
} Blk0217EC5C;

extern Blk0217EC5C g_arm9_0217EC5C;

void func_arm9_02073FD4(s32 a)
{
    s32 i = sub_02073f8c(a);
    if (i == -1) return;
    func_022292E0(a);
    g_arm9_0217EC5C.a[i] = 0xffff;
    g_arm9_0217EC5C.b[i] = 0;
    g_arm9_0217EC5C.c[i] = 0;
    g_arm9_0217EC5C.d[i] = 0;
}
