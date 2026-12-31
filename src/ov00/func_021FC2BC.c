#include "types.h"
#include "ov00_t.h"

typedef struct { u8 pad0[0x20]; s16 mode; s16 pad22; s16 lim; u8 pad26[3]; u8 id; } Ent2;
extern s32 D_022141E0[];
extern Ent2 *func_02082478(s32);
extern void sub_0204fbdc(u8);
extern void sub_02080aec(void);
extern u32 sub_02080abc(void);
extern void sub_020502a0(u8, s8);
extern s32 sub_0202bf7c(void);
extern void sub_0204bfa4(u8);
extern s32 func_ov00_021FAC88(void);
extern void sub_021fde30(s32, s32);

void func_ov00_021FC2BC(void)
{
    Ent2 *a = func_02082478(D_022141E0[0]);
    Ent2 *b = func_02082478(D_022141E0[1]);
    u32 fl;
    s32 m;
    sub_0204fbdc(a->id);
    sub_02080aec();
    fl = sub_02080abc();
    m = b->mode;
    if ((fl & 2) != 0 || (sub_020502a0(a->id, 4), sub_0202bf7c() != 0)) {
        sub_0204bfa4(3);
        a->lim = 9999;
    } else {
        if ((fl & 0x800) != 0 || (sub_020502a0(a->id, 5), sub_0202bf7c() != 0)) {
            if (m == 1) {
                m = 2;
            } else {
                m = 1;
            }
            sub_0204bfa4(0xd);
        }
    }
    if (m != b->mode) {
        sub_021fde30(m, func_ov00_021FAC88());
    }
}
