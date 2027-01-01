/* arm9 0x02080B0C-0x02080B84, 2 functions: start of the sound. No compiler flag. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "shared/nitro_system.h"
#include "shared/sound.h"

enum {
    SOUND_HEAP_SIZE = 0x5F000,
    SOUND_STREAM_PRIORITY = 10          /* of the SDK's thread that reads the streams */
};

/* The functions reach the variables from 0x0218EA78, the start of the .bss. 0x020497B0 loads 0x0218EA7C by its own address, so the
 * sound heap's handle is a variable of its own, and the words in front of it and behind it are two others. No function of the ROM
 * reads them; only their place is known. The compiler sorts by size and puts the second of three equal ones first. */
/* 0x0218EA7C handle of the sound heap */
s32 gSoundHeap = 0;
/* 0x0218EA78 nothing reads it */
s32 gUnusedSoundWord1 = 0;
/* 0x0218EA80 nothing reads it */
s32 gUnusedSoundWord2 = 0;
/* the uninitialised ones are defined from the highest address down */
/* 0x0218EB14 memory of the sound heap */
static u8 sSoundHeapMemory[SOUND_HEAP_SIZE];
/* 0x0218EA84 sound archive object (NNSSndArc: NNS_SndArcInit gets it) */
static u8 sSoundArchive[0x90];

/* 0x02080B0C Starts the sound library, makes the sound heap and opens the game's sound archive */
void Sound_Init(void)
{
    s32 heap;

    NNS_SndInit();
    heap = NNS_SndHeapCreate(sSoundHeapMemory, sizeof(sSoundHeapMemory));
    gSoundHeap = heap;
    NNS_SndArcInit(sSoundArchive, "/dat/snd/sound_data.sdat", heap, 0);
    if (NNS_SndArcPlayerSetup(gSoundHeap) == 0) {
        OS_Terminate();
    }
    NNS_SndArcStrmInit(SOUND_STREAM_PRIORITY,gSoundHeap);
}

/* 0x02080B78 The task that keeps the sound library running, once per frame */
void Sound_Task(void)
{
    NNS_SndMain();
}
