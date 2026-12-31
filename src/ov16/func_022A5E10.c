#include "types.h"
#include "ov16_g.h"

extern s32 D_022A5F60[];

void *sub_02082478(s32);
void func_ov16_022A5DE4(void *);
void func_ov16_022A5A68(void *);
void sub_0203d524(void);
void sub_0204f208(s32);
void sub_0202de40(void);
void sub_0202de5c(void);
void sub_020823d8(void *);

void func_ov16_022A5E10(void)
{
    void *p;

    if (D_022A5F60[0] == 0) {
        return;
    }
    p = sub_02082478(D_022A5F60[0]);
    func_ov16_022A5DE4(p);
    func_ov16_022A5A68(p);
    sub_0203d524();
    sub_0204f208(2);
    sub_0204f208(1);
    sub_0204f208(4);
    sub_0204f208(5);
    sub_0204f208(2);
    sub_0204f208(1);
    sub_0204f208(4);
    sub_0204f208(5);
    sub_0202de40();
    sub_0202de5c();
    sub_020823d8(p);
    D_022A5F60[0] = 0;
}
