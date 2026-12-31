#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x24]; u32 f24; } S0228DBB0;
extern void sub_02203628(void);
extern void sub_0207ac30(void);
extern void sub_02061c88(void);
extern void sub_02060524(void);
extern void sub_02200c94(void);
extern void sub_022035f0(void);
extern void sub_0207ac0c(void);
extern void sub_02061c68(void);
extern void sub_020604e8(void);
extern void sub_02200c64(void);

void func_ov06_0228DBB0(S0228DBB0 *p)
{
    if (p->f24 & 1) {
        sub_02203628();
        sub_0207ac30();
        sub_02061c88();
        sub_02060524();
        sub_02200c94();
    } else {
        sub_022035f0();
        sub_0207ac0c();
        sub_02061c68();
        sub_020604e8();
        sub_02200c64();
    }
}
