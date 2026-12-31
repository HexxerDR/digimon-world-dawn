#include "types.h"
#include "ov16_g.h"


void sub_0204a3fc(s32, void *);
u8 sub_0204b184(void *, s8, s32, s8, s32, s32, s32, s32, s32, s32);
u8 sub_0204b20c(void *, s8, s32, s8, s32, s32, s32, s32, s32, s32);
u8 sub_0204d180(s16, s16, s16, s32, s32);
u8 sub_0204d1b0(s16, s16, s16, s32, s32);

typedef struct {
    u8 pad[0x22];
    u8 f22;
    u8 f23;
    u8 f24;
    u8 f25;
} Ov16G5990;

void func_ov16_022A5990(Ov16G5990 *p)
{
    u8 buf[24];

    sub_0204a3fc(0x80, buf);
    p->f22 = sub_0204b184(buf, 3, 0xffff, 0, 0, 0, 0x20, 0x18, 0, 0);
    p->f23 = sub_0204b20c(buf, 3, 0xffff, 0, 0, 0, 0x20, 0x18, 0, 0);
    p->f24 = sub_0204d180(2, 0xe, 6, 1, 0x2710);
    p->f25 = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
}
