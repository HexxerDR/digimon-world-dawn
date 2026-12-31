#include "types.h"
#include "arm9_cb.h"

typedef struct E0207D67C {
    s32 w0;
    void (*f4)(struct E0207D67C *, s32);
    s32 w8;
    s32 wc;
} E0207D67C;

extern s32 g_arm9_0218EA0C[];

s32 func_arm9_0207D67C(E0207D67C *p)
{
    s32 s;

    if (p != 0 && p->w0 != 0) {
        do {
            if (p->w0 != -1) {
                if (p->f4 != 0) {
                    p->f4(p, p->w8);
                    p->f4 = 0;
                }
                s = p->w8;
                if (s != 0) {
                    if (s != 0) {
                        sub_020807cc();
                    }
                    sub_020c6d28(g_arm9_0218EA0C[0], (void *)s);
                }
                p->w8 = 0;
                p->w0 = -1;
            }
            p++;
        } while (p->w0 != 0);
    }
    return 1;
}
