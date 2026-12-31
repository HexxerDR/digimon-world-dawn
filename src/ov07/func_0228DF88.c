#include "types.h"

void func_0204FE74(u8, s32, s32, s32, s32, s32);
void func_0204FF40(u8);
void func_02051BC4(void *);
void sub_0201A154(void *, s32, s32);
s32 sub_0228D398(u8 *, s32);
s32 sub_0228D440(u8 *, s32);
void func_020529AC(void);
void func_020529C4(void);
void sub_0205297C(void);
void sub_02052994(void);
u16 *sub_0228E438(u8 *, s32);
s32 sub_0203DB14(u16 *);
s32 sub_0204A05C(s32);
void sub_02051330(u8 *);
void sub_02052A0C(u8 *, u16 *, s32, u16);
void sub_020525B0(u8 *, s32, s32, u8);
void sub_0207C2BC(s32, s32);
void sub_0207C250(s32, s32);

void func_ov07_0228DF88(u8 *obj)
{
    u8 *s;
    u8 *e;
    u8 *sb;
    u8 *b8;
    u16 *t;
    s32 r4;
    s32 n;
    s32 n1;

    func_0204FE74(*(u8 *)(obj + 0x55), 1, 7, 0xd, 8, 0);
    func_0204FF40(*(u8 *)(obj + 0x55));

    s = *(u8 **)(obj + 0x1c);
    if (*(s16 *)(s + 0x896) != 0 && *(s16 *)(s + 0x898) != 0) {
        func_02051BC4(s + 0x884);
        sub_0201A154(*(u8 **)(obj + 0x1c) + 0x884, 0, 0x28);
    }
    s = *(u8 **)(obj + 0x1c);
    if (*(s16 *)(s + 0x8be) != 0 && *(s16 *)(s + 0x8c0) != 0) {
        func_02051BC4(s + 0x8ac);
        sub_0201A154(*(u8 **)(obj + 0x1c) + 0x8ac, 0, 0x28);
    }
    s = *(u8 **)(obj + 0x1c);
    if (*(s16 *)(s + 0x8e6) != 0 && *(s16 *)(s + 0x8e8) != 0) {
        func_02051BC4(s + 0x8d4);
        sub_0201A154(*(u8 **)(obj + 0x1c) + 0x8d4, 0, 0x28);
    }

    /* index 0 */
    r4 = 0;
    sb = *(u8 **)(obj + 0x1c) + 0x884;
    if (sub_0228D398(obj, 0) || sub_0228D440(obj, 0)) {
        func_020529AC();
    } else {
        sub_0205297C();
    }
    t = sub_0228E438(obj, 0);
    if (t != 0 && *t != 0xffff) {
        n = sub_0203DB14(t);
        *(u16 *)(sb + 4) = 0;
        *(u16 *)(sb + 0xa) = 0x53;
        *(u16 *)(sb + 0xc) = 2;
        *(u16 *)(sb + 0x12) = 0xd;
        *(u16 *)(sb + 0x14) = n << 1;
        *(s32 *)(sb + 0x1c) = sub_0204A05C(n * 0x340);
        *(s32 *)(sb + 0x20) = sub_0204A05C(n * 0x34);
        *(s32 *)sb = 1;
        sub_02051330(sb);
        sub_02052A0C(sb, t, 0, 0x270f);
        sub_020525B0(sb, 1, 7, *(u8 *)(obj + 0x55));
        r4 += n;
    }
    if (sub_0228D398(obj, 0) || sub_0228D440(obj, 0)) {
        func_020529C4();
    } else {
        sub_02052994();
    }

    /* index 1 */
    s = *(u8 **)(obj + 0x1c);
    b8 = s + 0x8ac;
    if (sub_0228D398(obj, 1) || sub_0228D440(obj, 1)) {
        func_020529AC();
    } else {
        sub_0205297C();
    }
    t = sub_0228E438(obj, 1);
    if (t != 0 && *t != 0xffff) {
        n1 = sub_0203DB14(t);
        *(u16 *)(b8 + 4) = 0;
        *(u16 *)(b8 + 0xa) = r4 * 0x1a + 0x53;
        *(u16 *)(b8 + 0xc) = 2;
        *(u16 *)(b8 + 0x12) = 0xd;
        *(u16 *)(b8 + 0x14) = n1 << 1;
        *(s32 *)(b8 + 0x1c) = sub_0204A05C(n1 * 0x340);
        *(s32 *)(b8 + 0x20) = sub_0204A05C(n1 * 0x34);
        *(s32 *)b8 = 1;
        sub_02051330(b8);
        sub_02052A0C(b8, t, 0, 0x270f);
        sub_020525B0(b8, 1, r4 * 2 + 7, *(u8 *)(obj + 0x55));
        r4 += n1;
    }
    if (sub_0228D398(obj, 1) || sub_0228D440(obj, 1)) {
        func_020529C4();
    } else {
        sub_02052994();
    }

    /* index 2 */
    s = *(u8 **)(obj + 0x1c);
    sb = s + 0x8d4;
    if (sub_0228D398(obj, 2) || sub_0228D440(obj, 2)) {
        func_020529AC();
    } else {
        sub_0205297C();
    }
    t = sub_0228E438(obj, 2);
    if (t != 0 && *t != 0xffff) {
        n = sub_0203DB14(t);
        *(u16 *)(sb + 4) = 0;
        *(u16 *)(sb + 0xa) = r4 * 0x1a + 0x53;
        *(u16 *)(sb + 0xc) = 2;
        *(u16 *)(sb + 0x12) = 0xd;
        *(u16 *)(sb + 0x14) = n1 << 1;
        *(s32 *)(sb + 0x1c) = sub_0204A05C(n * 0x340);
        *(s32 *)(sb + 0x20) = sub_0204A05C(n * 0x34);
        *(s32 *)sb = 1;
        sub_02051330(sb);
        sub_02052A0C(sb, t, 0, 0x270f);
        sub_020525B0(sb, 1, r4 * 2 + 7, *(u8 *)(obj + 0x55));
    }
    if (sub_0228D398(obj, 2) || sub_0228D440(obj, 2)) {
        func_020529C4();
    } else {
        sub_02052994();
    }

    sub_0207C2BC(*(s32 *)(*(u8 **)(obj + 0x1c) + 0x13c), 0x10);
    sub_0207C2BC(*(s32 *)(*(u8 **)(obj + 0x1c) + 0x140), 0x10);
    sub_0207C250(*(s32 *)(*(u8 **)(obj + 0x1c) + 0x144), 0x10);
}
