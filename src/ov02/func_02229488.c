#include "types.h"
#include "ov02_a.h"

void func_ov02_02228CD0(s32 id, BgRes *res);
void func_ov02_0222AE78(void);
void func_ov02_0222D24C(void);
void func_ov02_0222E8C8(void);

/* 0x02229488: load the battle background resources. */
void func_ov02_02229488(void) {
    Battle *battle;
    BgRes *bg;
    u32 w;

    func_0204E82C(1, 1);
    func_ov02_02228CD0(1, &g_Battle->bg[0]);
    func_ov02_02228CD0(2, &g_Battle->bg[1]);
    func_ov02_02228CD0(0, &g_Battle->bg[2]);
    func_ov02_02228CD0(7, &g_Battle->bg[3]);
    func_ov02_02228CD0(12, &g_Battle->bg[7]);
    bg = &g_Battle->bg[7];
    bg->unk218 = func_0204A32C(1, -1, bg->out[1]);
    func_ov02_02228CD0(10, &g_Battle->bg[4]);
    battle = g_Battle;
    bg = &battle->bg[4];
    bg->unk218 = func_0204A32C(1, -1, bg->out[1]);
    w = func_0207E2E4(battle->bg[4].res[0], bg->out[0]) >> 1;
    func_0204CBA0(0xF0, w, bg->out[0]->unkC);
    func_0204B62C(1, 0, 0);
    func_02049D94(2, 0, 1, 3);
    func_ov02_0222AE78();
    func_ov02_0222D24C();
    func_ov02_0222E8C8();
}
