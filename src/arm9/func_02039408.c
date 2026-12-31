#include "types.h"
#include "arm9_d.h"

extern void sub_0203aabc(void);
extern void sub_0203ab58(void);
extern void sub_0204f99c(s32 a);
extern void sub_0207ac0c(void);
extern void sub_0207ac30(void);
extern void sub_0202b404(s32);
extern void sub_02039e70(u8 *);
extern void sub_0203a380(u8 *);
extern void sub_02051BC4(u8 *);
extern void sub_0201A154(u8 *, s32, s32);
extern void sub_0203a280(u8 *);
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, void *);
extern void sub_02067c30(void);
extern s32 g_arm9_0218EA0C[];

void func_arm9_02039408(u8 *o)
{
    u8 *t;
    void *v;

    sub_0203aabc();
    sub_0203ab58();
    if (*(u8 *)(o + 0x28) != 0xff) {
        sub_0204f99c(*(u8 *)(o + 0x28));
        *(u8 *)(o + 0x28) = 0xff;
    }
    sub_0207ac0c();
    sub_0207ac30();
    if (*(s32 *)(o + 0x2c) != -1) {
        sub_0202b404(*(s32 *)(o + 0x2c));
        *(s32 *)(o + 0x2c) = -1;
    }
    sub_02039e70(o);
    sub_0203a380(o);
    t = *(u8 **)(o + 0x1c);
    if (*(s16 *)(t + 0x66) != 0 && *(s16 *)(t + 0x68) != 0) {
        sub_02051BC4(t + 0x54);
        sub_0201A154(*(u8 **)(o + 0x1c) + 0x54, 0, 0x28);
    }
    t = *(u8 **)(o + 0x1c);
    if (*(s16 *)(t + 0x8e) != 0 && *(s16 *)(t + 0x90) != 0) {
        sub_02051BC4(t + 0x7c);
        sub_0201A154(*(u8 **)(o + 0x1c) + 0x7c, 0, 0x28);
    }
    t = *(u8 **)(o + 0x1c);
    if (*(s16 *)(t + 0xb6) != 0 && *(s16 *)(t + 0xb8) != 0) {
        sub_02051BC4(t + 0xa4);
        sub_0201A154(*(u8 **)(o + 0x1c) + 0xa4, 0, 0x28);
    }
    t = *(u8 **)(o + 0x1c);
    if (*(s16 *)(t + 0xde) != 0 && *(s16 *)(t + 0xe0) != 0) {
        sub_02051BC4(t + 0xcc);
        sub_0201A154(*(u8 **)(o + 0x1c) + 0xcc, 0, 0x28);
    }
    sub_0203a280(o);
    v = *(void **)(o + 0x1c);
    if (v != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], v);
    v = *(void **)(o + 0x20);
    if (v != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], v);
    sub_02067c30();
}
