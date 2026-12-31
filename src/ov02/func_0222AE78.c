#include "types.h"
#include "ov02_a.h"

typedef struct AnimParams {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u16 unk14;
    u16 unk16;
} AnimParams;

typedef struct XYp { s16 x; s16 y; } XYp;
extern s32 data_022544EC[];
extern u16 data_0225445A[];
extern XYp data_0225450C[];
extern XYp data_022544FC[];
extern XYp data_02256AC8[];

void func_ov02_02228CD0(s32 id, void *res);
s32 func_02054844(void);
s32 func_0200233C(void);
void func_02049F5C(AnimParams *p);
void func_0205B180(s32 a, s32 b);
void func_0205B1C8(s32 a, s32 b);
void func_0205B238(s32 a, s32 b);
void func_ov02_0222ADD0(s32 a, s32 b, s32 c, s32 d);
void func_ov02_0222AD50(u8 a, u8 b);
/* the callees that get the layer number, with the SDK's s32 (= long): counter and parameter must have the same type, or
   the compiler replaces the counter by a temp */
void sub_0204A984(long layer, long x, long y, long w, long h, long fill);
u16 sub_0204A368(long layer, long b, ResHdr *res);
void sub_0204B64C(long layer, long x, long y);

/* 0x0222AE78: load the four BG layer resources and set their palettes / scroll parameters */
void func_ov02_0222AE78(void) {
    BgLayerParam p;
    AnimParams par;
    long i;
    u16 acc = 0;
    u32 w;
    BgRes *bg;

    i = 0;
    do {
        sub_0204A984(i, 0, 0, 0x20, 0x20, 0);
        bg = &g_Battle->bgMain[i];
        if (i < 3) {
            func_ov02_02228CD0(data_022544EC[i], bg);
            bg->unk218 = sub_0204A368(i, -1, bg->out[1]);
            w = func_0207E2E4(bg->res[0], bg->out[0]) >> 1;
            func_0204CBB4(acc, w, bg->out[0]->unkC);
        } else {
            if (func_02054844() == 0) {
                func_ov02_02228CD0(9, bg);
            } else {
                func_ov02_02228CD0(8, bg);
            }
            par.unk4 = bg->out[1]->unk14;
            par.unk8 = func_0200233C();
            par.unk14 = bg->out[1]->unk10;
            func_02049F5C(&par);
            bg->unk218 = 0;
            func_0204CBB4(data_0225445A[i] * 0x100 + 0x100, 0x100, bg->out[0]->unkC);
            func_0205B180(0, 0x20);
            func_0205B1C8(0x80, 0x80);
            func_0205B238(0x500, 0);
            func_ov02_0222ADD0(8, 0x37, 0, 0x10);
        }
        if (i >= 2) {
            p.layer = i;
            p.pal = bg->unk218;
            p.unk4 = data_0225445A[i];
            p.x0 = data_0225450C[i].x;
            p.y0 = data_0225450C[i].y;
            p.unkA = p.unkC = 0;
            p.x1 = data_022544FC[i].x;
            p.y1 = data_022544FC[i].y;
            p.data = &bg->out[2]->unkC;
            p.w = bg->out[2]->w / 8;
            p.h = bg->out[2]->h / 8;
            func_0204A3D0(&p);
        }
        sub_0204B64C(i, data_02256AC8[i].x, data_02256AC8[i].y);
        acc = acc + w;
        i++;
    } while (i < 4);
    func_02049E24(1, 2, 3, 0);
    func_ov02_0222AD50(3, 1);
}
