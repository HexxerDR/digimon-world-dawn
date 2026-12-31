#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[4];
    s32 wc;
    u8 pad10[0x10];
} E020E62F8;

typedef struct {
    u8 pad0[0x28];
    s32 w28;
    E020E62F8 *p2c;
    u8 b30;
    u8 pad31[0xf];
    u8 b40;
} O020E62F8;

extern s32 g_arm9_0218EA0C[];
extern s32 g_arm9_021FA8D0;
extern void sub_020d113c(s32, s32);
extern void sub_0203d3dc(void);

void sub_020d113c(s32 p0, s32);
void func_arm9_020E62F8(void)
{
    s32 i;
    O020E62F8 *o = (O020E62F8 *)sub_0208245c();
    E020E62F8 *e;
    s32 p;

    for (i = 0; i < 9; i++) {
        e = &o->p2c[i];
        if (e->w4 != -1) {
            sub_020d113c(e->wc, e->w4);
            e->w4 = -1;
        }
    }
    sub_0204f99c(o->b30);
    sub_0204f99c(o->b40);
    p = (s32)o->p2c;
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)p);
        o->p2c = 0;
    }
    p = o->w28;
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)p);
        o->w28 = 0;
    }
    func_arm9_0204F208(2);
    func_arm9_0204F208(1);
    func_arm9_0204F208(0);
    func_arm9_0204F208(6);
    sub_0203d3dc();
    g_arm9_021FA8D0 = 0;
}
