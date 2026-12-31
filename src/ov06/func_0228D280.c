#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[2]; s16 f2; u8 pad4[2]; s16 f6; } Pos0228D280;
typedef struct { u8 pad0[0x24]; u32 f24; u8 pad28[9]; u8 f31; u8 pad32[2]; s16 f34; s16 f36; u8 pad38[4]; s16 f3c; s16 f3e; s32 f40; u8 pad44[0x90]; s32 fd4; } Obj0228D280;
extern Obj0228D280 *sub_0208245c(void);
extern void sub_0228d310(Obj0228D280 *);
extern void sub_0228d740(Obj0228D280 *);
extern Pos0228D280 *sub_020d1054(s32, s32);
extern void sub_0228db78(Obj0228D280 *);
extern void sub_0228e108(Obj0228D280 *);
extern void sub_0228dca0(Obj0228D280 *);

void func_ov06_0228D280(void)
{
    Obj0228D280 *o = sub_0208245c();
    if (o->fd4 == -1) {
        if (o->f31 == 0) {
            sub_0228d310(o);
        } else {
            sub_0228d740(o);
        }
        if (o->f40 >= 0) {
            Pos0228D280 *p = sub_020d1054((o->f24 & 1) == 0, o->f40);
            p->f2 = o->f34 - o->f3c;
            p->f6 = o->f36 - o->f3e;
        }
    }
    sub_0228db78(o);
    sub_0228e108(o);
    sub_0228dca0(o);
}
