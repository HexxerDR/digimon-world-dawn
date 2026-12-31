#include "types.h"
#include "ov03_hb.h"

extern void sub_02007444(s32, void *, s32);
extern void sub_020aa24c(void *);
extern void *sub_020a8dd8(void *);
extern void sub_020075bc(void *, void *, s32);
extern void sub_022441dc(s32);
extern u8 *data_02253B50;

typedef struct {
    u8 pad[0xe7];
    u8 f;
    u8 pad2[0x18];
} S_0224434C;

void func_ov03_0224434C(void)
{
    u8 buf[0x18];
    void *h;
    s32 off;
    s32 i;
    s32 k;
    sub_02007444(0, data_02253B50, 0x400);
    for (k = 0; k < 3; k++) {
        ((S_0224434C *)data_02253B50)[k].f = 0xff;
    }
    sub_020aa24c(buf);
    h = sub_020a8dd8(buf);
    i = 0;
    off = i;
    for (; i < 2; i++) {
        sub_020075bc(h, data_02253B50 + off + 0xf0, 0xe);
        off += 0x100;
    }
    for (i = 0; i < 4; i++) {
        sub_022441dc(i);
    }
}
