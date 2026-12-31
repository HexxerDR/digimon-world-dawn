#include "types.h"
#include "ov01_w.h"

/* One entry of the archive's table of contents, 8 bytes (0x28 = 5 entries are read from the file). */
typedef struct {
    u32 offset;
    u32 size : 30;
    u32 flags : 2;
} Entry021FED78;

typedef struct {
    u8 pad0[0x64];
    Entry021FED78 entries[5]; /* 0x64: 0x0221A9B4 */
} Work021FED78;

extern u8 DAT_0221A9DC[];
extern Work021FED78 DAT_0221A950;

void sub_0200ae30(void *obj);
void sub_0200aae0(void *obj, u32 a);
void sub_0200a8f0(void *obj, u32 a, s32 b);
void sub_0200a95c(void *obj, void *src, s32 n);

void func_ov01_021FED78(u32 param_1, s32 param_2)
{
    sub_0200ae30(DAT_0221A9DC);
    sub_0200aae0(DAT_0221A9DC, param_1);
    sub_0200a8f0(DAT_0221A9DC, param_2 * 8 + 4, 0);
    sub_0200a95c(DAT_0221A9DC, DAT_0221A950.entries, 0x28);
    DAT_0221A950.entries[0].flags = 0;
    DAT_0221A950.entries[1].flags = 0;
    DAT_0221A950.entries[2].flags = 0;
    DAT_0221A950.entries[3].flags = 0;
    DAT_0221A950.entries[4].flags = 0;
}
