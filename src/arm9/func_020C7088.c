#include "types.h"

void sub_020c7320(s32 *);
s32 sub_020c72f8(u8 *, s32, s32);
s32 *sub_020c7298(s32 *, s32);
s32 sub_020c72c8(u8 *, s32 *, s32);
void sub_02007478(s32, void *, s32);

/* NitroSystem FND heapcommoni.h / expheap.c */
#define NNSi_FndSetBitValue(data, st, bits, val) do { \
    u32 maskBits = (u32)((1 << (bits)) - 1);          \
    u32 newVal = (val) & maskBits;                    \
    (void)(maskBits <<= st);                          \
    (data) &= ~maskBits;                              \
    (data) |= newVal << (st);                         \
} while (0)

static inline void SetAllocDirForMBlock(u16 *pMBHead, u16 direction)
{
    NNSi_FndSetBitValue(pMBHead[1], 15, 1, direction);
}

static inline void SetAlignmentForMBlock(u16 *pMBHead, u16 alignment)
{
    NNSi_FndSetBitValue(pMBHead[1], 8, 7, alignment);
}

static inline void SetGroupIDForMBlock(u16 *pMBHead, u16 groupID)
{
    NNSi_FndSetBitValue(pMBHead[1], 0, 8, groupID);
}

static inline u32 GetOffsetFromPtr(void *start, void *end)
{
    return (u32)end - (u32)start;
}

s32 func_arm9_020C7088(u8 *self, s32 a, s32 b, s32 c, u16 flag)
{
    s32 loc[6];
    s32 old;
    s32 r5;
    s32 r4;
    s32 d;
    s32 *ptr;

    sub_020c7320(loc);
    old = loc[1];
    r4 = b - 0x10;
    loc[1] = r4;
    loc[3] = old;
    loc[2] = c + b;
    r5 = sub_020c72f8(self, a, c + b);
    if ((u32)(loc[1] - loc[0]) < 0x10) {
        loc[1] = loc[0];
    } else {
        ptr = sub_020c7298(loc, 0x4652);
        r5 = sub_020c72c8(self, ptr, r5);
    }
    if ((u32)(loc[3] - loc[2]) < 0x10) {
        loc[2] = loc[3];
    } else {
        ptr = sub_020c7298(&loc[2], 0x4652);
        r5 = sub_020c72c8(self, ptr, r5);
    }
    d = loc[2] - loc[1];
    if (((u16)(*(s32 *)(self - 4) & 0xff) & 1) != 0) {
        sub_02007478(0, (void *)loc[1], d);
    }
    loc[4] = r4;
    loc[5] = loc[2];
    ptr = sub_020c7298(&loc[4], 0x5544);
    SetAllocDirForMBlock((u16 *)ptr, flag);
    SetAlignmentForMBlock((u16 *)ptr, (u16)GetOffsetFromPtr((void *)loc[1], ptr));
    SetGroupIDForMBlock((u16 *)ptr, *(u16 *)(self + 0x10));
    sub_020c72c8(self + 8, ptr, *(s32 *)(self + 0xc));
    return b;
}
