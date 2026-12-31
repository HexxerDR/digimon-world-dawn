#include "types.h"
#include "ov02_b.h"

typedef struct Params0224F07C {
    u8 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    void *unkC;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
    u16 unk20;
    u16 unk22;
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u8 unk2C;
} Params0224F07C;

void func_ov02_0224F07C(BattleTaskWork *work) {
    PartyDigimon *d;
    Params0224F07C params;
    s32 species;
    s16 *pos;

    switch (work->unk3C) {
    case 1:
        work->unk3C = 2;
        return;
    case 2:
        d = GetPartyDigimon(work->unk48[work->cursor]);
        if (d == NULL) {
            func_ov02_0224F264(work);
            work->unk3C = 0;
            return;
        }
        work->unk40 = d->unk4;
        if (work->unk3D == 0) {
            params.unk0 = work->unk29;
            params.unkC = d;
            params.unk2 = 1;
            params.unk4 = 5;
            params.unk6 = 1;
            params.unk8 = 1;
            params.unk10 = 0;
            params.unk12 = 1;
            params.unk14 = 2;
            params.unk16 = 3;
            params.unk18 = 0;
            params.unk1A = 0;
            params.unk1C = 0;
            params.unk1E = 0;
            params.unk20 = 0;
            params.unk22 = 1;
            params.unk24 = 0;
            params.unk26 = 100;
            params.unk28 = 2;
            params.unk2A = 3;
            params.unk2C = 1;
            func_02069768(0, &params);
            work->unk3D = 1;
        } else {
            func_0206A030(0, d);
            func_021FD258(0, 0x40);
        }
        work->unk3C++;
        work->unk3E = 4;
        return;
    case 3:
        if (work->unk3E > 0) {
            work->unk3E--;
            return;
        }
        species = func_020306DC(work->unk40);
        pos = func_0208020C(species);
        func_021FC7D0(species, pos[1] + 0xC0, pos[2] + pos[2] / 2 + 0xB8, 0, 0, 0, 0, 0, 0x40);
        func_021FD8F4(0, 0x10, 0x40);
        func_021FEC18(0, 3, 0x40);
        work->unk3C = 0;
    }
}
