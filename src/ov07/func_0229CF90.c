#include "types.h"

extern u8 g_022A4830[];
extern s16 g_02100B08[];
extern const s16 g_02100D08[];

u8 *sub_02082478(s32);
s32 func_020824B8(s32);
void sub_0208118C(void);
void sub_0208119C(void);
void sub_0207C284(s32, s32);
u8 *sub_0207C2F4(s32);
void sub_0207C034(s32, s16, s16);
void func_020673DC(u16, s32, s32, s32, s32, s32);
void sub_0202B7FC(s16, s32);
void sub_0204BFA4(s32);
void sub_0207D320(s32, u16);
u32 sub_02080ABC(void);
u32 sub_0208113C(void);
s32 sub_0202B828(s32);
s32 sub_020801A8(s32, s32, s32, s32);
void func_0229CF24(u8 *);

struct Ov07Obj {
    u8 pad[0x50];
    s16 cnt[5];
    u8 a;
    u8 b;
    s16 state;
};

void func_ov07_0229CF90(s32 m, s32 a1, struct Ov07Obj *o)
{
    s32 v;
    s32 redraw;
    u8 *q;
    s16 idx;
    u8 *p;
    u16 top;

    q = sub_02082478(*(s32 *)g_022A4830);
    v = func_020824B8((s32)o);
    redraw = 0;
    sub_0208118C();
    sub_0208119C();

    switch (o->state) {
    case 0:
        o->a = 0x22;
        o->b = 0xff;
        o->state = o->state + 1;
        break;
    case 1:
        sub_0207C284(1, 0x10);
        sub_0207C284(2, 0x10);
        sub_0207C284(3, 0x10);
        sub_0207C284(4, 0x10);
        sub_0207C284(5, 0x10);
        if ((s16)(o->a + 4) < 0xff) {
            o->a += 4;
        } else {
            o->a = 0xff;
            o->state = o->state + 1;
        }
        o->b -= 4;
        if (o->b <= 0x22) {
            o->b = 0x22;
        }
        idx = o->a - 0x40;
        if (idx < 0) {
            idx += 0xff;
        }
        idx %= 256;
        p = sub_0207C2F4(1);
        *(s16 *)(p + 2) = o->b * g_02100B08[idx] / 256 + 0xc4;
        *(s16 *)(p + 6) = o->b * g_02100D08[idx] / 256 + 0x3c;
        idx += 0x33;
        if (idx < 0) {
            idx += 0xff;
        }
        idx %= 256;
        p = sub_0207C2F4(2);
        *(s16 *)(p + 2) = o->b * g_02100B08[idx] / 256 + 0xc4;
        *(s16 *)(p + 6) = o->b * g_02100D08[idx] / 256 + 0x3c;
        idx += 0x33;
        if (idx < 0) {
            idx += 0xff;
        }
        idx %= 256;
        p = sub_0207C2F4(3);
        *(s16 *)(p + 2) = o->b * g_02100B08[idx] / 256 + 0xc4;
        *(s16 *)(p + 6) = o->b * g_02100D08[idx] / 256 + 0x3c;
        idx += 0x33;
        if (idx < 0) {
            idx += 0xff;
        }
        idx %= 256;
        p = sub_0207C2F4(4);
        *(s16 *)(p + 2) = o->b * g_02100B08[idx] / 256 + 0xc4;
        *(s16 *)(p + 6) = o->b * g_02100D08[idx] / 256 + 0x3c;
        idx += 0x33;
        if (idx < 0) {
            idx += 0xff;
        }
        idx %= 256;
        p = sub_0207C2F4(5);
        *(s16 *)(p + 2) = o->b * g_02100B08[idx] / 256 + 0xc4;
        *(s16 *)(p + 6) = o->b * g_02100D08[idx] / 256 + 0x3c;
        break;
    case 2:
        switch (*(s16 *)(q + 0x4c)) {
        case 0:
            sub_0207C034(1, 1, -1);
            break;
        case 1:
            sub_0207C034(2, 7, -1);
            break;
        }
        func_020673DC((u16)(*(s16 *)(q + 0x4c) + 6), *(s32 *)(q + 0x54) + 0x28, 2, 0, 2, 0);
        sub_0202B7FC(*(s16 *)(q + 0x4c), *(s32 *)(q + 0x48));
        *(s16 *)(q + 0x58) = 0;
        o->state = 0x0a;
        break;
    case 0x14:
        o->a = 0xff;
        o->b = 0x22;
        o->state = o->state + 1;
        break;
    case 0x15:
        o->a -= 8;
        if (o->a <= 0x22) {
            o->a = 0x22;
            o->state = o->state + 1;
        }
        if ((s16)(o->b + 8) >= 0xff) {
            o->b = 0xff;
        } else {
            o->b += 8;
        }
        idx = o->a - 0x40;
        if (idx < 0) {
            idx += 0xff;
        }
        idx %= 256;
        p = sub_0207C2F4(1);
        *(s16 *)(p + 2) = o->b * g_02100B08[idx] / 256 + 0xc4;
        *(s16 *)(p + 6) = o->b * g_02100D08[idx] / 256 + 0x3c;
        idx += 0x33;
        if (idx < 0) {
            idx += 0xff;
        }
        idx %= 256;
        p = sub_0207C2F4(2);
        *(s16 *)(p + 2) = o->b * g_02100B08[idx] / 256 + 0xc4;
        *(s16 *)(p + 6) = o->b * g_02100D08[idx] / 256 + 0x3c;
        idx += 0x33;
        if (idx < 0) {
            idx += 0xff;
        }
        idx %= 256;
        p = sub_0207C2F4(3);
        *(s16 *)(p + 2) = o->b * g_02100B08[idx] / 256 + 0xc4;
        *(s16 *)(p + 6) = o->b * g_02100D08[idx] / 256 + 0x3c;
        idx += 0x33;
        if (idx < 0) {
            idx += 0xff;
        }
        idx %= 256;
        p = sub_0207C2F4(4);
        *(s16 *)(p + 2) = o->b * g_02100B08[idx] / 256 + 0xc4;
        *(s16 *)(p + 6) = o->b * g_02100D08[idx] / 256 + 0x3c;
        idx += 0x33;
        if (idx < 0) {
            idx += 0xff;
        }
        idx %= 256;
        p = sub_0207C2F4(5);
        *(s16 *)(p + 2) = o->b * g_02100B08[idx] / 256 + 0xc4;
        *(s16 *)(p + 6) = o->b * g_02100D08[idx] / 256 + 0x3c;
        break;
    case 0x16:
        func_0229CF24(q);
        break;
    case 0x0a:
        if (*(s16 *)(q + 0x58) == 0) {
            redraw = 1;
            *(s16 *)(q + 0x58) = 1;
        }
        switch (m) {
        case 0:
            if (*(s16 *)(q + 0x4c) != m) {
                sub_0204BFA4(0);
                *(s16 *)(q + 0x4c) = m;
                redraw = 1;
            }
            break;
        case 1:
            if (*(s16 *)(q + 0x4c) != m) {
                sub_0204BFA4(0);
                *(s16 *)(q + 0x4c) = m;
                redraw = 1;
            }
            break;
        case 2:
        case 3:
        case 4:
            return;
        }
        if (redraw == 1) {
            func_020673DC((u16)(*(s16 *)(q + 0x4c) + 6), *(s32 *)(q + 0x54) + 0x28, 2, 0, 2, 0);
            sub_0207C034(1, 0, -1);
            sub_0207C034(2, 6, -1);
            sub_0207C034(3, 0xe, -1);
            sub_0207C034(4, 0xb, -1);
            sub_0207C034(5, 5, -1);
            switch (*(s16 *)(q + 0x4c)) {
            case 0:
                sub_0207C034(1, 1, -1);
                top = o->cnt[0];
                if (o->cnt[1] < top) {
                    o->cnt[1] = o->cnt[1] + 1;
                }
                if (o->cnt[2] < top) {
                    o->cnt[2] = o->cnt[2] + 1;
                }
                if (o->cnt[3] < top) {
                    o->cnt[3] = o->cnt[3] + 1;
                }
                if (o->cnt[4] < top) {
                    o->cnt[4] = o->cnt[4] + 1;
                }
                o->cnt[0] = 0;
                break;
            case 1:
                sub_0207C034(2, 7, -1);
                top = o->cnt[1];
                if (o->cnt[0] < top) {
                    o->cnt[0] = o->cnt[0] + 1;
                }
                if (o->cnt[2] < top) {
                    o->cnt[2] = o->cnt[2] + 1;
                }
                if (o->cnt[3] < top) {
                    o->cnt[3] = o->cnt[3] + 1;
                }
                if (o->cnt[4] < top) {
                    o->cnt[4] = o->cnt[4] + 1;
                }
                o->cnt[1] = 0;
                break;
            }
            sub_0207D320(1, (u16)(o->cnt[0] + 0x40));
            sub_0207D320(2, (u16)(o->cnt[1] + 0x40));
            sub_0207D320(3, (u16)(o->cnt[2] + 0x40));
            sub_0207D320(4, (u16)(o->cnt[3] + 0x40));
            sub_0207D320(5, (u16)(o->cnt[4] + 0x40));
        }
        if (!((sub_02080ABC() & 1) && sub_0208113C() == 0)) {
            if (sub_0202B828(v) == 0 && sub_020801A8(0x38, 0xa8, 0x38, 0x10) == 0) {
                return;
            }
        }
        if (*(u16 *)(q + 0x1c) != 0x0a) {
            return;
        }
        switch (*(s16 *)(q + 0x4c)) {
        case 0:
            sub_0204BFA4(1);
            *(u16 *)(q + 0x1c) = 0x3f2;
            break;
        case 1:
            sub_0204BFA4(1);
            *(u16 *)(q + 0x1c) = 0x7da;
            break;
        }
        break;
    }
}




