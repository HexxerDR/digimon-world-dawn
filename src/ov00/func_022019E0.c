#include "types.h"
#include "ov00_t.h"
#include "nitro_hwreg.h"

extern u8 D_022172D4[];
extern s32 D_0218A868;
extern s32 D_0218EA0C;
extern void sub_022035f0(void);
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, s32);
extern void sub_0220572c(void);
extern void sub_02204038(void);
extern void sub_02061c68(void);
extern void sub_021ff580(void);
extern void sub_0207ac0c(void);
extern void sub_02200578(void);
extern void sub_0220062c(void);

static inline void Pre(s32 p)
{
    if (p != 0) {
        sub_020807cc();
    }
}

void func_ov00_022019E0(void)
{
    s32 p;
    sub_022035f0();
    p = *(s32 *)(D_022172D4 + 0x6c);
    if (p != 0) {
        Pre(p);
        sub_020c6d28(D_0218EA0C, p);
        *(s32 *)(D_022172D4 + 0x6c) = 0;
    }
    p = *(s32 *)(D_022172D4 + 0x60);
    if (p != 0) {
        Pre(p);
        sub_020c6d28(D_0218EA0C, p);
        *(s32 *)(D_022172D4 + 0x60) = 0;
    }
    p = D_0218A868;
    if (p != 0) {
        Pre(p);
        sub_020c6d28(D_0218EA0C, p);
        D_0218A868 = 0;
    }
    reg_G2_BLDCNT = 0;
    sub_0220572c();
    sub_02204038();
    sub_02061c68();
    sub_021ff580();
    sub_0207ac0c();
    sub_02200578();
    sub_0220062c();
}
