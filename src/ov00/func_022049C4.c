#include "types.h"
#include "ov00_t.h"

typedef struct { u8 pad[0x50]; u16 id; u16 pad52; u32 acc; u16 cnt; u16 step; } St;
typedef struct { u8 pad[0x5a]; u16 step; } St2;
extern St D_0218A504;
extern s16 *sub_020ce81c(u16);
extern s32 Rand(s32);
extern s32 func_0202EAFC(s16);
extern St2 *sub_0203e4f4(void);
extern u16 sub_021fa900(void);
extern void sub_02054304(u16, s32);
extern void func_0203E8EC(s32, s16);

void func_ov00_022049C4(void)
{
    u16 id;
    St *g;
    s16 *e;
    St2 *o;
    g = &D_0218A504;
    id = g->id;
    if (id == 0xFFFF) {
        return;
    }
    e = sub_020ce81c(id);
    if (g->cnt == 0) {
        g->step = e[1] + Rand(e[2] - e[1]);
    }
    g->cnt = g->cnt + 1;
    if (g->cnt >= 100) {
        g->cnt = 0;
    }
    if (g->acc >= 50000) {
        g->acc = 0;
        g->step = 0;
        if (func_0202EAFC(0xc1e) == 0) {
            o = sub_0203e4f4();
            o->step = sub_021fa900();
            sub_02054304(id, 0);
            func_0203E8EC(-32750, 0x13);
            func_0203E8EC(-32736, 1);
        }
    }
    g->acc = g->acc + g->step;
}
