#include "types.h"
#include "arm9_aa.h"

extern s16 g_arm9_02100B08[];
extern s16 g_arm9_02100D08[];

s32 func_arm9_0207EA3C(s32 a, s32 b)
{
    s32 i;

    if (a >= 0) {
        if (b >= 0) {
            for (i = 0; i <= 0x40; i++) {
                if (b >= g_arm9_02100B08[i] && a <= g_arm9_02100D08[i]) {
                    return (s16)i;
                }
            }
        } else if (b < 0) {
            for (i = 0x40; i <= 0x80; i++) {
                if (b >= g_arm9_02100B08[i] && a >= g_arm9_02100D08[i]) {
                    return (s16)i;
                }
            }
        }
    } else if (a < 0) {
        if (b <= 0) {
            for (i = 0x80; i <= 0xc0; i++) {
                if (b <= g_arm9_02100B08[i] && a >= g_arm9_02100D08[i]) {
                    return (s16)i;
                }
            }
        } else if (b >= 0) {
            for (i = 0xc0; i < 0x100; i++) {
                if (b <= g_arm9_02100B08[i] && a <= g_arm9_02100D08[i]) {
                    return (s16)i;
                }
            }
            if (b <= g_arm9_02100B08[0] && a <= g_arm9_02100D08[0]) {
                return (s16)i;
            }
        }
    }
    return 0;
}
