#include "types.h"

extern void sub_02093B0C(s32);
extern s32 sub_0208429C(void);

typedef struct {
    u8 a, b, c, d;
} Ent095710;

typedef struct {
    u8 pad[0x444];
    Ent095710 e[8];
} P095710;

s32 func_arm9_02095710(P095710 *p, s32 code) {
    u8 i;
    u8 n;

    if (code == 0x11) {
        return code;
    }
    n = ((u8 *)p)[0xd12];
    for (i = 0; i < n; i++) {
        if (p->e[i].a == 0) {
            break;
        }
    }
    if (code == 6) {
        if (n == i) {
            if (i == 0) {
                sub_02093B0C(5);
            } else {
                sub_02093B0C(6);
            }
            return 0x11;
        }
    } else {
        if (n == 0) {
            return code;
        }
        if (n == i) {
            return code;
        }
        if (p->e[i].c < 0x14) {
            return code;
        }
    }
    ((u8 *)p)[0xd13] = i;
    if (sub_0208429C() != 1) {
        ((u8 *)p)[0xd0e] = code;
        code = 7;
    }
    return code;
}
