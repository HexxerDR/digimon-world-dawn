#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x50]; s32 a50[1]; } List022877F8;
extern s32 sub_020cd5dc(void);
extern s32 sub_02032ae4(s32);
extern u32 sub_02030c20(s32);
extern s32 sub_02082090(u16);

s32 func_ov06_022877F8(void)
{
    s32 picks[8];
    s32 i;
    s32 n;
    List022877F8 *l;
    s32 cnt;
    l = (List022877F8 *)sub_020cd158();
    n = sub_020cd5dc();
    i = 0;
    cnt = 0;
    for (; i < n; i++) {
        if (l->a50[i] == 0) {
            break;
        }
        if ((sub_02030c20(sub_02032ae4(l->a50[i])) & 0x14) == 0) {
            picks[cnt] = l->a50[i];
            cnt++;
        }
    }
    if (cnt <= 0) {
        return 0;
    }
    return picks[sub_02082090(cnt * 100) / 100];
}
