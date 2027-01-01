/* sound.c (ov03, 0x02244D20): the sound of the Wi-Fi setup screen (sound.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_system.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

typedef struct {
    u8 archive[0x90]; /* NNSSndArc */
    void *handle; /* 0x90: NNSSndHandle */
    void *data; /* 0x94 */
    Ov03Task *task; /* 0x98 */
} Ov03Sound;

/* 0x02253B54 */
Ov03Sound *MemSnd;

void taskSound(Ov03Task *task, void *arg);

/* 0x02244DE4 DWCi_SNDlInit */
void DWCi_SNDlInit(void)
{
    u32 size;

    MemSnd = DWCi_HEAPlAlloc(sizeof(Ov03Sound), 4);
    MemSnd->data = DWCi_ARClReadEx("sound/sound_data.sdat.l", &size, 32);
    NNS_SndInit();
    NNS_SndArcInitOnMemory(MemSnd->archive, MemSnd->data);
    NNS_SndArcPlayerSetup(0);
    NNS_SndHandleInit(&MemSnd->handle);
    MemSnd->task = DWCi_TSKlForm(0, taskSound, 0, 200);
}

/* 0x02244DB4 DWCi_SNDlEnd */
void DWCi_SNDlEnd(void)
{
    DWCi_TSKlDelete(0, MemSnd->task);
    DWCi_HEAPlFree_(&MemSnd);
}

/* 0x02244D90 DWCi_SNDlPlay */
void DWCi_SNDlPlay(s32 seq)
{
    NNS_SndArcPlayerStartSeqArc(&MemSnd->handle, 0, seq);
}

/* 0x02244D70 DWCi_SNDlSetVolume */
void DWCi_SNDlSetVolume(s32 volume)
{
    NNS_SndPlayerSetVolume(&MemSnd->handle, volume);
}

/* 0x02244D4C DWCi_SNDlSetPitch */
void DWCi_SNDlSetPitch(s32 tracks, s32 pitch)
{
    NNS_SndPlayerSetTrackPitch(&MemSnd->handle, tracks, pitch);
}

/* 0x02244D2C DWCi_SNDlStop */
void DWCi_SNDlStop(void)
{
    NNS_SndPlayerStopSeq(&MemSnd->handle, 0);
}

/* 0x02244D20 taskSound: the task that keeps the sound running */
void taskSound(Ov03Task *task, void *arg)
{
    NNS_SndMain();
}
