#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad[0x20];
    s32 state;
    s32 w24;
    s32 w28;
} Obj020E8CD4;

extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
extern Obj020E8CD4 *sub_0208245c(void);
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern void sub_020ce5bc(s32);
extern void sub_0202a610(s32);
extern void sub_022a4ca0(s32);
extern s32 sub_022a4d28(void);
extern s32 sub_022a527c(void);
extern s32 sub_022a52d4(void);
extern s32 sub_022a67ec(void);
extern s32 sub_022a6844(void);
extern void sub_020e8ebc(void);
extern void sub_02033994(s32);
extern void func_arm9_020823D8(u8 *);

void func_arm9_020E8CD4(void)
{
    Obj020E8CD4 *o = sub_0208245c();
    s32 r;

    switch (o->state) {
    case 0:
        if (o->w24 == 1) {
            r = sub_020c6d68(g_arm9_0218EA0C[0], 0x37a0, 4);
            if (r != 0) {
                sub_020807b4();
            }
            if (sub_0202a5f4() != 0) {
                u32 v = sub_020807f4();
                if (v <= g_arm9_0218EA10[0]) {
                    v = g_arm9_0218EA10[0];
                }
                g_arm9_0218EA10[0] = v;
            }
            o->w28 = r;
        } else {
            o->w28 = 0;
        }
        sub_020ce5bc(o->w28);
        if (o->w24 == 0) {
            o->state = 4000;
            return;
        }
        sub_0202a610(0xc);
        sub_0202a610(3);
        o->state = 1000;
        return;
    case 1000:
        sub_022a4ca0(o->w28);
        o->state = 1010;
        return;
    case 1010:
        r = sub_022a4d28();
        if (r < 0) {
            return;
        }
        if (r == 0) {
            o->state = 1000;
            return;
        }
        o->state = 2000;
        return;
    case 2000:
        sub_022a527c();
        o->state = 2010;
        return;
    case 2010:
        r = sub_022a52d4();
        if (r < 0) {
            return;
        }
        if (r == 0) {
            o->state = 1000;
            return;
        }
        o->state = 3000;
        return;
    case 3000:
        sub_022a67ec();
        o->state = 3010;
        return;
    case 3010:
        r = sub_022a6844();
        if (r < 0) {
            return;
        }
        if (r == 0) {
            o->state = 2000;
            return;
        }
        o->state = 4000;
        return;
    case 4000:
        sub_020e8ebc();
        sub_02033994(1);
        func_arm9_020823D8((u8 *)sub_0208245c());
        return;
    }
}
