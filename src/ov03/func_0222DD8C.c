#include "types.h"

#define SWAP16(x) ((u16)((((u16)(x) >> 8) & 0xff) | (((u16)(x) << 8) & 0xff00)))

void func_0222CF50(u8 *out, u8 *in, s32 len, s32 key, s32 keyLen);
void func_0201A0E8(u8 *dst, u8 *src, s32 n);

/* build a frame: command, length, optionally encrypted body, byte-sum trailer; returns the frame size */
s32 func_ov03_0222DD8C(u8 *frame, s32 command, u8 *body, s32 len, s32 key)
{
    u8 *p = frame;
    u32 sum = 0;
    u8 *cur;

    body[0] = 0;
    body[1] = 0;
    body[2] = 0;
    body[3] = 0;
    body[4] = 0;
    body[5] = 0;
    body[6] = 0;
    body[7] = 0;
    *(u16 *)body = SWAP16(len - 8);

    if (key != 0) {
        func_0222CF50(frame + 6, body, len, key, 0x10);
        len += 8;
    } else {
        func_0201A0E8(frame + 6, body, len);
    }

    frame[0] = 0;
    frame[1] = 0;
    frame[2] = 0;
    frame[3] = 0;
    frame[4] = 0;
    frame[5] = 0;
    *(u16 *)frame = SWAP16(command);
    *(u16 *)(frame + 2) = SWAP16(len);

    p += 6;
    p += len;
    for (cur = frame; cur < p; cur++) {
        sum += *cur;
    }
    *(u16 *)p = SWAP16(sum);
    p += 2;
    return p - frame;
}