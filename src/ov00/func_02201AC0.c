#include "types.h"
#include "ov00_t.h"
#include "nitro_hwreg.h"

extern u8 D_022172D4[];
extern s32 D_0218A86C;
extern s32 D_0218EA0C;
extern void sub_02203628(void);
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, s32);
extern void sub_022057b4(void);
extern void sub_022040f0(void);
extern void sub_02061c88(void);
extern void sub_021ff5a0(void);
extern void sub_0207ac30(void);
extern void sub_022005d0(void);
extern void sub_022006a8(void);

static inline void Pre(s32 p)
{
    if (p != 0) {
        sub_020807cc();
    }
}

void func_ov00_02201AC0(void)
{
    s32 p;
    sub_02203628();
    p = *(s32 *)(D_022172D4 + 0x48);
    if (p != 0) {
        Pre(p);
        sub_020c6d28(D_0218EA0C, p);
        *(s32 *)(D_022172D4 + 0x48) = 0;
    }
    p = *(s32 *)(D_022172D4 + 0x54);
    if (p != 0) {
        Pre(p);
        sub_020c6d28(D_0218EA0C, p);
        *(s32 *)(D_022172D4 + 0x54) = 0;
    }
    p = D_0218A86C;
    if (p != 0) {
        Pre(p);
        sub_020c6d28(D_0218EA0C, p);
        D_0218A86C = 0;
    }
    reg_G2S_DB_BLDCNT = 0;
    sub_022057b4();
    sub_022040f0();
    sub_02061c88();
    sub_021ff5a0();
    sub_0207ac30();
    sub_022005d0();
    sub_022006a8();
}
