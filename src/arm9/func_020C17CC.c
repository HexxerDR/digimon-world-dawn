#include "types.h"

char *sub_0201de08(char *, s32);
void sub_02019ad4(void *, void *, s32, s32);
void func_arm9_0201A0E8(s32 a, s32 b, s32 c);
s32 sub_0201fb80(char *);
extern u32 sub_020B14F4(void *);
extern u8 *sub_0208DE2C(void *);
extern u8 g_arm9_0212CD44[];
extern u8 g_arm9_0212CD64[];
extern u16 g_arm9_020EEABC[];

static inline s32 IsDig(s32 c)
{
    return (c < 0 || c >= 0x80) ? 0 : (g_arm9_020EEABC[c] & 8);
}

s32 func_arm9_020C17CC(char *s, u32 *out1, u16 *out2)
{
    char buf[0x100];
    char *p;
    char *q;
    s32 len;
    u32 id;
    u32 num;
    s32 c;
    s32 v;

    if (s == 0 || *s == 0) {
        id = 0;
        num = 0;
    } else {
        p = sub_0201de08(s, 0x3a);
        if (p == 0) {
            num = 0;
        } else {
            if (p == s) {
                s = 0;
                id = (u32)s;
            } else {
                len = p - s;
                if (len >= 0x100) {
                    sub_02019ad4(g_arm9_0212CD44, g_arm9_0212CD64, 0, 0x81);
                }
                func_arm9_0201A0E8((s32)buf, (s32)s, len);
                s = buf;
                buf[len] = 0;
            }
            q = p + 1;
            c = *q;
            if (c != 0) {
                do {
                    if (!IsDig(c)) {
                        return 0;
                    }
                    c = *++q;
                } while (c != 0);
            }
            v = sub_0201fb80(p + 1);
            if (v < 0 || v > 0xffff) {
                return 0;
            }
            num = (u16)v;
        }
        if (s != 0) {
            id = sub_020B14F4(s);
            if (id == (u32)-1) {
                u8 *o = sub_0208DE2C(s);
                if (o == 0) {
                    return 0;
                }
                id = **(u32 **)(*(u8 **)(o + 0xc));
            }
        }
    }
    if (out1 != 0) {
        *out1 = id;
    }
    if (out2 != 0) {
        *out2 = num;
    }
    return 1;
}

