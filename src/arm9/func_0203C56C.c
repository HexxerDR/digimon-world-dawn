#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 pad0[0x2c];
    u16 flags; /* 0x2c */
} Obj0203C56C;

extern u32 func_arm9_02082478(s32);
extern u32 sub_02080aac(void);
extern s32 sub_0208113c(void);
extern u32 sub_02080abc(void);

void func_arm9_0203C56C(s32 a, s32 b, u8 *p)
{
    Obj0203C56C *t = (Obj0203C56C *)func_arm9_02082478(*(s32 *)(p + 0x60));
    u32 r = sub_02080aac();
    if (t == 0) {
        return;
    }
    t->flags &= ~0x18;
    if ((r & 3) != 0 || sub_0208113c() != 0) {
        t->flags |= 0x10;
    }
    if (sub_0202b828(sub_020824b8(p)) == 1 || (sub_02080abc() & 3) != 0) {
        t->flags |= 8;
    }
}
