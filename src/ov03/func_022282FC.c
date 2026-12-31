#include "types.h"

/* Thumb, CodeWarrior 1.2/sp2 family. One RC4-style keystream step: swaps two state bytes and returns the byte at the new sum. */
struct Rc4State {
    u32 i;
    u32 j;
    u8 *s;
    u32 m;
};

u32 __aeabi_uidivmod(u32, u32);

u8 func_ov03_022282FC(struct Rc4State *st) {
    u8 *s = st->s;
    u32 m = st->m;
    u8 ii = (u8)((st->i + 1) % m);
    u8 si = s[ii];
    u8 jj = (u8)((si + st->j) % m);
    u8 sj = s[jj];
    st->i = ii;
    st->j = jj;
    s[jj] = si;
    s[ii] = sj;
    return s[(si + sj) % st->m];
}
