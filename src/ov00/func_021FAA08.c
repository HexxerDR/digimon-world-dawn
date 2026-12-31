#include "types.h"
#include "ov00_t.h"

typedef struct {
    u8 pad0[5]; s8 kind; u8 pad6[0xe];
    s16 *list14; s16 *list18;
    u8 pad1c[0xc];
    s16 h28; s16 h2a; s16 h2c; s16 h2e; s16 h30;
} Ent4;
extern s32 func_ov00_021FA95C(s32);
extern void sub_0202ea98(s32);
extern void sub_0205ecc8(u16, s32);

void func_ov00_021FAA08(s32 a)
{
    Ent4 *e;
    s32 i;
    if (a == -1) {
        return;
    }
    e = (Ent4 *)func_ov00_021FA95C(a);
    if (e->kind != 0 && e->kind != 5) {
        for (i = 0; i < 10; i++) {
            sub_0202ea98(e->h28 + i);
        }
    }
    if (e->h28 != 0x5b6) {
        sub_0202ea98(e->h28);
    }
    if (e->h2a != 0x5b6) {
        sub_0202ea98(e->h2a);
    }
    if (e->h2c != 0x5b6) {
        sub_0202ea98(e->h2c);
    }
    if (e->h2e != 0x5b6) {
        sub_0202ea98(e->h2e);
    }
    if (e->h30 != 0x5b6) {
        sub_0202ea98(e->h30);
    }
    if (e->list18 != 0) {
        i = 0;
        if (e->list18[0] != -1) {
            do {
                sub_0205ecc8(e->list18[i], -1);
                i++;
            } while (e->list18[i] != -1);
        }
    }
    if (e->list14 != 0) {
        i = 0;
        if (e->list14[0] != -1) {
            do {
                sub_0202ea98(e->list14[i]);
                i++;
            } while (e->list14[i] != -1);
        }
    }
}
