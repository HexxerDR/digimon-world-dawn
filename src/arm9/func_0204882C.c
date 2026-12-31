#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[0x1c];
    s32 state;
    s32 wait;
    u8 pad1[0x44];
    u8 id;
    u8 pad2[3];
    s16 h6c;
    u16 h6e;
    s16 h70;
    s16 h72;
    s32 hnd;
} O0204882C;

extern O0204882C *sub_0208245c(void);
extern s32 sub_0204cdb4(s32, s32, u16, s16, s16);
extern s32 sub_0204cf8c(s32);
extern void sub_0204b99c(u8, u16);
extern void sub_0203ebc4(u8);
extern void sub_020823d8(void *);

void func_arm9_0204882C(void)
{
    O0204882C *o;

    o = sub_0208245c();
    if (o->wait != 0) {
        o->wait = o->wait - 1;
        return;
    }
    switch (o->state) {
    case 500:
        o->hnd = sub_0204cdb4(o->h70 << 4, o->h72 << 4, 0, 1, 1);
        o->state = 0x4b0;
        return;
    case 600:
        o->hnd = sub_0204cdb4(o->h70 << 4, o->h72 << 4, 0x7fff, 1, 1);
        o->state = 0x4b0;
        return;
    case 700:
        o->hnd = sub_0204cdb4(o->h70 << 4, o->h72 << 4, 0x7fff, 0, 1);
        o->state = 0x4b0;
        return;
    case 800:
        o->hnd = sub_0204cdb4(o->h70 << 4, o->h72 << 4, 0x7fff, 0, 8);
        o->state = 0x4b0;
        return;
    case 0x4b0:
        if (sub_0204cf8c(o->hnd) != 1) {
            o->state = 0x2710;
        }
        return;
    case 0x514:
        o->state = 0x2710;
        return;
    case 0x2710:
        sub_0204b99c(o->h6c & 0xff, o->h6e);
        sub_0203ebc4(o->id);
        sub_020823d8(o);
        return;
    }
}
