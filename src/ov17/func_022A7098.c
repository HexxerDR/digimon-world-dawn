#include "types.h"
#include "ov17_e.h"

s32 sub_020537c8(s32);
s32 sub_02082478(s32);
void sub_0204f99c(void);
void sub_0204f384(s8);
void sub_0204f25c(s32);
void sub_02060524(void);
void sub_020823d8(s32);
void sub_0202ea00(s32);
void sub_020537b4(s32);
extern s32 D_022A7E00[];

void func_ov17_022A7098(void)
{
    s32 r;
    if (sub_020537c8(3) == 0) {
        return;
    }
    r = sub_02082478(D_022A7E00[3]);
    if (*(u8 *)(r + 0x27) != 0xff) {
        sub_0204f99c();
    }
    sub_0204f384(*(s8 *)(r + 0x24));
    sub_0204f25c(0);
    sub_0204f25c(2);
    sub_02060524();
    sub_020823d8(r);
    sub_0202ea00(0xc34);
    sub_020537b4(3);
}

