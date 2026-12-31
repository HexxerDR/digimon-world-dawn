#include "types.h"

extern u8 data_02250310[];
extern u8 data_02250308[];
extern s32 func_ov03_02227EB0(s8 *s);
extern void func_ov03_02228010(void *a, void *b, s32 c);

// Thumb; stores the lengths of two constant strings into the record at p and copies the strings in.
s32 func_ov03_02229424(u8 *p)
{
    *(s32 *)p = func_ov03_02227EB0((s8 *)data_02250310);
    func_ov03_02228010(p + 4, data_02250310, *(s32 *)p);
    *(s32 *)(p + 0x24) = 1;
    *(s32 *)(p + 0x28) = func_ov03_02227EB0((s8 *)data_02250308);
    if ((u32)*(s32 *)(p + 0x28) > 0xd) {
        return -1;
    }
    func_ov03_02228010(p + 0x2c, data_02250308, *(s32 *)(p + 0x28));
    return 0;
}
