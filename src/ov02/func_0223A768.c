#include "types.h"
#include "ov02_a.h"

typedef struct Rgb3 {
    u16 c[3];
} Rgb3;

extern Rgb3 data_02254444;

/* 0x0223A768: load the target-cursor BG (bg[1]) and draw the cursors for both sides' column masks */
void func_ov02_0223A768(u32 maskA, u32 maskB) {
    BgLayerParam p;
    u16 pal[16];
    Battle *battle = g_Battle;
    BgRes *bg = &battle->bg[1];
    u32 w;
    s32 i;
    s32 x;
    s32 x2;

    func_0204A8E0(0, 0, 0, 0x20, 0x18, 0);
    bg->unk218 = func_0204A32C(0, -1, bg->out[1]);
    w = func_0207E2E4(battle->bg[1].res[0], bg->out[0]) >> 1;
    func_0201A0E8(&pal, bg->out[0]->unkC, 0x20);
    if (g_Battle->unk686A == 0) {
        __memcpy(&pal[1], &data_02254444, sizeof(data_02254444));
    }
    func_0204CBA0(0xF0, w, &pal);
    if (maskA != 0) {
        for (i = 0, x = 1; i < 5; i++, x += 6) {
            if (maskA & (0x10 >> i)) {
                p.layer = 0;
                p.pal = bg->unk218;
                p.unk4 = 0xF;
                p.x0 = x;
                p.y0 = 0x10;
                p.unkA = p.unkC = 0;
                p.x1 = 6;
                p.y1 = 8;
                p.data = &bg->out[2]->unkC;
                p.w = bg->out[2]->w / 8;
                p.h = bg->out[2]->h / 8;
                func_0204A3A4(&p);
            }
        }
    }
    if (maskB != 0) {
        for (i = 0, x2 = 1; i < 5; i++, x2 += 6) {
            if (maskB & (0x10 >> i)) {
                p.layer = 0;
                p.pal = bg->unk218;
                p.unk4 = 0xF;
                p.x0 = x2;
                p.y0 = 8;
                p.unkA = p.unkC = 0;
                p.x1 = 6;
                p.y1 = 8;
                p.data = &bg->out[2]->unkC;
                p.w = bg->out[2]->w / 8;
                p.h = bg->out[2]->h / 8;
                func_0204A3A4(&p);
            }
        }
    }
    func_0204B62C(0, 0, 0);
}

