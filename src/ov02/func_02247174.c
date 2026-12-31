#include "types.h"
#include "ov02_b.h"

typedef struct Unk02247174 {
    s8 unk0;
    s8 unk1;   /* 0x1 */
} Unk02247174;

/* 0x02247174: battle teardown (layers, tasks, objects, resources). */
void func_ov02_02247174(void) {
    s32 i;
    BattleLayer *layer;
    layer = &g_Battle->layers[0];
    func_ov02_02228D14(layer);
    func_0204B934(1, layer->unk218);
    layer = &g_Battle->layers[1];
    func_ov02_02228D14(layer);
    func_0204B934(0, layer->unk218);
    layer = &g_Battle->layers[2];
    func_ov02_02228D14(layer);
    func_0204B934(1, layer->unk218);
    layer = &g_Battle->layers[3];
    func_ov02_02228D14(layer);
    func_0204B934(1, layer->unk218);
    layer = &g_Battle->layers[7];
    func_ov02_02228D14(layer);
    func_0204B934(1, layer->unk218);
    func_0204B99C(2, g_Battle->layers[8].unk218);
    func_ov02_0222B0F0();
    func_021FD070(0);
    func_021FD070(0x40);
    func_021FD194();
    func_020823E8(data_ov02_0218A870.unk18);
    for (i = 0; i < 0x100; i++) {
        if (func_02058E64(i) != NULL) {
            func_02058DCC(i);
        }
    }
    func_ov02_0222E09C();
    for (i = 4; i >= 0; i--) {
        func_ov02_0222E108(i);
    }
    for (i = 0; i < 8; i++) {
        func_02059E38(((Unk02247174 *)func_02059764(i))->unk1);
    }
    func_ov02_0222D4D8();
    func_0204F2B0(1);
    func_0204F2B0(2);
    func_0204F2B0(3);
    func_0204F2B0(4);
    func_0207AC0C();
    func_0207AC30();
    for (i = 0; i < 0x38; i++) {
        func_02051BC4(&g_Battle->unk4E94[i]);
    }
    func_0203D3DC();
    func_0204F4DC();
}
