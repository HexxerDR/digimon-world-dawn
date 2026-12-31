#include "types.h"
#include "ov01_w.h"

typedef struct {
    u8 pad0[0xa];
    u16 width;
    u16 height;
} Image021FBB4C;

typedef struct {
    s16 x;
    s16 y;
    u8 pad4[4];
    u32 flags;
    u8 padC[0xe4 - 0xc];
    Image021FBB4C *image;
    u8 padE8[8];
} Window021FBB4C;

typedef struct {
    u8 hidden;
    s16 y;
    s16 x;
} Offset021FBB4C;

typedef struct {
    u8 layer;
    u16 unk2;
    u16 unk4;
    s16 x;
    s16 y;
    u16 unkA;
    u16 unkC;
    u16 width;
    u16 height;
    void *data;
    u16 cols;
    u16 rows;
} LayerParam021FBB4C;

extern Window021FBB4C DAT_02209888[];
extern Offset021FBB4C DAT_02207540;

u16 *sub_0204a3a4(LayerParam021FBB4C *p);
void sub_0201a154(void *dst, s32 value, s32 size);
void sub_02002860(u32 reg, s32 a, s32 b, s32 c, s32 d);

void func_ov01_021FBB4C(u32 id)
{
    if (id >= 0x10) {
        return;
    }
    {
        Window021FBB4C *win = &DAT_02209888[id];

        if (win->flags & 1) {
            LayerParam021FBB4C p;

            p.layer = 0;
            p.unk2 = 0;
            p.unk4 = 0;
            p.x = win->x + (DAT_02207540.hidden ? 0 : DAT_02207540.x);
            p.y = win->y + (DAT_02207540.hidden ? 0 : DAT_02207540.y);
            p.unkA = 0;
            p.unkC = 0;
            p.width = win->image->width;
            p.height = win->image->height;
            p.data = NULL;
            p.cols = 0x20;
            p.rows = 0x20;
            sub_0204a3a4(&p);
            sub_0201a154(win, 0, 0xf0);
        }
    }
    sub_02002860(0x4000050, 1, 0x3e, 0x10, 0);
}