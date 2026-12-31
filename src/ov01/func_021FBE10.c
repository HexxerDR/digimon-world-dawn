#include "types.h"
#include "ov01_w.h"

typedef struct {
    u16 unk0;
    u16 frame;
    u16 blendA;
    u16 blendB;
} Key021FBE10;

typedef struct {
    u8 pad0[0x10];
    u32 size;
    u8 *data;
} Bitmap021FBE10;

typedef struct {
    u16 unk0;
    u16 kind;
    u8 pad4[6];
    u16 width;
    u16 height;
} Image021FBE10;

typedef struct {
    s16 x;
    s16 y;
    u8 pad4[4];
    u32 flags;
    u8 padC[4];
    u32 id;
    s16 frame;
    s16 shown;
    s16 timer;
    s16 last;
    s16 key;
    u16 bank;
    s16 tile;
    u16 unk22;
    Bitmap021FBE10 *bitmaps[16];
    u8 *screens[32];
    Image021FBE10 *image;
    u8 padE8[8];
} Window021FBE10;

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
} LayerParam021FBE10;

typedef struct {
    u32 unk0;
    u8 *src;
    u8 *dst;
    u32 unkC;
    u32 unk10;
    u16 size;
    u16 unk16;
} LoadParam021FBE10;

extern Window021FBE10 DAT_02209888[];
extern u8 *(*DAT_02200070[])(void);

/* Three variables of this source file, not a struct: 021FFC78 and 021FFD5C (other file) load each from its own
 * address, so they are not static. The definition order decides their order in .bss. */
s16 sOffsetY = 0;                /* 0x02207542 */
s16 sOffsetX = 0;                /* 0x02207544 */
u8 sOffsetHidden = 0;            /* 0x02207540 */

void sub_021fbb4c(u32 id);
Key021FBE10 *sub_021fbdb4(Window021FBE10 *win);
void sub_021fbcf4(u32 id);
void sub_02002860(u32 reg, s32 a, s32 b, s32 c, s32 d);
u16 *sub_0204a3a4(LayerParam021FBE10 *p);
void sub_02049f5c(LoadParam021FBE10 *p);

void func_ov01_021FBE10(void)
{
    s32 i;
    u8 *vram;
    Key021FBE10 *key;
    LoadParam021FBE10 load = { 0 };

    for (i = 0; i < 16; i++) {
        if (!(DAT_02209888[i].flags & 1)) {
            continue;
        }
        if (DAT_02209888[i].flags & 0x10000000) {
            sub_021fbb4c(DAT_02209888[i].id);
            continue;
        }
        vram = DAT_02200070[DAT_02209888[i].bank]();
        DAT_02209888[i].timer++;
        key = sub_021fbdb4(&DAT_02209888[i]);
        if (key == NULL) {
            DAT_02209888[i].key++;
            DAT_02209888[i].timer = 0;
            key = sub_021fbdb4(&DAT_02209888[i]);
            if (DAT_02209888[i].last != 0xFFFF && DAT_02209888[i].last == DAT_02209888[i].key) {
                sub_021fbcf4(DAT_02209888[i].id);
                continue;
            }
        }
        DAT_02209888[i].frame = key->frame;
        if (DAT_02209888[i].frame != DAT_02209888[i].shown) {
            sub_02002860(0x4000050, 1, 0x3e, key->blendA, key->blendB);
            switch (DAT_02209888[i].image->kind) {
            case 0: {
                LayerParam021FBE10 p;

                p.layer = 0;
                p.unk2 = DAT_02209888[i].tile;
                p.unk4 = DAT_02209888[i].unk22;
                p.x = DAT_02209888[i].x + (sOffsetHidden ? 0 : sOffsetX);
                p.y = DAT_02209888[i].y + (sOffsetHidden ? 0 : sOffsetY);
                p.unkA = 0;
                p.unkC = 0;
                p.width = DAT_02209888[i].image->width;
                p.height = DAT_02209888[i].image->height;
                p.data = DAT_02209888[i].screens[DAT_02209888[i].frame] + 0xc;
                p.cols = 0x20;
                p.rows = 0x20;
                sub_0204a3a4(&p);
                break;
            }
            case 1:
                load.src = DAT_02209888[i].bitmaps[DAT_02209888[i].frame]->data;
                load.dst = vram + DAT_02209888[i].tile * 32;
                load.size = DAT_02209888[i].bitmaps[DAT_02209888[i].frame]->size;
                sub_02049f5c(&load);
                break;
            }
        }
        DAT_02209888[i].shown = DAT_02209888[i].frame;
    }
}



