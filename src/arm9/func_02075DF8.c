#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x60];
    u8 b60[0x28];
} B02075DF8;

typedef struct {
    u8 pad0[0x72];
    s16 h72;
    s16 h74;
} Q02075DF8;

typedef struct {
    u8 pad0[0x20];
    Q02075DF8 *w20;
    B02075DF8 *w24;
    s32 w28;
    u8 pad2c[0x24];
    s32 w50;
    s32 w54;
} O02075DF8;

extern s32 g_arm9_0218EA0C[];
extern void sub_0204d444(s32);
extern void sub_0204d430(s32);
extern void sub_0207ac30(void);
extern void sub_0207ac0c(void);
extern void sub_0202b404(s32);
extern void sub_02076fc4(O02075DF8 *);
extern void sub_02051BC4(u8 *);
extern void sub_020770cc(void);
extern void sub_02076ffc(void);

void func_arm9_02075DF8(O02075DF8 *o)
{
    Q02075DF8 *q;
    B02075DF8 *b;
    sub_0204d444(o->w50);
    sub_0204d430(o->w54);
    sub_0207ac30();
    sub_0207ac0c();
    if (o->w28 != -1) {
        sub_0202b404(o->w28);
        o->w28 = -1;
    }
    sub_02076fc4(o);
    if (o->w20->h72 != 0 && o->w20->h74 != 0) {
        sub_02051BC4((u8 *)o->w20 + 0x60);
        sub_0201A154((u8 *)o->w20 + 0x60, 0, 0x28);
    }
    sub_020770cc();
    q = o->w20;
    if (q != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], q);
    b = o->w24;
    if (b != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], b);
    sub_02076ffc();
}
