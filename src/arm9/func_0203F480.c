#include "types.h"
#include "arm9_d.h"

extern u8 *func_arm9_0203E4F4(void);
extern void sub_0207728c(u8 *);
extern s32 sub_020772f4(void);
extern void sub_0202eb48(void);
extern s32 func_arm9_0202EAFC(s32);
extern void func_arm9_0202EA00(s32);
extern void sub_0203e8ec(s32, s16);
extern void func_arm9_0202EA98(s32);
extern void func_arm9_0203EC50(u8 *);
extern u32 g_arm9_021357C8[];

void func_arm9_0203F480(u8 *o)
{
    u8 *e = func_arm9_0203E4F4();
    s32 r;

    switch (*(s16 *)(e + 0x30)) {
    case 0:
        sub_0207728c(o);
        *(s16 *)(e + 0x30) = *(s16 *)(e + 0x30) + 1;
        break;
    case 1:
        r = sub_020772f4();
        if (r != 0) {
            sub_0202eb48();
            if (r == 1) {
                if (func_arm9_0202EAFC(0x46) != 0) {
                    r = 2;
                }
                if (g_arm9_021357C8[0x230 / 4] != 1000) {
                    r = 2;
                }
            }
            switch (r) {
            case 1:
                func_arm9_0202EA00(0xc3b);
                sub_0203e8ec(0xffff8020, 1);
                break;
            case 2:
                func_arm9_0202EA98(0xc3b);
                sub_0203e8ec(0xffff8020, 0);
                break;
            case 3:
                func_arm9_0202EA98(0xc3b);
                sub_0203e8ec(0xffff8020, 0xffff8020 >> 15);
                break;
            }
            func_arm9_0202EA00(0xc1f);
            *(s16 *)(e + 0x30) = 0;
            func_arm9_0203EC50(o);
            return;
        }
        break;
    }
    *(s32 *)(o + 0x18) = *(s32 *)(o + 0x18) - 2;
    func_arm9_0203EC50(o);
}
