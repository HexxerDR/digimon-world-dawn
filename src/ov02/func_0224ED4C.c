#include "types.h"
#include "ov02_b.h"

typedef struct Equip0224ED4C {
    u8 unk0[4];
    u16 id;   /* 0x4 */
} Equip0224ED4C;

/* Snapshot of up to 3 party Digimon (written to work->out). */
typedef struct PartySnapshot {
    s32 uids[5];               /* 0x000 */
    PartyDigimon party[3];     /* 0x014 */
    u16 equip0[3];             /* 0x440 */
    u16 equip1[3];             /* 0x446 */
    u16 equip2[3];             /* 0x44C */
} PartySnapshot;

typedef struct Work0224ED4C {
    u8 unk0[0x21];
    u8 done;                   /* 0x21 */
    u8 unk22[0x48 - 0x22];
    s32 uids[5];               /* 0x48 */
    u8 unk5C[0x78 - 0x5C];
    PartySnapshot *out;        /* 0x78 */
} Work0224ED4C;

void func_ov02_0224ED4C(Work0224ED4C *work) {
    PartyDigimon blank;
    s32 i;
    u8 n = 0;
    Equip0224ED4C *e;
    for (i = 0; i < 5; i++) {
        work->out->uids[i] = work->uids[i];
        if (work->uids[i] != 0) {
            MemCopy(&work->out->party[n], GetPartyDigimon(work->uids[i]), sizeof(PartyDigimon));
            e = func_0205F190(work->uids[i], 0);
            if (e != NULL) {
                work->out->equip0[n] = e->id;
            } else {
                work->out->equip0[n] = 0xFFFF;
            }
            e = func_0205F190(work->uids[i], 1);
            if (e != NULL) {
                work->out->equip1[n] = e->id;
            } else {
                work->out->equip1[n] = 0xFFFF;
            }
            e = func_0205F190(work->uids[i], 2);
            if (e != NULL) {
                work->out->equip2[n] = e->id;
            } else {
                work->out->equip2[n] = 0xFFFF;
            }
            n++;
        }
    }
    blank.unk0 = 0;
    for (i = n; i < 3; i++) {
        MemCopy(&work->out->party[i], &blank, sizeof(PartyDigimon));
        work->out->equip0[i] = 0xFFFF;
        work->out->equip1[i] = 0xFFFF;
        work->out->equip2[i] = 0xFFFF;
    }
    work->done = 1;
}
