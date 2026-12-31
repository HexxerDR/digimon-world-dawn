#include "types.h"

/* newer-version name: DWCi_MOVFinalize */

typedef struct {
    u8 unk_000[0xa90];
    u8 state;
    u8 unk_a91[7];
    u32 unk_a98;
    u8 unk_a9c[0x10];
    u8 unk_aac;
} Ov03SysWork;

extern Ov03SysWork *data_02253B8C;

void sub_020165b4(void);

BOOL func_ov03_02249C68(void)
{
    u8 st;

    st = data_02253B8C->state;
    if (st == 1 || st == 0x14 || st == 0x17 || st == 0x1a || st == 0x1d) {
        data_02253B8C->state = 0x22;
        data_02253B8C->unk_aac = 0;
        return 1;
    }
    if (st == 4 || st == 5 || st == 6 || st == 0xd) {
        if (st == 4 && data_02253B8C->unk_a98 < 6) {
            return 0;
        }
        sub_020165b4();
        data_02253B8C->state = 0x10;
        data_02253B8C->unk_aac = 2;
        return 1;
    }
    if ((u8)(st + 0xf7) <= 1) {
        data_02253B8C->state = 0x20;
        return 1;
    }
    if (st == 0xc) {
        data_02253B8C->state = 0x22;
        return 1;
    }
    /* The ROM tests state 2 here although both ways return 0 (cmp #2; moveq r0, #0; movne r0, #0), and an
       older release of this library has the same test. The goto is a guess: it keeps the test, but nothing
       shows how the original wrote it. */
    if (st != 2) {
        goto fail;
    }
    return 0;
fail:
    return 0;
}
