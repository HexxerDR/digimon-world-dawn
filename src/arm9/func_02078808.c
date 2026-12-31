#include "types.h"
#include "arm9_cb.h"

extern void sub_0207a03c(void);
extern void sub_02078dc0(void);
extern void sub_02078b70(void);
extern void sub_02078bc4(void);
extern void func_arm9_02078918(void *);
extern void sub_0204f99c_r(s32);
extern s32 g_arm9_0218EA0C[];

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    u8 pad20[0x28];
    u8 b48;
    u8 b49;
    u8 b4a;
    u8 pad4b;
    s32 w4c;
} O02078808;

void func_arm9_02078808(O02078808 *o)
{
    s32 p;

    sub_0204d444(o->w4c);
    func_021FD070(0);
    func_021FD194();
    sub_0207ac0c();
    sub_0207ac30();
    sub_0207a03c();
    sub_020748c8();
    sub_02078dc0();
    if (o->b48 != 0xff) {
        sub_0204f99c(o->b48);
        o->b48 = 0xff;
    }
    if (o->b49 != 0xff) {
        sub_0204f99c(o->b49);
        o->b49 = 0xff;
    }
    if (o->b4a != 0xff) {
        sub_0204f99c(o->b4a);
        o->b4a = 0xff;
    }
    sub_02078b70();
    sub_02078bc4();
    func_arm9_02078918(o);
    p = o->w1c;
    if (p != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], (void *)p);
}

