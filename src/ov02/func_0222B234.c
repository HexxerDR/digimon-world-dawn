#include "types.h"
#include "ov02_a.h"

extern s32 data_0225451C[];
extern s32 data_02254B0C[];
extern u16 data_0225444A[];
extern s16 data_0225452C[][2];
extern s16 data_0225453C[][2];

void func_ov02_02228CD0(s32 id, BgRes *res);

/* 0x0222B234: load and set up the four main-screen BG layers */
void func_ov02_0222B234(void) {
    BgLayerParam p;
    s32 i;
    u16 pos;
    u32 w;
    BgRes *bg;

    func_0204EF08(2, 5, 0xC);
    func_0204EF08(1, 6, 0xE);
    func_0204EF08(4, 7, 0xE);
    func_0204EF08(5, 8, 0xE);
    func_0204EF08(1, 9, 0x10);
    func_0204EF08(4, 10, 0x10);
    func_0204EF08(5, 11, 0x10);
    pos = 0;
    for (i = 0; i < 4; i++) {
        func_0204A984(i, 0, 0, 0x20, 0x20, 0);
        bg = &g_Battle->bgMain[i];
        if (i <= 2) {
            func_ov02_02228CD0(data_0225451C[i], bg);
        } else {
            func_ov02_02228CD0(data_02254B0C[func_0205489C()], bg);
        }
        bg->unk218 = func_0204A368(i, -1, bg->out[1]);
        w = func_0207E2E4(bg->res[0], bg->out[0]) >> 1;
        func_0204CBB4(pos, w, bg->out[0]->unkC);
        p.layer = i;
        p.pal = bg->unk218;
        p.unk4 = data_0225444A[i];
        p.x0 = data_0225453C[i][0];
        p.y0 = data_0225453C[i][1];
        p.unkA = p.unkC = 0;
        p.x1 = data_0225452C[i][0];
        p.y1 = data_0225452C[i][1];
        p.data = &bg->out[2]->unkC;
        p.w = bg->out[2]->w / 8;
        p.h = bg->out[2]->h / 8;
        func_0204A3D0(&p);
        func_0204B64C(i, 0, 0);
        pos += w;
    }
    func_02049E24(1, 2, 3, 0);
}
