#include "types.h"
#include "arm9_d.h"
#include "nitro_hwreg.h"

typedef struct {
    u8 pad0[0x1c];
    s32 state;
    s32 wait;
    u8 pad1[0x44];
    s16 id;
} O020495D8;

extern O020495D8 *sub_0208245c(void);
extern void sub_0202e110(s32, s32, s32);
extern void sub_0202e1bc(s32, s32, s32);
extern void sub_0207ac0c(void);
extern void sub_0207ac30(void);
extern void sub_02060524(void);
extern void sub_021fee9c(void);
extern void sub_02200c94(void);
extern void sub_0203e534(void);
extern void sub_020c9fc0(s32);
extern s32 sub_020ca004(void);
extern void sub_0203e8ec(s32, s16);
extern void sub_0203e50c(void);
extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern void sub_0203e548(void);
extern void sub_020823d8(void *);

void func_arm9_020495D8(void)
{
    O020495D8 *o;
    s32 r;

    o = sub_0208245c();
    if (o->wait > 0) {
        o->wait = o->wait - 1;
        return;
    }
    switch (o->state) {
    case 0:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        o->wait = 0x20;
        o->state = o->state + 1;
        return;
    case 1:
        o->state = o->state + 1;
        return;
    case 2:
        sub_0207ac0c();
        sub_0207ac30();
        sub_02060524();
        sub_021fee9c();
        sub_02200c94();
        o->state = o->state + 1;
        return;
    case 3:
        sub_0203e534();
        sub_020c9fc0(o->id);
        o->state = 0x12c;
        return;
    case 0x12c:
        r = sub_020ca004();
        if (r == -1) {
            return;
        }
        sub_0203e8ec(0xffff8024, r);
        o->state = 0x2710;
        return;
    case 0x2710:
        sub_0203e50c();
        o->state = o->state + 1;
        return;
    case 0x2711:
        reg_GX_POWCNT |= 0x8000;
        sub_0202de40();
        sub_0202de5c();
        o->state = o->state + 1;
        return;
    case 0x2712:
        sub_0203e548();
        sub_0203e8ec(0xffff8012, 1);
        sub_020823d8(o);
        return;
    }
}
