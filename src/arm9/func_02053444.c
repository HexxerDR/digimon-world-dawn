#include "types.h"

typedef struct {
    u32 y : 8;
    u32 m : 8;
    u32 x : 9;
    u32 r : 7;
    u16 h4;
    u16 h6;
} E53444;

extern void sub_020754a4(u32 *, u16);
extern void sub_020752f8(u32 *, u16);

void func_arm9_02053444(u8 *p, s16 a, s16 b)
{
    s32 i;
    E53444 *e;
    s32 off;
    E53444 *q;
    s32 x;
    s32 y;

    *(s16 *)(p + 0x18) = a;
    *(s16 *)(p + 0x1a) = b;
    e = (E53444 *)(p + 0x1c);
    i = 0;
    if (i < (*(s8 *)(p + 6) + 1) / 2) {
      off = i;
      q = e;
      do {
        if (e[i].h6 != 0xffff) {
            x = (s16)(*(s16 *)(p + 0x18) + off);
            y = *(s16 *)(p + 0x1a);
            if (x < -64) x = -64;
            else if (x > 0x100) x = 0x100;
            if (y < -64) y = -64;
            else if (y > 0xc0) y = 0xc0;
            q->x = x;
            q->y = y;
            if (p[0x9c] & 2) {
                sub_020754a4((u32 *)q, *(u16 *)(p + 0x16));
            } else {
                sub_020752f8((u32 *)q, *(u16 *)(p + 0x16));
            }
        }
        off += 16;
        q++;
        i++;
      } while (i < (*(s8 *)(p + 6) + 1) / 2);
    }
}
