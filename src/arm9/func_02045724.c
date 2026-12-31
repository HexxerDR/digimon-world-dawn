#include "types.h"
extern s32 func_arm9_02049800(void);

extern void sub_02032eac(s16);
extern void sub_02032efc(s16);
extern s32 *func_arm9_02032AE4(void);

void func_arm9_02045724(void) {
    s32 k = func_arm9_02049800();
    s16 i;
    for (i = 0; i < 3; i++) {
        s32 *p;
        sub_02032eac(i);
        p = func_arm9_02032AE4();
        if (p != 0) {
            p[0xf] = p[0xf] * k / 100;
            if (p[0xf] < 1) {
                p[0xf] = 1;
            }
        }
        sub_02032efc(i);
        p = func_arm9_02032AE4();
        if (p != 0) {
            p[0xf] = p[0xf] * k / 100;
            if (p[0xf] < 1) {
                p[0xf] = 1;
            }
        }
    }
}

