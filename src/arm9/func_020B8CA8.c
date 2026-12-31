#include "types.h"

/* gpiPeerAddMessage (GameSpy gpiPeer.c, older version with asserts) */

typedef struct {
    char *buffer;
    s32 size;
    s32 len;
    s32 pos;
} GPIBuffer;

typedef struct {
    GPIBuffer buffer;
    s32 type;
    s32 start;
} GPIMessage;

void sub_02019ad4(void *, void *, s32, s32);
u32 sub_0201db5c(u8 *);
s32 sub_020b4958(void *, GPIBuffer *, u8 *);
s32 sub_020b4920(void *, GPIBuffer *, s32);
s32 sub_020b4988(void *, GPIBuffer *, s32, s32);
s32 sub_020b4a90(void *, GPIBuffer *, s32);
void sub_020b0964(s32, GPIMessage *);
s32 sub_020b1484(s32);

extern u8 data_0212C340[];
extern u8 data_0212C350[];
extern u8 data_0212C390[];
extern u8 data_0212C3A0[];
extern u8 data_0212C3A4[];
extern u8 data_0212C3AC[];

s32 func_arm9_020B8CA8(void *p0, s32 *p1, s32 p2, s32 p3) {
    s32 r;

    if (p1 == NULL) {
        sub_02019ad4(data_0212C340, data_0212C350, 0, 0x340);
    }
    if (p3 == 0) {
        sub_02019ad4(data_0212C390, data_0212C350, 0, 0x341);
    }
    {
        s32 len = sub_0201db5c((u8 *)p3);
        GPIMessage msg = { 0 };

        msg.type = p2;
        r = sub_020b4958(p0, &msg.buffer, data_0212C3A0);
        if (r != 0) {
            return r;
        }
        r = sub_020b4920(p0, &msg.buffer, p2);
        if (r != 0) {
            return r;
        }
        r = sub_020b4958(p0, &msg.buffer, data_0212C3A4);
        if (r != 0) {
            return r;
        }
        r = sub_020b4920(p0, &msg.buffer, len);
        if (r != 0) {
            return r;
        }
        r = sub_020b4958(p0, &msg.buffer, data_0212C3AC);
        if (r != 0) {
            return r;
        }
        msg.start = msg.buffer.len;
        r = sub_020b4988(p0, &msg.buffer, p3, len);
        if (r != 0) {
            return r;
        }
        r = sub_020b4a90(p0, &msg.buffer, 0);
        if (r != 0) {
            return r;
        }
        sub_020b0964(p1[0xe], &msg);
        p1[4] = sub_020b1484(0) + 0x12c;
    }
    return 0;
}
