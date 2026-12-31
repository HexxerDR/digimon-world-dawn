#include "types.h"
#include "ov02_b.h"

typedef struct Obj022414A0 {
    u8 unk0[0x10];
    u16 unk10;   /* 0x10 */
} Obj022414A0;

typedef struct Ent022414A0 {
    u8 unk0[0x38];
    u16 unk38;   /* 0x38 */
} Ent022414A0;

void func_ov02_022414A0(void) {
    s32 i;
    BattleFlash *p = g_Battle->flash;
    for (i = 0; i < 12; i++, p++) {
        if (p->id != -1) {
            p->timer--;
            if (p->id > 5) {
                u16 pal;
                Ent022414A0 *e;
                pal = ((Obj022414A0 *)func_02058E64(p->id + 0x8A))->unk10 * 0x100 + 0xA00;
                func_020075BC(func_0204D86C(pal), func_0204D82C(pal), 0x200);
                func_0204CA6C(p->unk2, 0x100, (p->timer & 3) * 3, func_0204D82C(pal));
                e = func_021FD930(p->id - 6, 0);
                if (e == NULL) {
                    pal = 0xA00;
                } else {
                    pal = e->unk38 * 0x100 + 0xA00;
                }
                func_020075BC(func_0204D85C(pal), func_0204D81C(pal), 0x200);
                func_0204CA6C(p->unk2, 0x100, (p->timer & 3) * 3, func_0204D81C(pal));
                func_0204C1FC();
                func_0204C214();
            }
            if (p->timer == 0) {
                p->id = -1;
            }
        }
    }
}
