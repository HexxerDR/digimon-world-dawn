#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[0x1c];
    s32 state;
} Obj020E0B98;

extern Obj020E0B98 *sub_0208245c(void);
extern void sub_02033cac(void);
extern void sub_0204becc(s32);
extern void sub_020e0e30(s32);
extern s32 sub_020e0e80(void);
extern s32 sub_020d9a54(void);
extern void sub_0224d938(void);
extern s32 sub_0224db78(void);
extern void sub_0202e110(u16, s32, s32);
extern void sub_0202e1bc(u16, s32, s32);
extern void sub_0204bfa4(s32);
extern s32 sub_0204cf78(s32);
extern s32 sub_0204cf8c(s32);
extern void sub_0204c19c(void);
extern void sub_0204c1b4(void);
extern void sub_02054854(u8);
extern void sub_0205488c(u8);
extern void sub_020548ac(u8);
extern void sub_02227e30(s32);
extern s32 sub_02053dac(void);
extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern u8 *sub_02228c70(void);
extern void sub_0203e8ec(s32, s16);
extern void sub_020823d8(void *);

void func_arm9_020E0B98(void)
{
    Obj020E0B98 *o;
    s32 r;
    u8 *q;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        sub_02033cac();
        o->state = 100;
        break;
    case 100:
        sub_0204becc(0x1c);
        sub_020e0e30(0);
        o->state = 101;
        break;
    case 101:
        if (sub_020e0e80() != 0) {
            if (sub_020d9a54() == 1) {
                o->state = 500;
            } else {
                o->state = 200;
            }
        }
        break;
    case 200:
        sub_0204becc(0x1c);
        sub_0224d938();
        o->state = 201;
        break;
    case 201:
        r = sub_0224db78();
        if (r != 0) {
            if (r == 1) {
                o->state = 300;
            } else {
                o->state = 500;
            }
        }
        break;
    case 300:
        sub_0202e110(0x7fff, 0, 4);
        sub_0202e1bc(0x7fff, 0, 4);
        sub_0204bfa4(0x23);
        o->state = 301;
        break;
    case 301:
        if (sub_0204cf78(-1) == 1) return;
        if (sub_0204cf8c(-1) == 1) return;
        sub_0204c19c();
        sub_0204c1b4();
        o->state = 302;
        break;
    case 302:
        sub_02054854(0x4e);
        sub_0205488c(0x40);
        sub_020548ac(0x15);
        sub_02227e30(0);
        o->state = 303;
        break;
    case 303:
        r = sub_02053dac();
        if (r != 0) {
            sub_0202de40();
            sub_0202de5c();
            if (r == 1) {
                q = sub_02228c70();
                if (q[0x74c1] == 1) {
                    o->state = 200;
                } else {
                    sub_0203e8ec(-0x7fe5, q[0x703d]);
                    o->state = 500;
                }
            } else {
                o->state = 500;
            }
        }
        break;
    case 500:
        sub_020823d8(sub_0208245c());
        break;
    }
}
