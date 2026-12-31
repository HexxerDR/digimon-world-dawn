#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 a;
    u16 b;
    s32 c;
} E0205F0FC;

extern E0205F0FC data_02139854[];

s32 func_arm9_0205F0FC(s32 key)
{
    s32 i;
    E0205F0FC *t;
    E0205F0FC *p;
    E0205F0FC *e;
    i = 0;
    t = data_02139854;
    p = t;
    do {
        if (key == p->a) {
            break;
        }
        i++;
        p++;
    } while (i < 0x63);
    if (i == 0x63) {
        return 0;
    }
    if (i < 0x62) {
        e = &t[i];
        do {
            e->a = e[1].a;
            i++;
            e->b = e[1].b;
            e->c = e[1].c;
            e++;
        } while (i < 0x62);
    }
    t[0x62].a = 0;
    t[0x62].b = 0xffff;
    t[0x62].c = 0;
    return 1;
}
