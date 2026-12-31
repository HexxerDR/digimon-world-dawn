#include "types.h"
#include "ov02_b.h"

typedef struct Party02250420 {
    s32 slot[5];
    u8 unk14[0x440 - 0x14];
    u16 unk440[3];
    u16 unk446[3];
    u16 unk44C[3];
} Party02250420;

typedef struct Work02250420 {
    u8 unk0[0x20];
    u8 unk20;
    u8 unk21[0x70 - 0x21];
    s32 unk70;
    s32 unk74;
    s32 unk78;
    Party02250420 *unk7C;
    u8 *unk80;
    u8 *unk84;
} Work02250420;

void func_0204F208(s32 a);
void func_0204F25C(s32 a);
void func_0204D044(s32 a);
void func_02053DBC(void);
void func_02053E34(void *p);
void func_02053EAC(s8 a, void *p);
void func_02053F00(s32 a, u16 b);
void func_02053F78(s32 a, u16 b);
void func_02053FF0(s32 a, u16 b);
void func_02054040(s32 a, u8 b);
void func_020807CC(void);
void func_020C6D28(void *heap, s32 p);
extern void *data_0218EA0C;

void func_ov02_02250420(BattleTaskWork *w0) {
    Work02250420 *work = (Work02250420 *)w0;
    s32 i;
    u8 n;
    s32 p;

    func_0204F208(2);
    func_0204F208(1);
    func_0204F208(4);
    func_0204F208(5);
    func_0204F25C(2);
    func_0204F25C(1);
    func_0204F25C(4);
    func_0204F25C(5);
    func_0204F25C(1);
    func_0204F25C(4);
    func_0204F25C(5);
    func_0203D3DC();
    func_0204D030(-1);
    func_0204D044(-1);
    if (work->unk20 == 1) {
        func_02053DBC();
        func_02053E34(work->unk7C);
        n = 0;
        for (i = 0; i < 5; i++) {
            if (work->unk7C->slot[i] != 0) {
                func_02053EAC(n, (u8 *)work->unk7C + 0x14 + n * 0x164);
                func_02053F00(work->unk7C->slot[i], work->unk7C->unk440[n]);
                func_02053F78(work->unk7C->slot[i], work->unk7C->unk446[n]);
                func_02053FF0(work->unk7C->slot[i], work->unk7C->unk44C[n]);
                n++;
            }
        }
    }
    func_02054040(0, *work->unk80);
    func_02054040(1, *work->unk84);
    func_0205B38C();
    p = work->unk70;
    if (p != 0) {
        func_020807CC();
    }
    func_020C6D28(data_0218EA0C, p);
    p = work->unk74;
    if (p != 0) {
        func_020807CC();
    }
    func_020C6D28(data_0218EA0C, p);
    p = work->unk78;
    if (p != 0) {
        func_020807CC();
    }
    func_020C6D28(data_0218EA0C, p);
    p = (s32)work->unk7C;
    if (p != 0) {
        func_020807CC();
    }
    func_020C6D28(data_0218EA0C, p);
    p = (s32)work->unk80;
    if (p != 0) {
        func_020807CC();
    }
    func_020C6D28(data_0218EA0C, p);
    p = (s32)work->unk84;
    if (p != 0) {
        func_020807CC();
    }
    func_020C6D28(data_0218EA0C, p);
    data_ov02_0225ED18.unk1[0] = work->unk20;
}
