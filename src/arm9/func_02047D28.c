#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u16 h0;
    u16 h2;
} S_02047D28;

extern void sub_02058898(s32, s32, s32, u8 *);
extern void sub_02058854(void);
extern void sub_020588d4(s32, s32);
extern void sub_0203e8ec(s32, s16);

void func_arm9_02047D28(S_02047D28 *s)
{
    sub_02058898(5, 0, 8, 0);
    sub_02058854();
    sub_020588d4(8, 0);
    sub_0203e8ec(0xffff8012, 0x13);
    sub_0203e8ec(0xffff8020, 0xe);
    sub_0203e950(s->h2 & 0xff);
    func_arm9_0203EC50(s);
}
