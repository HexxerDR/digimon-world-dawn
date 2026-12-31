#include "types.h"
#include "ov00_t.h"

typedef struct { s32 sz; s32 pad[2]; s32 mem; } Slot;
extern s32 D_0220CD04[];
extern s32 D_02217624[];
extern Slot D_02217614;
extern u32 D_0218EA10;
extern s32 D_0218EA0C;
extern u8 D_022141CC[];
extern void sub_0207df58(void *, void *, s32);
extern s32 sub_0207dd30(void *, void *);
extern s32 sub_020c6d68(s32, s32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern void sub_0201a154(s32, s32, s32);

void func_ov00_02204C34(s32 idx)
{
    u8 buf[0x40];
    s32 i;
    s32 *src = D_0220CD04 + idx * 8;
    for (i = 0; i < 8; i++) {
        s32 v = src[i];
        D_02217624[i] = 0;
        if (v != 0) {
            s32 r;
            sub_0207df58(buf, D_022141CC, v);
            r = sub_0207dd30(&D_02217624[i], buf);
            D_02217614.sz = r;
            if (i == 0 && r != 0) {
                s32 m = sub_020c6d68(D_0218EA0C, r, 0x10);
                if (m != 0) {
                    sub_020807b4();
                }
                if (sub_0202a5f4() != 0) {
                    u32 a = sub_020807f4();
                    u32 b = D_0218EA10;
                    if (a <= b) {
                        a = b;
                    }
                    D_0218EA10 = a;
                }
                D_02217614.mem = m;
                sub_0201a154(m, 0, D_02217614.sz);
            }
        }
    }
}
