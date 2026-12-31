#include "types.h"
#include "ov02_a.h"

typedef struct Blob12 { u8 b[12]; } Blob12;
typedef struct Blob20 { u8 b[20]; } Blob20;
typedef struct PalCopy {
    Blob12 a;
    Blob20 b;
} PalCopy;

typedef struct Pos0F0 {
    u8 unk0[0xF0];
    s16 x;
    s16 y;
} Pos0F0;
typedef struct MoveView {
    u8 unk0[2];
    s16 s2;
    u8 b4;
    u8 unk5;
    u8 b6;
    u8 unk7;
    s16 s8;
} MoveView;

extern Pos0F0 data_02254940;
extern u8 data_02254A30[];
typedef struct BlkBig { u8 bytes[0x16C]; s16 xy[2]; } BlkBig;
extern BlkBig blk_02254978;
void func_ov02_0222CB8C(void *src, Obj28 *dst);
void *func_0203D794(s16 id);

/* 0x02239F80: set up the move-info panel labels (objs4E94[1..3], [5]) and the BG strip */
void func_ov02_02239F80(s32 value) {
    BgLayerParam p;
    u16 buf[10];
    PalCopy pal;
    MoveView *m;
    BgRes *bg;
    Obj28 *o;
    s32 i;
    s16 id;
    s16 *q;

    func_0204A984(3, 0xF, 2, 0x11, 0xC, 0);
    for (i = 0x9B; i <= 0xA6; i++) {
        func_02058F10(i);
    }
    for (i = 1; i <= 0x15; i++) {
        func_02051BC4(&g_Battle->objs4E94[i]);
    }
    m = (MoveView *)GetMoveData(value);
    o = &g_Battle->objs4E94[1];
    func_ov02_0222CB8C(data_02254A30, o);
    func_02051330(o);
    id = value;
    func_02052A0C(o, func_0203D77C(id), 0, 0x270F);
    func_02052474(data_02254940.x, data_02254940.y, o);
    func_0203D354(0);
    func_02058EB8(0x9B);
    func_02058EB8(0x9C);
    o = &g_Battle->objs4E94[2];
    q = (s16 *)&blk_02254978.bytes[0xE4];
    func_ov02_0222CB8C(q, o);
    func_02051330(o);
    func_0203D86C(m->s2, 3, buf, 0);
    func_02052A0C(o, buf, 0, 0x270F);
    func_02052474(q[0], q[1], o);
    func_02058EB8(0x9D);
    o = &g_Battle->objs4E94[3];
    q = (s16 *)&blk_02254978.bytes[0x110];
    func_ov02_0222CB8C(q, o);
    func_02051330(o);
    if (m->b6 != 0 && m->b6 <= 4) {
        func_0203D86C(m->s8, 3, buf, 0);
        func_02052A0C(o, buf, 0, 0x270F);
    } else {
        func_02052A0C(o, func_0203D40C(0x38), 0, 0x270F);
    }
    func_02052474(q[0], q[1], o);
    func_02058EB8(0x9E);
    if (m->b4 < 8) {
        func_02058EB8(m->b4 + 0x9F);
    }
    o = &g_Battle->objs4E94[5];
    q = (s16 *)&blk_02254978.bytes[0x168];
    func_ov02_0222CB8C(q, o);
    func_02051330(o);
    func_02052A0C(o, func_0203D794(id), 0, 0x270F);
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
