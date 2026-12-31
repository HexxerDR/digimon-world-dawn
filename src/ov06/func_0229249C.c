#include "types.h"

/* Draws one page (6 rows) of the list: name, value and an optional third text per row, with the row icons. */

typedef struct Color0229249C {
    u16 c[4];
} Color0229249C;

typedef struct Rect0229249C {
    u8 x;
    u8 y;
    u8 w;
    u8 h;
} Rect0229249C;

typedef struct Data0229249C {
    u8 unk0[0xC];
    Rect0229249C noteRect;  /* 0x0C */
    Rect0229249C valueRect; /* 0x10 */
    Rect0229249C nameRect;  /* 0x14 */
    u8 unk18[0x10];
    Color0229249C color;    /* 0x28 */
} Data0229249C;

typedef struct Row0229249C {
    s32 id;
    u8 unk4[4];
    u16 *name;
    s32 value;
    s32 note;
    u16 color;
    u8 unk16[2];
} Row0229249C;

typedef struct List0229249C {
    u8 unk0[0x36];
    s8 unk36;
    u8 win;
    u8 unk38[4];
    s32 icons;
    u8 unk40[6];
    s16 top;
    u8 unk48[4];
    Row0229249C *rows;
    s32 count;
} List0229249C;

extern const Data0229249C data_ov06_02297E80;

void func_arm9_0204FF5C(u8 win, s8 bg, Color0229249C color, s32 a, s32 b);
void func_arm9_02051A04(u8 win, s32 x, s32 y, s32 w, s32 h, u16 *str, s32 tile, s32 a, s32 b, s32 c, s32 color);
u16 *func_arm9_0203DA18(s32 value, u16 *dst, s32 flags);
void func_02007528(void *dst, s32 value, u32 size);
u16 *func_arm9_020CD308(s32 id);
void func_arm9_020CFC44(s32 obj, s32 idx, s32 on, s32 a);
void func_arm9_020CFE24(s32 obj, s32 idx, s32 x, s32 y);

void func_ov06_0229249C(List0229249C *list)
{
    Rect0229249C name = data_ov06_02297E80.nameRect;
    Rect0229249C value = data_ov06_02297E80.valueRect;
    Rect0229249C note = data_ov06_02297E80.noteRect;
    u16 buf[8];
    s32 i;
    u16 tile = 0;
    s32 top;
    u16 *str;

    func_arm9_0204FF5C(list->win, list->unk36, data_ov06_02297E80.color, 5, 5);
    if (list->rows == 0) {
        return;
    }
    top = list->top;
    for (i = 0; i < 6 && top + i < list->count; i++) {
        if (list->rows[top + i].id == 0) {
            break;
        }
        func_arm9_02051A04(list->win, name.x, name.y, name.w, name.h, list->rows[top + i].name, tile, 8, 3, 2,
                           list->rows[top + i].color);
        tile += name.w * name.h;

        str = func_arm9_0203DA18(list->rows[top + i].value, buf, 0);
        str[0] = 0x26;
        str[1] = 0xffff;
        func_arm9_02051A04(list->win, value.x, value.y, value.w, value.h, buf, tile, 8, 3, 2,
                           list->rows[top + i].color | 0xa);
        tile += value.w * value.h;

        func_02007528(buf, 0, sizeof(buf));
        buf[0] = 0;
        buf[1] = 0xffff;
        if (list->rows[top + i].note != 0) {
            str = func_arm9_020CD308(list->rows[top + i].note);
            func_arm9_020CFC44(list->icons, i + 8, 1, 1);
            func_arm9_020CFE24(list->icons, i + 8, 0x18, 0);
        } else {
            str = buf;
            func_arm9_020CFC44(list->icons, i + 8, 0, 1);
            func_arm9_020CFE24(list->icons, i + 8, 0x18, 0);
        }
        if (str != 0) {
            func_arm9_02051A04(list->win, note.x, note.y, note.w, note.h, str, tile, 8, 3, 2,
                               list->rows[top + i].color | 8);
        }
        tile += note.w * note.h;

        name.y += name.h;
        value.y += value.h;
        note.y += note.h;
    }
    for (; i < 6; i++) {
        func_arm9_020CFE24(list->icons, i + 8, 999, 0);
    }
}