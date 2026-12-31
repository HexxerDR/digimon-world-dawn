#include "types.h"
#include "ov02_b.h"

typedef struct ResHdr022514C4 {
    u8 unk0[0x14];
    u16 unk14;
    u8 unk16[4];
    struct {
        u16 start;  /* 0x1A */
        u16 end;    /* 0x1C */
        u16 unk1E;
    } frames[1];
} ResHdr022514C4;

typedef struct AnimEntry022514C4 {
    ResHdr022514C4 *hdr;
    s32 unk4;
    struct {
        u8 unk0[0x14];
        s32 unk14;
    } *unk8;
    u16 frame;     /* 0xC */
    u16 last;      /* 0xE */
} AnimEntry022514C4;

typedef struct Params022514C4 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    Split32 unk14;
} Params022514C4;

extern u16 data_ov02_0226003C;
extern AnimEntry022514C4 data_ov02_0218A98C[];
extern AnimEntry022514C4 data_ov02_0218A90C[];
u32 func_ov02_0225146C(ResHdr022514C4 *res, u16 frame);
s32 func_0200238C(void);
s32 func_02002434(void);
void func_02049F5C(Params022514C4 *p);

void func_ov02_022514C4(void) {
    Params022514C4 p = {0, 0, 0, 0, 0, {0}};
    s32 i;
    s32 n;
    s32 base;
    u32 f;
    ResHdr022514C4 *hdr;
    ResHdr022514C4 *hdr2;

    i = 0;
    n = (s32)data_ov02_0226003C >> 1;
    if (n > 0) {
        do {
            hdr = data_ov02_0218A98C[i].hdr;
            if (hdr != NULL) {
                base = data_ov02_0218A98C[i].unk8->unk14;
                f = func_ov02_0225146C(hdr, data_ov02_0218A98C[i].frame);
                if (f == 0xFFFF) {
                    f = 0;
                    data_ov02_0218A98C[i].frame = 0;
                }
                if (f != data_ov02_0218A98C[i].last) {
                    p.unk4 = base + hdr->frames[f].start * 0x20;
                    p.unk8 = func_0200238C() + hdr->unk14 * 0x20;
                    p.unk14.h.lo = (hdr->frames[f].end - hdr->frames[f].start) * 0x20;
                    func_02049F5C(&p);
                    data_ov02_0218A98C[i].last = f;
                }
                data_ov02_0218A98C[i].frame++;
            }
            i++;
            n = (s32)data_ov02_0226003C >> 1;
        } while (i < n);
    }
    i = 0;
    if (n > 0) {
        do {
            hdr2 = data_ov02_0218A90C[i].hdr;
            if (hdr2 != NULL) {
                base = data_ov02_0218A90C[i].unk8->unk14;
                f = func_ov02_0225146C(hdr2, data_ov02_0218A90C[i].frame);
                if (f == 0xFFFF) {
                    f = 0;
                    data_ov02_0218A90C[i].frame = 0;
                }
                if (f != data_ov02_0218A90C[i].last) {
                    p.unk4 = base + hdr2->frames[f].start * 0x20;
                    p.unk8 = func_02002434() + hdr2->unk14 * 0x20;
                    p.unk14.h.lo = (hdr2->frames[f].end - hdr2->frames[f].start) * 0x20;
                    func_02049F5C(&p);
                    data_ov02_0218A90C[i].last = f;
                }
                data_ov02_0218A90C[i].frame++;
            }
            i++;
        } while (i < ((s32)data_ov02_0226003C >> 1));
    }
    if (data_ov02_0226003C < 0x10) {
        data_ov02_0226003C++;
    }
}
