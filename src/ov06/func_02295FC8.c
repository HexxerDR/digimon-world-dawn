#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x72]; s16 f72; } M02295FC8;
typedef struct { u8 pad0[0x24]; s32 f24; M02295FC8 *f28; s32 f2c; u8 f30; u8 f31; u16 f32; u8 f34; u8 f35; u8 f36; u8 pad37; s32 f38; s32 f3c; s32 f40; s16 f44; s16 f46; s16 f48; s16 f4a; } S02295FC8;
extern M02295FC8 *sub_02032ae4(s32);
extern u16 sub_0207aaa8(u16, s32, s32, u16, u16);
extern void sub_0207d298(s32, u16);
extern void sub_0207d358(s32, u16);
extern void sub_0207c078(s32, s32, s8);
extern void sub_02052f98(void *);
extern void sub_0205353c(void *);

void func_ov06_02295FC8(S02295FC8 *p)
{
    p->f28 = sub_02032ae4(p->f24);
    p->f2c = sub_0207aaa8(0xed, 999, 999, 6, 0);
    sub_0207d298(p->f2c, 2);
    sub_0207d358(p->f2c, 0x3a);
    if (p->f28->f72 == 5) {
        sub_0207c078(p->f2c, 1, 1);
    } else {
        sub_0207c078(p->f2c, 0, 1);
    }
    if (p->f28->f72 == 5) {
        p->f30 = 2;
    } else {
        p->f30 = 4;
    }
    p->f31 = 4;
    p->f32 = 0xffff;
    p->f34 = 7;
    p->f35 = 0;
    p->f36 = 3;
    p->f38 = p->f28->f72 * 0x14;
    p->f3c = p->f28->f72 * 0x14;
    p->f40 = 100;
    p->f44 = 2;
    p->f46 = 0x3b;
    p->f48 = 999;
    p->f4a = 999;
    sub_02052f98(&p->f30);
    sub_0205353c(&p->f30);
}
