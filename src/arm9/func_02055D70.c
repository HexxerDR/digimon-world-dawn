#include "types.h"

extern s32 sub_0208113c(void);
extern s32 sub_0208117c(void);
extern void sub_02081110(void);
extern s32 sub_02056b50(u16, u16, u16, u16);

typedef struct {
    u16 a, b, c, d;
} Ent;

u16 func_arm9_02055D70(Ent *p, s32 n)
{
    s32 i;
    u16 x = 0xff;
    u16 y = 0xff;

    for (i = 0; i < n; i++) {
        if (sub_0208113c() != 0) {
            if (sub_02056b50(p[i].a, p[i].b, p[i].c, p[i].d) == 1) {
                x = i;
            }
        }
        if (sub_0208117c() != 0) {
            if (sub_02056b50(p[i].a, p[i].b, p[i].c, p[i].d) == 1) {
                sub_02081110();
                y = i;
            }
        }
    }
    return x | (y << 8);
}
