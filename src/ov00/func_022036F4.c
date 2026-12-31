#include "types.h"
#include "ov00_t.h"
#include "nitro_hwreg.h"

extern u8 D_0213D150[];
extern u8 D_0218A504[];
extern void sub_022007ac(void);
extern void sub_020603f0(void);
extern void sub_021fee14(void);
extern void sub_022009dc(u16, s16, s16);
extern void func_0204CBB4(u16, u16, void *);
extern void sub_0204c1b4(void);
extern void func_0201A0E8(void *, void *, u32);
extern void sub_02204af0(void);
extern void sub_0206659c(void);
extern void sub_020667a8(void);
#define REG_POWCNT1 (reg_GX_POWCNT)

void func_ov00_022036F4(void)
{
    u16 *p = (u16 *)D_0213D150;
    s32 saved;
    REG_POWCNT1 |= 0x8000;
    sub_022007ac();
    sub_020603f0();
    sub_021fee14();
    sub_022009dc(p[0], p[3], p[5]);
    saved = *(s32 *)(D_0218A504 + 0x60);
    func_0204CBB4(0xc000, 1, p + 0x2e);
    sub_0204c1b4();
    func_0201A0E8(D_0218A504, p, 0x64);
    *(s32 *)(D_0218A504 + 0x60) = saved;
    sub_02204af0();
    sub_0206659c();
    sub_020667a8();
}
