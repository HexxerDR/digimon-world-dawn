#include "types.h"
#include "ov11_y.h"

extern s32 g_022A8384;
extern s16 g_022A9178[];

s32 sub_0202a7c4(s32, s32, s32);
void sub_0202b93c(s16, s16, s16, s16, s32, s32);
u8 *sub_02082478(s32);
void sub_022a8f34(void);
void sub_022a7b9c(u8 *);

void func_ov11_022A8284(u8 *obj)
{
    s32 i;
    s32 j;
    u8 *p;

    *(s32 *)(obj + 0x3c) = sub_0202a7c4(0x3a, *(s16 *)(*(s32 *)(obj + 0x30) + 8), (s32)&g_022A8384);
    i = 0;
    j = 0;
    do {
        sub_0202b93c(g_022A9178[j], g_022A9178[j + 1], g_022A9178[j + 2], g_022A9178[j + 3], 0,
                     *(s32 *)(obj + 0x3c));
        i++;
        j += 4;
    } while (i < 8);
    *(s32 *)(obj + 0x20) = ((s16 *)*(s32 *)(*(s32 *)(obj + 0x28) + 0x7c))
        [*(s16 *)(*(s32 *)(obj + 0x30) + 2) + *(s16 *)(*(s32 *)(obj + 0x30) + 8)];
    sub_022a8f34();
    sub_022a7b9c(obj);
    p = sub_02082478(*(s32 *)(obj + 0x3c));
    *(u16 *)(p + 0x50) = 0x20;
    *(u16 *)(p + 0x52) = 0x20;
    *(u16 *)(p + 0x5a) = 0x40;
    *(s16 *)(p + 0x5c) = -4;
    *(u16 *)(p + 0x5e) = 0;
}
