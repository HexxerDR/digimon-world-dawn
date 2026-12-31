#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x28]; s32 f28; } Obj0228F2CC;
extern s32 g_02298b3c;
extern Obj0228F2CC *sub_0208245c(void);
extern void sub_02286090(void);
extern s32 sub_0228caa0(void);
extern void sub_0207ad14(void);
extern void sub_0204f208(s32);
extern void sub_0204f25c(s32);
extern void sub_020604e8(void);

void func_ov06_0228F2CC(void)
{
    Obj0228F2CC *o = sub_0208245c();
    sub_02286090();
    sub_0228caa0();
    if (o->f28 >= 0) {
        sub_0207ad14();
        o->f28 = -1;
    }
    sub_0204f208(4);
    sub_0204f208(5);
    sub_0204f208(1);
    sub_0204f208(2);
    sub_0204f25c(1);
    sub_0204f25c(2);
    sub_020604e8();
    g_02298b3c = 0;
}
