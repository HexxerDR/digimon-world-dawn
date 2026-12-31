#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x50]; s32 a50[1]; } List02287734;
typedef struct { u8 pad0[0x11c]; u32 f11c; u16 f120; } Mon02287734;
extern s32 sub_020cd5f4(void);
extern Mon02287734 *sub_02032ae4(s32);
extern s32 sub_02082090(u16);

s32 func_ov06_02287734(s32 unused, u32 mask)
{
    s32 picks[8];
    List02287734 *l = (List02287734 *)sub_020cd158();
    s32 i;
    s32 n;
    s32 cnt;
    n = sub_020cd5f4();
    i = 0;
    cnt = 0;
    for (; i < n; i++) {
        Mon02287734 *m = sub_02032ae4(l->a50[i]);
        if ((m->f120 & 0x14) == 0 && (m->f11c & mask) != 0 && (m->f11c & 0x1000) == 0) {
            picks[cnt] = l->a50[i];
            cnt++;
        }
    }
    if (cnt == 0) {
        return 0;
    }
    return picks[sub_02082090(cnt)];
}
