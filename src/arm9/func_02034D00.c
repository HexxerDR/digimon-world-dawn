#include "types.h"
#include "arm9_aa.h"

typedef struct { u32 b[0x59]; } Blob164;

extern u8 *sub_02034760(s32);
extern s32 sub_020350e4(s32);
extern void sub_020075bc(u8 *, void *, s32);
extern void sub_02030d44(s32, u8 *);
extern void sub_02034e2c(u8 *, s32, Blob164);
extern s32 sub_02055848(s32, s32);
extern void func_arm9_02030BB0(u32, s32);
extern void sub_020330b8(s32);
extern u8 g_arm9_0213AA20[];

void func_arm9_02034D00(u8 *o)
{
    s32 id;
    u8 *rec;
    u8 *t;
    s32 r;
    Blob164 a;
    Blob164 b;

    rec = sub_02034760(*(s8 *)(o + 0x1f));
    id = *(s8 *)(o + 0x1f);
    t = &g_arm9_0213AA20[id * 8];
    r = sub_020350e4(id);
    if (*(s16 *)(rec + 0x10) == r) {
        *t |= 1;
    } else if (*(s16 *)(rec + 0x12) == r) {
        *t |= 2;
    } else if (*(s16 *)(rec + 0x14) == r) {
        *t |= 4;
    } else if (*(s16 *)(rec + 0x16) == r) {
        *t |= 8;
    }
    sub_020075bc(o, &a, 0x164);
    sub_02030d44(r, o);
    *(u16 *)(o + 0x56) = 0xffff;
    *(u16 *)(o + 0x58) = 0xffff;
    *(u16 *)(o + 0x5a) = 0xffff;
    b = a;
    sub_02034e2c(o, *(s16 *)(o + 0x20), b);
    *(s32 *)(o + 0x9c) = sub_02055848(*(s32 *)o, *(s16 *)(o + 0x76));
    func_arm9_02030BB0((u32)o, 0x10);
    sub_020330b8(r);
}
