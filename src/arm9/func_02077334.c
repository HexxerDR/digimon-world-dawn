#include "types.h"
#include "arm9_aa.h"

typedef struct {
    s32 w0;
    u16 h4;
    u8 b6;
} Buf77334;

typedef struct {
    u8 pad0[0x1c];
    u16 h1c;
} Obj77334;

extern s32 g_arm9_02181C08[];
extern Buf77334 g_arm9_02134BF0;
extern struct { u8 pad[0x24c]; s32 v; } g_arm9_021357C8;
extern struct { u8 pad[0x58]; u16 v; } g_arm9_0213ABC8;
extern struct { u8 pad[0xa28]; u8 v; } g_arm9_021387C8;
extern Obj77334 *sub_0208245c(void);
extern s32 sub_0205a928(void);
extern void sub_0205a784(void);
extern s32 sub_0205a7a4(void);
extern void sub_02007478(s32, void *, s32);
extern void sub_020772f0(void);
extern void func_arm9_020823D8(Obj77334 *);

void func_arm9_02077334(void)
{
    Obj77334 *p;
    s32 r;

    p = sub_0208245c();
    switch (p->h1c) {
    case 0:
        p->h1c = 10;
        break;
    case 10:
        sub_0205a928();
        sub_0205a784();
        p->h1c = p->h1c + 1;
        break;
    case 11:
        r = sub_0205a928();
        if (r != 1) {
            if (r == 0) {
                g_arm9_02181C08[0] = 1;
            } else if (r == -1) {
                g_arm9_02181C08[0] = -1;
            }
            sub_02007478(0, &g_arm9_02134BF0, 8);
            g_arm9_02134BF0.h4 = 0xffff;
            p->h1c = 900;
            break;
        }
        if (sub_0205a7a4() != 0) {
            g_arm9_02134BF0.w0 = g_arm9_021357C8.v;
            g_arm9_02134BF0.h4 = g_arm9_0213ABC8.v;
            g_arm9_02134BF0.b6 = g_arm9_021387C8.v;
            p->h1c = 900;
        }
        break;
    case 900:
        sub_020772f0();
        p->h1c = p->h1c + 1;
        break;
    case 901:
        func_arm9_020823D8(p);
        break;
    }
}
