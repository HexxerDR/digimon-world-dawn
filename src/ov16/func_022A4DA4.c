#include "types.h"
#include "ov16_g.h"

extern s32 D_022A5F60[];

void *sub_0208245c(void);
void sub_020823d8(void *);
void sub_0202e2e8(u16, u16, s32, s16);
void sub_0202e370(u16, u16, s32, s16);
void sub_0202e450(void);
void sub_0202e464(void);

typedef struct {
    u8 pad[0x1c];
    s32 state;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    s16 f28;
    s16 f2a;
    s16 f2c;
    s16 f2e;
} Ov16G4DA4;

void func_ov16_022A4DA4(void)
{
    Ov16G4DA4 *p;

    p = sub_0208245c();
    switch (p->state) {
    case 0:
        p->f2e = 0;
        p->f2a = p->f2c;
        p->state = 500;
        return;
    case 500:
        p->f2a = p->f2a - 1;
        if (p->f2a >= 0) {
            return;
        }
        if (p->f2e > 100) {
            p->state = 600;
        }
        p->f2e = p->f2e + p->f28;
        p->f2a = p->f2c;
        if (p->f22 & 1) {
            sub_0202e370(p->f24, p->f26, p->f2e, (s16)(100 - p->f2e));
        } else {
            sub_0202e2e8(p->f24, p->f26, p->f2e, (s16)(100 - p->f2e));
        }
        return;
    case 600:
        if (p->f22 & 1) {
            sub_0202e464();
            D_022A5F60[1] = 0;
        } else {
            sub_0202e450();
            D_022A5F60[2] = 0;
        }
        sub_020823d8(p);
        return;
    }
}
