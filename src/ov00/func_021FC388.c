#include "types.h"
#include "ov00_t.h"

typedef struct { u8 pad0[0x24]; s16 lim; u8 pad26[3]; u8 id; } Ent3;
extern s32 D_022141E0;
extern Ent3 *func_02082478(s32);
extern void sub_02080aec(void);
extern u32 sub_02080abc(void);
extern void sub_020502a0(u8, s8);
extern s32 sub_0202bf7c(void);
extern s32 sub_0208117c(void);
extern void sub_0204bfa4(u8);
extern void sub_02050368(u8, s32, s32);
extern s32 func_ov00_021FAC88(void);

void func_ov00_021FC388(s32 a, s32 b)
{
    Ent3 *e;
    u32 fl;
    sub_02080aec();
    fl = sub_02080abc();
    e = func_02082478(D_022141E0);
    if (e->lim != -1) {
        return;
    }
    if ((fl & 1) != 0 || (sub_020502a0(e->id, 3), sub_0202bf7c() != 0) ||
        (sub_0208117c() != 0 && a > 1)) {
        sub_0204bfa4(1);
        e->lim = b - 2;
    } else if ((fl & 2) != 0 || (sub_020502a0(e->id, 4), sub_0202bf7c() != 0)) {
        sub_0204bfa4(3);
        e->lim = 9999;
    }
    sub_02050368(e->id, 1, 0);
    if (func_ov00_021FAC88() != -1) {
        sub_02050368(e->id, 2, 2);
    } else {
        sub_02050368(e->id, 2, 4);
    }
    switch (b) {
    case 2:
        sub_02050368(e->id, 1, 1);
        break;
    case 3:
        sub_02050368(e->id, 2, 3);
        break;
    }
}
