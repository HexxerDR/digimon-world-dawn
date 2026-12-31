#include "types.h"

extern u8 data_021EE200[];
void *sub_0208246c(void);
void sub_0208221c(void);
void sub_020822c8(void);

void func_arm9_020821C0(void)
{
    u32 *g;
    u32 cur;
    u32 nxt;

    cur = *(u32 *)((u8 *)sub_0208246c() + 8);
    g = (u32 *)data_021EE200;
    g[1] = cur;
    if (*(u32 *)(cur + 8) != 0) {
        for (;;) {
            if (*(u32 *)(cur + 0xc) == 0) {
                ((void (*)(void))*(u32 *)cur)();
            }
            nxt = *(u32 *)(g[1] + 8);
            g[1] = nxt;
            cur = nxt;
            if (*(u32 *)(cur + 8) == 0) {
                break;
            }
        }
    }
    sub_0208221c();
    sub_020822c8();
}
