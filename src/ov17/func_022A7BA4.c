#include "types.h"
#include "ov17_e.h"

typedef struct {
    u8 pad0[0x24];
    s16 h24;
    u8 pad26[6];
    s32 w2C;
    u8 pad30[0x28];
    s32 w58;
    u8 pad5C[4];
    s32 w60;
    s32 w64;
    s32 w68;
} Obj7BA4;

s32 sub_02082478(s32);
void sub_0202b404(s32);
void sub_0204d044(s32);
void sub_02061d5c(s32);
void sub_0204f99c(s32);
void sub_0204f25c(s32);
void sub_0204f384(s16);
void sub_0202e464(void);
void sub_0203d524(void);
void sub_020823d8(s32);
extern s32 D_022A7E00[];

void func_ov17_022A7BA4(void)
{
    Obj7BA4 *o;
    if (D_022A7E00[2] == 0) {
        return;
    }
    o = (Obj7BA4 *)sub_02082478(D_022A7E00[2]);
    if (o->w58 != 0) {
        sub_0202b404(o->w58);
    }
    sub_0204d044(o->w60);
    sub_02061d5c(o->w64);
    sub_02061d5c(o->w68);
    sub_0204f99c(o->w2C);
    sub_0204f25c(0);
    sub_0204f384(o->h24);
    sub_0202e464();
    sub_0203d524();
    sub_020823d8((s32)o);
    D_022A7E00[2] = 0;
}

