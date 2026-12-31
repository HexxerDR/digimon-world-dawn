#include "types.h"
#include "ov07_oc.h"

void sub_02285c0c(void);
void sub_0228554c(void *);
void sub_02285adc(void);
void sub_02068770(void);
void sub_020687a0(void);
void func_021FAC14(void);

void func_ov07_02283DE0(u8 *p) {
    u8 *q = *(u8 **)(p + 0x94);
    if (*(s16 *)(q + 0x76) != 0 && *(s16 *)(q + 0x78) != 0) {
        func_02051BC4(q + 100);
        func_0201A154(*(u8 **)(p + 0x94) + 100, 0, 0x28);
    }
    sub_02285c0c();
    sub_0207ac0c();
    sub_0207ac30();
    sub_0228554c(p);
    sub_02285adc();
    if (p[0x84] != 0xff) {
        func_0204F99C(p[0x84]);
        p[0x84] = 0xff;
    }
    if (p[0x85] != 0xff) {
        func_0204F99C(p[0x85]);
        p[0x85] = 0xff;
    }
    if (p[0x86] != 0xff) {
        func_0204F99C(p[0x86]);
        p[0x86] = 0xff;
    }
    if (p[0x87] != 0xff) {
        func_0204F99C(p[0x87]);
        p[0x87] = 0xff;
    }
    if (p[0x88] != 0xff) {
        func_0204F99C(p[0x88]);
        p[0x88] = 0xff;
    }
    sub_02068770();
    sub_020687a0();
    func_021FAC14();
}
