#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0xa];
    u8 kind;
} K2054B04;

typedef struct {
    u8 pad0[0x3c];
    s32 w3c;
    s32 w40;
    s16 h44;
    s16 h46;
    u8 pad48[0x118 - 0x48];
    u16 h118;
} O2054B04;

extern K2054B04 *sub_02032d88(void);
extern s32 sub_02054da8(u16, s32);

s32 func_arm9_02054B04(u16 id, O2054B04 *o)
{
    K2054B04 *k = sub_02032d88();

    if (k->kind != 4 && o->w3c <= 0) return 0;
    switch (k->kind) {
    case 1:
        o->w3c = o->w3c + sub_02054da8(id, o->w40);
        if (o->w40 < o->w3c) o->w3c = o->w40;
        break;
    case 2:
        o->h44 = o->h44 + sub_02054da8(id, o->h46);
        if (o->h46 < o->h44) o->h44 = o->h46;
        break;
    case 3:
        if (o->h118 != 1) return 0;
        o->h118 = 0xffff;
        break;
    case 4:
        if (o->w3c > 0) return 0;
        o->w3c = sub_02054da8(id, o->w40);
        break;
    case 5:
        if (o->h118 != 3) return 0;
        o->h118 = 0xffff;
        break;
    case 6:
        if (o->h118 != 0) return 0;
        o->h118 = 0xffff;
        break;
    case 7:
        if (o->h118 != 4) return 0;
        o->h118 = 0xffff;
        break;
    case 8:
        if (o->h118 == 0xffff) return 0;
        o->h118 = 0xffff;
        o->w3c = o->w3c + sub_02054da8(id, o->w40);
        if (o->w40 < o->w3c) o->w3c = o->w40;
        break;
    case 9:
        o->h118 = 0xffff;
        o->w3c = o->w3c + sub_02054da8(id, o->w40);
        if (o->w40 < o->w3c) o->w3c = o->w40;
        o->h44 = o->h44 + sub_02054da8(id, o->h46);
        if (o->h46 < o->h44) o->h44 = o->h46;
        break;
    case 0:
    case 10:
    case 11:
    case 12:
        break;
    }
    return 1;
}
