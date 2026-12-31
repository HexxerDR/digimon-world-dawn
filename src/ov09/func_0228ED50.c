#include "types.h"
#include "ov09_k.h"

extern u8 g_021357C8[];
extern u16 g_0229138C[];

u8 *sub_02032ae4(void);
u8 *sub_02032ccc(s32);
s32 sub_02030698(s32);
u16 sub_02060a74(u16, s16, s16, u16);
u8 *sub_02062370(u16);
void sub_02061a00(u16, s32);
void sub_02066c44(u16);
void sub_02062b9c(void *, s32);

void func_ov09_0228ED50(u8 *p, s32 s)
{
    u16 i;
    u16 j;
    u16 c;
    u8 *q;
    u8 *r;
    u8 *e;
    if (*(u16 *)(p + 0x92) == 0) {
        j = 0;
        i = 0;
        do {
            if (*(s32 *)(g_021357C8 + i * 4 + 0x260) != 0) {
                q = sub_02032ae4();
                g_0229138C[j] = sub_02060a74(sub_02030698(*(s32 *)(q + 4)), (j / 3) * 8 + 0x14 + (j % 3) * 0x28, (j / 3) * 0x3a + 0x72, j);
                e = sub_02062370(g_0229138C[j]);
                *(u16 *)(e + 0x84) = 1;
                sub_02061a00(g_0229138C[j], 0x70);
                sub_02066c44(g_0229138C[j]);
                sub_02062b9c(e, 0);
                j++;
            }
            i++;
        } while (i < 10);
        *(u16 *)(p + 0x92) = 1;
    }
    j = 0;
    i = 0;
    do {
        if (*(s32 *)(g_021357C8 + i * 4 + 0x260) != 0) {
            q = sub_02032ae4();
            r = sub_02032ccc(s);
            c = 0;
            if (r[2] <= *(s16 *)(q + 0x76)) {
                c++;
            }
            if (r[3] > 7) {
                c = c + 1;
            } else if (r[3] == q[0x1a]) {
                c = c + 1;
            }
            e = sub_02062370(g_0229138C[j]);
            if (c == 2) {
                sub_02062b9c(e, 0x11);
            } else {
                sub_02062b9c(e, 7);
            }
            j++;
        }
        i++;
    } while (i < 10);
}
