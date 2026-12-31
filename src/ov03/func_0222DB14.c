#include "types.h"

typedef struct { u8 b[7]; } B7;
extern u8 data_02250368[];
extern s32 data_0225034c[];
extern s32 data_02252500[];
extern u8 data_02252534[];
extern u8 data_022529e4[];

s32 func_0222DD24(u8 *p, s32 a, void *b, s32 c);
void func_0222DD8C(u8 *p, s32 a, void *b, s32 c, s32 d);

void func_ov03_0222DB14(u8 *p)
{
    u32 k;
    u8 *s;
    u8 *q;
    u8 t;
    u8 buf[10];
    s32 r;
    s32 r3;

    *(u16 *)buf = 0x100;
    *(B7 *)(buf + 2) = *(B7 *)data_02250368;

    r = func_0222DD24((u8 *)data_0225034c[0], 1, buf, 2);
    r = func_0222DD24((u8 *)r, 2, buf, 2);
    if (data_02252500[0] != 0) {
        r = func_0222DD24((u8 *)r, 5, buf, 2);
    }
    r = func_0222DD24((u8 *)r, 3, buf + 2, 7);
    r3 = r;
    if (data_02252500[0] != 0) {
        r3 = func_0222DD24((u8 *)r, 4, data_02252534, 6);
    }
    func_0222DD8C(p, 2, data_022529e4, r3 - data_0225034c[0] + 8, 0);
}
