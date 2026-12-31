#include "types.h"
#include "ov02_a.h"

typedef struct Blob12 { u8 b[12]; } Blob12;
typedef struct Blob20 { u8 b[20]; } Blob20;
typedef struct PalCopy {
    Blob12 a;
    Blob20 b;
} PalCopy;

typedef struct Pos38 {
    u8 unk0[0x38];
    s16 x;
    s16 y;
} Pos38;

extern Pos38 data_02254940;
/* one object: the s16 pair is symbol+0x2C, which CW keeps in a register across calls */
typedef struct Blk02254978 { u8 bytes[0x2C]; s16 xy[2]; } Blk02254978;
extern Blk02254978 blk_02254978;
#define data_02254978 (blk_02254978.bytes)
#define data_022549A4 (blk_02254978.xy)
void func_ov02_0222CB8C(void *src, Obj28 *dst);
void *func_0203D528(s32 a);
void *func_0203D5D0(s32 a);

/* 0x0223A320: set up the two text labels (objs4E94[1], [2]) and the strip drawn from BG 7/8 resources */
void func_ov02_0223A320(s32 value) {
    BgLayerParam p;
    PalCopy pal;
    BgRes *bg;
    Obj28 *o;
    s32 i;
    s16 *q;

    func_0204A984(3, 0xF, 2, 0x11, 0xC, 0);
    for (i = 0x9B; i <= 0xA7; i++) {
        func_02058F10(i);
    }
    for (i = 1; i <= 0x15; i++) {
        func_02051BC4(&g_Battle->objs4E94[i]);
    }
    func_02058EB8(0xA7);
    o = &g_Battle->objs4E94[1];
    func_ov02_0222CB8C(data_02254978, o);
    func_02051330(o);
    func_02052A0C(o, func_0203D528((s16)value), 0, 0x270F);
    func_02052474(data_02254940.x, data_02254940.y, o);
    func_02058EB8(0x9B);
    o = &g_Battle->objs4E94[2];
    q = data_022549A4;
    func_ov02_0222CB8C(q, o);
    func_02051330(o);
    func_02052A0C(o, func_0203D5D0((s16)value), 0, 0x270F);
    func_02052474(q[0], q[1], o);
    bg = &g_Battle->bg[8];
    bg->unk218 = func_0204A368(3, -1, g_Battle->bg[7].out[1]);
    { u32 k; u8 *b; u8 *a; a = (u8 *)&pal.a; b = (u8 *)g_Battle->bg[7].out[0]->unkC; k = 6;
      do { u8 t0 = b[0], t1 = b[1]; b += 2; a[0] = t0; a[1] = t1; a += 2; } while (--k); }
    { u32 k; u8 *b; u8 *a; a = (u8 *)&pal.b; b = (u8 *)&bg->colors[0]; k = 10;
      do { u8 t0 = b[0], t1 = b[1]; b += 2; a[0] = t0; a[1] = t1; a += 2; } while (--k); }
    func_0204CBB4(0xF0, 0x10, &pal);
    p.layer = 3;
    p.pal = bg->unk218;
    p.unk4 = 0xF;
    p.x0 = 0x13;
    p.y0 = 4;
    p.unkA = p.unkC = 0;
    p.x1 = 4;
    p.y1 = 2;
    p.data = &g_Battle->bg[7].out[2]->unkC;
    p.w = g_Battle->bg[7].out[2]->w / 8;
    p.h = g_Battle->bg[7].out[2]->h / 8;
    func_0204A3D0(&p);
}
