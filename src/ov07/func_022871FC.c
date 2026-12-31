#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x50];
    s32 h50;
} Obj022871FC;

void sub_02287fc4(s32, s32, s32, s32, s32, s32);
void sub_020728c0(s32);
void sub_02072808(s32);
void sub_0207332c(void);
void func_0202B404(s32);

void func_ov07_022871FC(Obj022871FC *o)
{
    sub_02287fc4(0, 0, 0, 0, 0, 0);
    sub_02287fc4(0, 0, 0, 0, 0, 1);
    sub_020728c0(0);
    sub_020728c0(1);
    sub_020728c0(2);
    sub_02072808(0);
    sub_02072808(1);
    sub_02072808(2);
    sub_0207332c();
    if (o->h50 == -1) {
        return;
    }
    func_0202B404(o->h50);
    o->h50 = -1;
}
