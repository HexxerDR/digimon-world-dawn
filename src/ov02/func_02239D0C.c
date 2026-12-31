#include "types.h"
#include "ov02_a.h"

typedef struct Blob12 { u8 b[12]; } Blob12;
typedef struct Blob20 { u8 b[20]; } Blob20;
typedef struct PalCopy {
    Blob12 a;
    Blob20 b;
} PalCopy;

typedef struct Pos2 {
    u8 unk0[0xE0];
    s16 x;
    s16 y;
} Pos2;

extern Pos2 data_02254840;
typedef struct XY { s16 x; s16 y; } XY;
typedef struct Blk02254920 { u8 bytes[0x2C]; XY xy; } Blk02254920;
extern Blk02254920 blk_02254920;
#define data_02254920 (blk_02254920.bytes)
#define data_0225494C (blk_02254920.xy)
void func_ov02_0222CB8C(void *src, Obj28 *dst);

/* 0x02239D0C: draw the two numeric labels (objs4E94[22], [23]) and the BG 7 strip */
void func_ov02_02239D0C(u16 value) {
    BgLayerParam p;
    u16 text[10];
    PalCopy pal;
    Battle *battle;
    BgRes *bg;
    Obj28 *o;
    XY *q;
    s32 i;

    func_0204A8E0(1, 0x1B, 0x10, 4, 6, 0);
    for (i = 0x16; i <= 0x17; i++) {
        func_02051BC4(&g_Battle->objs4E94[i]);
    }
    func_0203D354(0);
    o = &g_Battle->objs4E94[22];
    func_ov02_0222CB8C(data_02254920, o);
    func_02051330(o);
    func_02052A0C(o, func_0203D40C(0x37), 0, 0x270F);
    func_02052474(data_02254840.x, data_02254840.y, o);
    o = &g_Battle->objs4E94[23];
    q = &data_0225494C;
    func_ov02_0222CB8C(q, o);
    func_02051330(o);
    text[0] = 0x51;
    func_0203D86C(value, 2, &text[1], 0);
    func_02052A0C(o, text, 0, 0x270F);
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
    p.y0 = 0x11;
    p.unkA = p.unkC = 0;
    p.x1 = 4;
    p.y1 = 2;
    p.data = &bg->out[2]->unkC;
    p.w = bg->out[2]->w / 8;
    p.h = bg->out[2]->h / 8;
    func_0204A3A4(&p);
}
