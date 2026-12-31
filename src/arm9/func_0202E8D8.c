#include "types.h"

extern void sub_0201A154(u8 *, s32, s32);
extern void sub_020297d0(u8 *, u8 *);
extern s32 sub_0202e9ac(void);
extern void sub_0203097c(void);
extern void sub_02030880(u8 *);
extern void sub_020308a4(u8 *);
extern void sub_020cd0f8(void);
extern void func_021FAC64(s32);
extern void sub_02007478(s32, void *, s32);
extern void sub_0202eb48(void);
extern void func_arm9_0202EA00(s32);
extern void sub_020e5b6c(void);
extern void sub_020344e4(void);
extern u8 g_arm9_0211DA08[];
typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    u8 arr10[4];
    u16 h14;
} A02134BE0;
extern A02134BE0 g_arm9_02134BE0;

void func_arm9_0202E8D8(u8 *p)
{
    sub_0201A154(p, 0, 0x7b2c);
    sub_020297d0(p, g_arm9_0211DA08);
    *(s32 *)(p + 0x230) = 0x3e8;
    *(s32 *)(p + 0x25c) = *(s32 *)(p + 0x234) = sub_0202e9ac();
    *(s16 *)(p + 0x238) = 0;
    *(s16 *)(p + 0x23a) = -1;
    *(s32 *)(p + 0x244) = 0x64;
    *(s32 *)(p + 0x248) = 0;
    *(u8 *)(p + 0x3a28) = 0;
    sub_0203097c();
    sub_02030880(p);
    sub_020308a4(p);
    sub_020cd0f8();
    *(s32 *)(p + 0x4080) = 0;
    func_021FAC64(-1);
    sub_02007478(0, (void *)g_arm9_02134BE0.arr10, 8);
    g_arm9_02134BE0.h14 = 0xffff;
    sub_0202eb48();
    func_arm9_0202EA00(0xca3);
    sub_020e5b6c();
    sub_020344e4();
}


