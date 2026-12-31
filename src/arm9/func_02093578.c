#include "types.h"

void func_02007528(void *p, u8 v, s32 n);
s32 func_02093990(u16 *p, s32 n);
void func_02093634(u16 *dst, u32 v, s32 k, s32 n);

// Template: CPSi_big_mult (pokebw2 biginteger.c:150)
void func_arm9_02093578(u16 *dst, u16 *a, u16 *b, s32 n)
{
    s32 lenB;
    s32 i;
    s32 j;
    s32 lenA;

    func_02007528(dst, 0, n * 2);
    lenA = func_02093990(a, n);
    lenB = func_02093990(b, n);
    for (i = 0; i < lenB; i++) {
        for (j = 0; j < lenA && j < n - i; j++) {
            func_02093634(dst, (u32)a[j] * b[i], i + j, n);
        }
    }
}
