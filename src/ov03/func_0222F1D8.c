#include "types.h"
#include "ov03_hb.h"

typedef struct {
    u32 w;
    u16 h;
} Q_0222F1D8;

typedef struct {
    s32 handle;
    Q_0222F1D8 *q;
    u8 b;
} G_0222F1D8;

extern s32 sub_0224bb24(s32, s32);
extern Q_0222F1D8 *sub_0224a998(s32, s32);
extern s32 sub_0224cd08(s32, void *, s32, s32);
extern G_0222F1D8 *data_022539E4;
extern u8 data_0224F78C[];
extern u16 data_0224F790[];
extern u8 data_0222F0A4[];

void func_ov03_0222F1D8(s32 a)
{
    Q_0222F1D8 *q;
    data_022539E4 = (G_0222F1D8 *)sub_0224bb24(0xc, 4);
    data_022539E4->b = (u8)a;
    data_022539E4->q = sub_0224a998(0, 0x47);
    data_022539E4->q->h = (data_022539E4->q->h & ~0xc00) | 0x400;
    q = data_022539E4->q;
    q->w = q->w & ~0xc00;
    q->h = (q->h & ~0xf000) | (data_0224F78C[a] << 12);
    q = data_022539E4->q;
    q->w = (q->w & 0xfe00ff00) | (data_0224F790[1] & 0xff) | ((data_0224F790[0] & 0x1ff) << 16);
    data_022539E4->handle = sub_0224cd08(1, data_0222F0A4, 0, 0x78);
}
