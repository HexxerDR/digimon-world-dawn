#include "types.h"
#include "ov00_t.h"

typedef struct { u16 id; s16 a; s16 b; s16 c; u16 type; s16 d; } Ent;
extern Ent *D_0218A868;
extern s32 D_0218A8AC[];
extern s32 sub_0204d180(s16, s16, s16, s16, s16);
extern s32 sub_0204d4a0(s16, s16, s16, s16, s16);

void func_ov00_022033B0(void)
{
    s32 i;
    s16 m = -1;
    Ent *p;
    if (D_0218A868 == 0) {
        return;
    }
    p = (Ent *)((u8 *)D_0218A868 + 0x2a);
    for (i = 0; i < 8; i++) {
        if (p->id != 0xffff) {
            s16 dx = p->b - p->a;
            s16 lim = 10000;
            s16 base = p->a;
            s16 n;
            if (dx < 0) {
                dx *= -1;
                lim *= -1;
                base = p->b;
            }
            n = dx + 1;
            switch (p->type) {
            case 0:
                if (D_0218A8AC[i] == m) {
                    D_0218A8AC[i] = sub_0204d180(base + p->id * 16, n, p->d, p->c, lim);
                }
                break;
            case 1:
                if (D_0218A8AC[i] == m) {
                    D_0218A8AC[i] = sub_0204d4a0(base + p->id * 16, n, p->d, p->c, lim);
                }
                break;
            }
        }
        p++;
    }
}
