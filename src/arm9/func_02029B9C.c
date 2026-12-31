#include "types.h"

/* The card save state (same layout as in 0x02029E30). */
typedef struct {
    s32 status;     /* 0x00 */
    s32 error;      /* 0x04 */
    s32 f8;
    u8 pad0c[0x10];
    void *buffer;   /* 0x1c */
    s32 bufferSize; /* 0x20 */
    s32 data;       /* 0x24 */
    s32 size;       /* 0x28 */
    u8 pad2c[0x20];
    s32 step;       /* 0x4c */
    s32 f50;
    u8 md5[0x58];   /* 0x54 */
    u32 digest[4];  /* 0xac */
} CardSave;

extern CardSave data_02134984;

void sub_02007478(s32, void *, s32);

s32 func_arm9_02029B9C(s32 a, s32 b)
{
    if (data_02134984.status != 2) {
        return 0;
    }
    data_02134984.status = 3;
    data_02134984.data = a;
    data_02134984.size = b;
    data_02134984.step = 2;
    data_02134984.f50 = 0;
    sub_02007478(0, data_02134984.buffer, data_02134984.bufferSize);
    return 1;
}
