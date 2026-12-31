#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u32 a[0x50];
    u32 b[0x50];
    s16 c[0x50];
    s16 d[3];
} B02063A24;

typedef struct {
    u32 w0;
    u32 w4;
    u8 pad[0x72];
    s16 h7a;
    u8 pad2[0x6e];
    s32 wec;
    void *wf0;
    void *wf4;
} O02063A24;

extern B02063A24 g_021710DC;
typedef struct {
    u8 pad[0xca];
    s16 hca;
} G02171338;

typedef struct {
    u8 pad[0x4cc];
    s32 w4cc;
} G02170F38;

extern G02171338 g_02171338;
extern G02170F38 g_02170F38;

void func_arm9_02063A24(O02063A24 *o)
{
    B02063A24 *p;
    s32 i;
    s32 j;
    B02063A24 *q;
    p = &g_021710DC;
    for (i = 0; i < 0x50; i++) {
        p->a[i] = o->w0;
        p->b[i] = o->w4;
        p->c[i] = o->h7a;
    }
    q = &g_021710DC;
    for (i = 0; i < 3; i++) {
        q->d[i] = (i + 1) * 8;
    }
    g_02171338.hca = 8;
    g_02170F38.w4cc = 0;
    o->wec = 1;
    o->wf0 = o;
    o->wf4 = q;
}
