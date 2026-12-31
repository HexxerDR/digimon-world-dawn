#include "types.h"

/* no template: pick an entry (30-byte records) by index, copy n bytes from its buffer, notify a hook, then store a 64-bit value */
typedef unsigned long long u64;
typedef void (*Hook)(s32, void *, s32);

extern u8 *g_arm9_021F59D8;

s32 func_0209CE9C(s32 x);
void func_020075BC(u8 *a, void *b, s32 c);
u64 func_02006490(void);

void func_arm9_020A83EC(s32 x, u8 *dst, s32 n)
{
    s32 idx;
    u8 *e;
    Hook fp;

    idx = func_0209CE9C(x);
    e = g_arm9_021F59D8 + idx * 0x30;
    if (*(void **)(e + 4) == NULL) {
        return;
    }
    if (*(s32 *)(e + 8) < n) {
        return;
    }
    func_020075BC(dst, *(void **)(e + 4), n);
    fp = *(Hook *)(g_arm9_021F59D8 + 0x604);
    if (fp != NULL) {
        fp(idx, *(void **)(e + 4), n);
    }
    if (*(s32 *)(g_arm9_021F59D8 + 0x608) == 0) {
        return;
    }
    if (*(void **)(e + 0x2c) == NULL) {
        return;
    }
    *(u64 *)(e + 0x24) = func_02006490();
}
