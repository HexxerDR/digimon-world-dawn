#include "types.h"
#include "arm9_bb.h"

extern void sub_0205d494(void);
extern void sub_0205d544(void);
extern void sub_02051bc4(u8 *);
extern void sub_0201A154(u8 *, s32, s32);
extern void sub_0205d2f0(void);
extern void sub_0205db58(u8 *);
extern void sub_0207ac0c(void);
extern void sub_0207ac30(void);
extern void func_021FD070(s32);
extern void func_021FD194(void);
extern void sub_0205ccc8(u8 *);
extern void sub_0205d1c0(void);
extern void sub_0204f99c(s32);
extern void sub_02068770(void);
extern void func_arm9_020687A0(void);
extern void sub_0203d3dc(void);

typedef struct {
    u8 pad0[0x12];
    s16 h12;
    s16 h14;
    u8 pad16[0x24];
    s16 h3a;
    s16 h3c;
} Q5B398;

void func_arm9_0205B398(u8 *p)
{
    sub_0205d494();
    sub_0205d544();
    if (((Q5B398 *)*(u8 **)(p + 0x58))->h12 != 0 && ((Q5B398 *)*(u8 **)(p + 0x58))->h14 != 0) {
        sub_02051bc4(*(u8 **)(p + 0x58));
        sub_0201A154(*(u8 **)(p + 0x58), 0, 0x28);
    }
    {
        u8 *q = *(u8 **)(p + 0x58);
        if (*(s16 *)(q + 0x3a) != 0 && *(s16 *)(q + 0x3c) != 0) {
            sub_02051bc4(q + 0x28);
            sub_0201A154(*(u8 **)(p + 0x58) + 0x28, 0, 0x28);
        }
    }
    sub_0205d2f0();
    sub_0205db58(p);
    sub_0207ac0c();
    sub_0207ac30();
    func_021FD070(0);
    func_021FD070(0x40);
    func_021FD194();
    sub_0205ccc8(p);
    sub_0205d1c0();
    if (p[0x38] != 0xff) { sub_0204f99c(p[0x38]); p[0x38] = 0xff; }
    if (p[0x39] != 0xff) { sub_0204f99c(p[0x39]); p[0x39] = 0xff; }
    if (p[0x3a] != 0xff) { sub_0204f99c(p[0x3a]); p[0x3a] = 0xff; }
    if (p[0x3b] != 0xff) { sub_0204f99c(p[0x3b]); p[0x3b] = 0xff; }
    if (p[0x3c] != 0xff) { sub_0204f99c(p[0x3c]); p[0x3c] = 0xff; }
    if (p[0x3d] != 0xff) { sub_0204f99c(p[0x3d]); p[0x3d] = 0xff; }
    if (p[0x3e] != 0xff) { sub_0204f99c(p[0x3e]); p[0x3e] = 0xff; }
    if (p[0x3f] != 0xff) { sub_0204f99c(p[0x3f]); p[0x3f] = 0xff; }
    if (p[0x40] != 0xff) { sub_0204f99c(p[0x40]); p[0x40] = 0xff; }
    if (p[0x41] != 0xff) { sub_0204f99c(p[0x41]); p[0x41] = 0xff; }
    sub_02068770();
    func_arm9_020687A0();
    sub_0203d3dc();
}
