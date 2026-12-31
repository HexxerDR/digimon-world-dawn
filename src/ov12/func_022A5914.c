#include "types.h"
#include "ov12_n.h"

extern void sub_020E92E4(void);
extern void sub_02286090(void);
extern void sub_0202CB34(void);
extern void sub_022A6D28(s32 *);
extern void sub_0205B380(void);
extern void sub_0207AC0C(void);
extern void sub_0207AC30(void);
extern void sub_02061C68(void);
extern void sub_02061C88(void);
extern void sub_020604E8(void);
extern void sub_02060524(void);
extern void sub_0207F990(s32);
extern void sub_0204D444(s32);
extern void sub_0204D430(s32);
extern void func_ov12_022A6A4C(void);
extern void sub_022A6A9C(void);

void func_ov12_022A5914(s32 *p) {
    sub_020E92E4();
    sub_02286090();
    sub_0202CB34();
    sub_022A6D28(p);
    sub_0205B380();
    sub_0207AC0C();
    sub_0207AC30();
    sub_02061C68();
    sub_02061C88();
    sub_020604E8();
    sub_02060524();
    sub_0207F990(p[0x1C / 4]);
    sub_0207F990(p[0x1C / 4] + 0x18);
    sub_0207F990(p[0x1C / 4] + 0x30);
    sub_0204D444(p[0x74 / 4]);
    sub_0204D444(p[0x78 / 4]);
    sub_0204D430(p[0x7C / 4]);
    sub_0204D430(p[0x80 / 4]);
    func_ov12_022A6A4C();
    sub_022A6A9C();
}
