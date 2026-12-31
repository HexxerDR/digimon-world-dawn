#include "types.h"

typedef struct {
    void *data;    /* 0x00 */
    u16 unk4;
    u8 unk6[4];
    u16 unkA;
    s16 unkC;
    u8 unkE[4];
    s16 width;     /* 0x12 */
    s16 height;    /* 0x14 */
    u8 unk16[6];
    void *unk1C;
    void *unk20;
    u8 unk24[4];
} TextWindow;

void sub_020529ac(void);
void sub_020529c4(void);
s8 sub_0207ee60(void);
void *sub_0204a05c(s32);
void sub_02051330(TextWindow *);
u16 sub_02052a0c(TextWindow *, u16 *, u16, s32);
void sub_02052474(s32, s16, TextWindow *);
void sub_02051bc4(TextWindow *);

void func_arm9_0207F064(s32 x, s16 y, u16 *text, s32 flag, u16 color, void *data, s16 width)
{
    TextWindow win;
    TextWindow *p = &win;

    if (flag != 0) {
        sub_020529ac();
    }
    p->unk4 = sub_0207ee60();
    p->unkA = color + 1;
    p->width = width;
    p->unkC = flag;
    p->height = 2;
    p->unk1C = sub_0204a05c(p->width << 6);
    p->unk20 = sub_0204a05c(p->width << 2);
    p->data = data;
    sub_02051330(p);
    sub_02052a0c(p, text, 0, 9999);
    sub_02052474(x, y, p);
    if (flag != 0) {
        sub_020529c4();
    }
    if (win.width != 0 && win.height != 0) {
        sub_02051bc4(&win);
        __clear(&win, sizeof(win));
    }
}