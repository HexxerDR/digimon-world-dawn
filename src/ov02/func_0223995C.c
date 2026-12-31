#include "types.h"
#include "ov02_a.h"

typedef struct Blob12 { u8 b[12]; } Blob12;
typedef struct Blob20 { u8 b[20]; } Blob20;
typedef struct PalCopy {
    Blob12 a;
    Blob20 b;
} PalCopy;

typedef struct Pos88 {
    u8 unk0[0x88];
    s16 x;
    s16 y;
} Pos88;

typedef struct MoveInfo {
    u8 unk0[2];
    s16 unk2;
    u8 unk4[2];
    u8 unk6;
    u8 unk7;
    s16 unk8;
} MoveInfo;

typedef struct XY { s16 x; s16 y; } XY;

extern u8 data_022548C8[];
extern Pos88 data_02254840;
extern XY data_022548F4;
void func_ov02_0222CB8C(void *src, Obj28 *dst);
MoveInfo *func_02032E4C(s32 id);

/* 0x0223995C: draw the move-info labels (objs4E94[22], [23]) and the BG 7 strip */
void func_ov02_0223995C(s32 id) {
    BgLayerParam p;
    u16 text[10];
    PalCopy pal;
    MoveInfo *info;
    BgRes *bg;
    Obj28 *o;
    XY *q;
    s32 i;

    func_0204A8E0(1, 0x1A, 0x10, 5, 6, 0);
    for (i = 0x16; i <= 0x17; i++) {
        func_02051BC4(&g_Battle->objs4E94[i]);
    }
    info = func_02032E4C(id);
    func_0203D354(0);
    func_02058B9C(0x8E, 0xCA, 0xB1, 3, 0, 0x2C);
    func_02058EB8(0x2C);
    o = &g_Battle->objs4E94[22];
    func_ov02_0222CB8C(data_022548C8, o);
    func_02051330(o);
    func_0203D86C(info->unk2, 3, text, 0);
    func_02052A0C(o, text, 0, 0x270F);
    func_02052474(data_02254840.x, data_02254840.y, o);
    func_02058B9C(0x90, 0xCA, 0xA0, 3, 0, 0x2D);
    func_02058EB8(0x2D);
    o = &g_Battle->objs4E94[23];
    q = &data_022548F4;
    func_ov02_0222CB8C(q, o);
    func_02051330(o);
    if (info->unk6 != 0 && info->unk6 <= 4) {
        func_0203D86C(info->unk8, 3, text, 0);
        func_02052A0C(o, text, 0, 0x270F);
    } else {
        func_02052A0C(o, func_0203D40C(0x38), 0, 0x270F);
    }
    func_02052474(q->x, q->y, o);
    bg = &g_Battle->bg[7];
    { u32 k; u8 *b; u8 *a; a = (u8 *)&pal.a; b = (u8 *)bg->out[0]->unkC; k = 6;
      do { u8 t0 = b[0], t1 = b[1]; b += 2; a[0] = t0; a[1] = t1; a += 2; } while (--k); }
    { u32 k; u8 *b; u8 *a; a = (u8 *)&pal.b; b = (u8 *)&bg->colors[0]; k = 10;
      do { u8 t0 = b[0], t1 = b[1]; b += 2; a[0] = t0; a[1] = t1; a += 2; } while (--k); }
    func_0204CBA0(0xF0, 0x10, &pal);
    p.layer = 1;
    p.pal = bg->unk218;
    p.unk4 = 0xF;
    p.x0 = 0x1A;
    p.y0 = 0x10;
    p.unkA = p.unkC = 0;
    p.x1 = 4;
    p.y1 = 2;
    p.data = &bg->out[2]->unkC;
    p.w = bg->out[2]->w / 8;
    p.h = bg->out[2]->h / 8;
    func_0204A3A4(&p);
}
