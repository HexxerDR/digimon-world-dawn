#include "types.h"

typedef struct S20ADCCC {
    u8 pad00[0x7c];
    u8 *p7c;
    s32 f80;
    u8 pad84[0x4b0 - 0x84];
    s32 f4b0;
} S20ADCCC;

s32 sub_020ae390(S20ADCCC *, u8 *, s32);
s32 sub_020adea8(S20ADCCC *, u8 *, s32);
s32 sub_020adfa0(S20ADCCC *, u8 *, s32);
s32 sub_020ae030(S20ADCCC *, u8 *, s32);
s32 sub_020ae1c0(S20ADCCC *, u8 *, s32);
s32 sub_020b15e0(s32, s32, s32, s32);
void sub_020af804(S20ADCCC *);
s32 sub_0201a108(u8 *, u8 *, s32);
void sub_02019ad4(void *, void *, s32, s32);
extern u8 g_arm9_0212B214[];
extern u8 g_arm9_0212B22C[];

s32 func_arm9_020ADCCC(S20ADCCC *s)
{
    s32 ret;
    u16 len;

    ret = 0;
    while (s->f80 >= 3) {
        __memcpy(&len, s->p7c, 2);
        len = (u16)(((len >> 8) & 0xff) | ((len << 8) & 0xff00));
        if (len > 0x1000) {
            ret = 4;
            break;
        }
        if (s->f80 < len) {
            return 0;
        }
        switch ((s8)s->p7c[2]) {
        case 1:
            ret = sub_020ae390(s, s->p7c + 3, len - 3);
            break;
        case 2:
            ret = sub_020adea8(s, s->p7c + 3, len - 3);
            break;
        case 3:
            if (sub_020b15e0(s->f4b0, (s32)s->p7c, len, 0) <= 0) {
                return 3;
            }
            break;
        case 4:
            ret = sub_020adfa0(s, s->p7c + 3, len - 3);
            break;
        case 5:
            ret = sub_020ae030(s, s->p7c + 3, len - 3);
            break;
        case 6:
            ret = sub_020ae1c0(s, s->p7c + 3, len - 3);
            break;
        default:
            break;
        }
        s->f80 = s->f80 - len;
        if (s->f80 < 0) {
            sub_02019ad4(g_arm9_0212B214, g_arm9_0212B22C, 0, 0x5b4);
        }
        if (s->f80 != 0 && s->p7c != 0) {
            sub_0201a108(s->p7c, s->p7c + len, s->f80);
        }
        if (ret != 0) {
            break;
        }
    }
    if (ret != 0) {
        sub_020af804(s);
    }
    return ret;
}






