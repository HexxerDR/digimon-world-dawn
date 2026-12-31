#include "types.h"

extern u8 *func_arm9_0202E58C(void);
extern s32 sub_020cd5f4(void);
extern s32 *func_arm9_02032AE4(s32);

s32 func_arm9_0202E610(s32 a, s32 key, u32 mask)
{
    u8 *tbl;
    s32 i;
    s32 n;
    s32 cnt;
    tbl = func_arm9_0202E58C();
    n = sub_020cd5f4();
    i = 0;
    cnt = 0;
    if (n > 0) {
        do {
            s32 *o = func_arm9_02032AE4(((s32 *)tbl)[i + 0x14]);
            if (*o != key) {
                cnt++;
                o[0x47] |= mask;
            }
            i++;
        } while (i < n);
    }
    return cnt;
}
