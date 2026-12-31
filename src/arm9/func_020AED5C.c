#include "types.h"

s32 sub_020b0a28(s32);
s32 *sub_020b09b8(s32, s32);
s32 sub_020af9f8(u8 *, s32);
void sub_02019ad4(void *, void *, s32, s32);
extern u8 g_arm9_0212B250[];
extern u8 g_arm9_0212B22C[];

s32 func_arm9_020AED5C(u8 *obj, u8 *p, s32 len)
{
    s32 n;
    s32 i;
    s32 *e;
    s32 k;
    u8 c;

    n = sub_020b0a28(*(s32 *)(obj + 8));
    for (i = 0; i < n; i++) {
        e = sub_020b09b8(*(s32 *)(obj + 8), i);
        switch (e[1]) {
        case 1:
            p += 1;
            len -= 1;
            break;
        case 2:
            p += 2;
            len -= 2;
            break;
        case 0:
            if (len < 1) {
                return 0;
            }
            c = *p++;
            len--;
            if (c == 0xff) {
                k = sub_020af9f8(p, len);
                if (k == -1) {
                    return 0;
                }
                p += k;
                len -= k;
            }
            break;
        default:
            sub_02019ad4(g_arm9_0212B250, g_arm9_0212B22C, 0, 0x317);
            return 0;
        }
        if (len < 0) {
            return 0;
        }
    }
    return 1;
}
