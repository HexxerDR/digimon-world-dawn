#include "types.h"

extern u8 g_02135A50[];
extern u8 g_02296E18[];

void func_020CC61C(u8 *p);
void func_0204BECC(s32 a);
s32 func_02287BA8(u8 *p);
void func_0228BA68(void);
s32 func_02288448(u8 *p);
void func_0201A0E8(void *a, void *b, s32 n);
s32 func_02285748(void *p);
void func_02031DCC(void *a, s32 b, void *c);
s32 func_02285148(void *a, void *b);
void func_022852FC(void *a, void *b, u16 c);
void func_02284288(void *a, void *b);
s32 func_02289318(u8 *p);
s32 func_022898B4(u8 *p);
s32 func_0228A078(u8 *p);
void func_0228BB30(u8 *p);
s32 func_0228AE7C(u8 *p);
s32 func_0228AA34(u8 *p);
s32 func_0228BC44(u8 *p);
s32 func_02288E80(u8 *p);

void func_ov08_02287698(u8 *p)
{
    s32 tmp;
    s32 ret;
    s32 idx;
    u8 st;
    u8 *e;

    func_020CC61C(p);
    st = p[0xd6];
    if (st == 0) {
        p[0xd7] = 0;
        p[0xd6] = 1;
        func_0204BECC(0x1f);
        return;
    }
    if (st == 1) {
        ret = func_02287BA8(p);
        if (ret == 0xff) {
            p[0xd8] = 2;
            p[0xd6] = 0;
            p[0xd7] = 0;
            func_0228BA68();
            return;
        }
        if (ret == 1) {
            p[0xd8] = 2;
            p[0xd6] = 0;
            p[0xd7] = 0;
            p[0xe3] = 1;
            return;
        }
        if (ret == 2) {
            p[0xd6] = 0x32;
            p[0xd7] = 0;
            return;
        }
        if (ret != 3) {
            return;
        }
        *(s32 *)(p + 0x7c) = -1;
        *(s32 *)(p + 0x80) = -1;
        p[0xd6] = 0xa;
        p[0xd7] = 0;
        p[0xe4] = 0;
        return;
    }
    if (st == 0xa) {
        ret = func_02288448(p);
        if (ret == 0xff) {
            p[0xd6] = 1;
            p[0xd7] = 0;
            return;
        }
        if (ret == 1) {
            p[0xd6] = 0x1e;
            p[0xd7] = 0;
            return;
        }
        if (ret == 2) {
            p[0xd6] = 0x28;
            p[0xd7] = 0;
            return;
        }
        if (ret != 3) {
            return;
        }
        p[0xd6] = 0x29;
        p[0xd7] = 0;
        idx = *(s32 *)(p + 0x7c);
        e = g_02135A50 + idx * 0x164;
        func_0201A0E8(g_02296E18, e, 0x164);
        e = g_02135A50 + *(s32 *)(p + 0x7c) * 0x164;
        ret = func_02285748(e);
        func_02031DCC(g_02296E18, ret, &tmp);
        return;
    }
    if (st == 0x1e) {
        ret = func_02288E80(p);
        if (ret == 0xff) {
            p[0xd6] = 0xa;
            p[0xd7] = 0;
            return;
        }
        if (ret != 1) {
            return;
        }
        p[0xd6] = 0x1f;
        p[0xd7] = 0;
        p[0xe6] = 0;
        func_0201A0E8(g_02296E18, g_02135A50 + 0x164 * *(s32 *)(p + 0x7c), 0x164);
        e = g_02135A50 + *(s32 *)(p + 0x80) * 0x164;
        ret = func_02285148(g_02296E18, e);
        if (ret != -1) {
            e = g_02135A50 + *(s32 *)(p + 0x80) * 0x164;
            func_022852FC(g_02296E18, e, (u16)ret);
            p[0xe6] = 1;
            return;
        }
        e = g_02135A50 + *(s32 *)(p + 0x80) * 0x164;
        func_02284288(g_02296E18, e);
        p[0xe6] = 0;
        return;
    }
    if (st == 0x1f) {
        ret = func_02289318(p);
        if (ret == 0xff) {
            p[0xd6] = 0x1e;
            p[0xd7] = 0;
            return;
        }
        if (ret != 1) {
            return;
        }
        p[0xd6] = 0x20;
        p[0xd7] = 0;
        return;
    }
    if (st == 0x20) {
        p[0xd6] = 0x21;
        return;
    }
    if (st == 0x21) {
        ret = func_022898B4(p);
        if (ret == 0) {
            return;
        }
        if (p[0xe6] == 0) {
            p[0xd6] = 1;
            p[0xd7] = 0;
            return;
        }
        p[0xd6] = 0x3c;
        p[0xd7] = 0;
        return;
    }
    if (st == 0x28) {
        ret = func_0228A078(p);
        if (ret == 0xff) {
            p[0xd6] = 0xa;
            p[0xd7] = 0;
            return;
        }
        if (ret != 1) {
            return;
        }
        p[0xd6] = 0x29;
        p[0xd7] = 0;
        func_0228BB30(p);
        return;
    }
    if (st == 0x29) {
        ret = func_02289318(p);
        if (ret == 0xff) {
            if (p[0xe4] & 2) {
                p[0xd6] = 0x28;
            } else {
                p[0xd6] = 0xa;
            }
            p[0xd7] = 0;
            return;
        }
        if (ret != 1) {
            return;
        }
        p[0xd6] = 0x2a;
        p[0xd7] = 0;
        return;
    }
    if (st == 0x2a) {
        if (func_0228AE7C(p) == 0) {
            return;
        }
        p[0xd6] = 0x3c;
        p[0xd7] = 0;
        return;
    }
    if (st == 0x32) {
        ret = func_0228AA34(p);
        if (ret == 0xff) {
            p[0xd6] = 1;
            p[0xd7] = 0;
            return;
        }
        if (ret != 1) {
            return;
        }
        p[0xd8] = 2;
        p[0xd6] = 0;
        p[0xd7] = 0;
        p[0xe3] = 2;
        return;
    }
    if (st == 0x3c) {
        p[0xe7] = 0;
        p[0xd6] = 0x3d;
        return;
    }
    if (st == 0x3d) {
        if (func_0228BC44(p) != 1) {
            return;
        }
        p[0xd6] = 1;
        p[0xd7] = 0;
        return;
    }
}
