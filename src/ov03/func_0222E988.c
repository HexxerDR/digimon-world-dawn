#include "types.h"

s32 func_02006B84(void);
void func_02006B98(s32 a);
void func_020075BC(s32 dst, s32 src, s32 n);
void func_02007528(s32 dst, s32 v, s32 n);
void func_0200748C(s32 dst, s32 src, s32 n);
s32 func_0208403C(s32 a, s32 b, s32 c);
s32 func_0222EC38(void);
extern s32 data_02252508[];
extern s32 data_022524D8[];
extern s32 data_022524FC[];
extern s32 data_022524DC[];

s32 func_ov03_0222E988(s32 dst, s32 src, s32 val)
{
    s32 r4;

    r4 = func_02006B84();
    data_02252508[0] = val;
    if (src != 0) {
        func_020075BC(src, data_022524D8[0], 0x60);
    } else {
        func_02007528(data_022524D8[0], 0, 0x60);
    }
    func_0200748C(dst, data_022524FC[0], 0xc0);
    if (func_0222EC38() == 1) {
        data_022524DC[0] = 8;
        func_02006B98(r4);
        return 1;
    }
    if (data_022524DC[0] == 3) {
        if (func_0208403C(data_022524FC[0], data_022524D8[0], data_02252508[0]) == 3) {
            data_022524DC[0] = 8;
            func_02006B98(r4);
            return 1;
        }
    }
    func_02006B98(r4);
    return 0;
}
