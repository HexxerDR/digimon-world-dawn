#include "types.h"

/* no template: builds a 0x200-byte string buffer with a helper, appends an optional string, then hands it on */
extern u8 g_arm9_0212A98C[];
extern u8 g_arm9_0212A994[];
extern u8 g_arm9_0212A99C[];

s32 func_020048EC(u8 *buf, s32 size, u8 *x, u8 *y, u8 z, u8 *w);
u32 func_0201DB5C(u8 *p);
void func_020075BC(u8 *a, void *b, s32 c);
void func_020B1C74(void *a, void *b, u8 *c);

void func_arm9_020A4E54(void *a, u8 ch, void *b, u8 *c)
{
    u8 buf[0x200];
    u8 *p1;
    u8 *p2;
    s32 n;
    s32 len;
    u8 *q;

    n = func_020048EC(buf, 0x200, g_arm9_0212A98C, g_arm9_0212A994, 3, g_arm9_0212A99C);
    p1 = buf;
    p2 = buf + 1;
    p1[n] = ch;
    p2[n] = 0;
    q = p2 + n;
    if (c != NULL) {
        len = func_0201DB5C(c);
        func_020075BC(c, q, len);
        q[len] = 0;
    }
    func_020B1C74(a, b, buf);
}
