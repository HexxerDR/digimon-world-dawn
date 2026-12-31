#include "types.h"
#include "arm9_d.h"

typedef struct { s32 v; u8 pad[0x1c]; } Item;

typedef struct {
    u8 active : 1;
    u8 flagB : 1;
    u8 pad[7];
    Item *items;
    s32 count;
    u8 rest[0x28];
} Ent38;

extern u32 func_arm9_02082478(s32);
extern void sub_0207ad14(s32 a);
extern void sub_0207ac54(s32 a);
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, void *);
extern void sub_02007528(void *, s32, s32);
extern s32 g_arm9_021F7F80;
extern s32 data_0218EA0C;

s32 func_arm9_020CF6BC(s32 idx)
{
    Ent38 *p;
    s32 i;

    if (g_arm9_021F7F80 == 0) return 0;
    if (idx < 0 || idx >= 8) return 0;
    p = (Ent38 *)(*(u8 **)(func_arm9_02082478(g_arm9_021F7F80) + 0x1c) + idx * 0x38);
    if (!p->active) return 0;
    for (i = 0; i < p->count; i++) {
        if (p->flagB == 1) {
            sub_0207ad14(p->items[i].v);
        } else {
            sub_0207ac54(p->items[i].v);
        }
    }
    if (p->count > 0) {
        Item *it = p->items;
        if (it != 0) sub_020807cc();
        sub_020c6d28(data_0218EA0C, it);
        p->items = 0;
        p->count = 0;
    }
    p->active = 0;
    sub_02007528(p, 0, 0x38);
    return 1;
}
