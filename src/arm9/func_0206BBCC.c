#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x12];
    s16 h12;
    s16 h14;
    u8 pad16[0x28 - 0x16];
} S_0206BBCC;

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0x36];
    S_0206BBCC s[4];
} E_0206BBCC;

extern E_0206BBCC g_arm9_0217EE10[];
extern void sub_02051BC4(u8 *);

void func_arm9_0206BBCC(s16 idx)
{
    E_0206BBCC *e = &g_arm9_0217EE10[idx];
    if ((e->b1 & 1) == 0) {
        return;
    }
    if (e->s[0].h12 != 0 && e->s[0].h14 != 0) {
        sub_02051BC4((u8 *)&e->s[0]);
        sub_0201A154((u8 *)&e->s[0], 0, 0x28);
    }
    if (e->s[1].h12 != 0 && e->s[1].h14 != 0) {
        sub_02051BC4((u8 *)&e->s[1]);
        sub_0201A154((u8 *)&e->s[1], 0, 0x28);
    }
    if (e->s[2].h12 != 0 && e->s[2].h14 != 0) {
        sub_02051BC4((u8 *)&e->s[2]);
        sub_0201A154((u8 *)&e->s[2], 0, 0x28);
    }
    if (e->s[3].h12 != 0 && e->s[3].h14 != 0) {
        sub_02051BC4((u8 *)&e->s[3]);
        sub_0201A154((u8 *)&e->s[3], 0, 0x28);
    }
    sub_0201A154((u8 *)e, 0, 0xd8);
}
