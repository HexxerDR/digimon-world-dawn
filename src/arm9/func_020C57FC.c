/* NitroSystem snd/sndarc_stream.c MakeWaveData (source form as in refs/ntrtwl) */
#include "types.h"

#define STRM_CHANNEL_MAX 6
#define STRM_FORMAT_PCM8 0
#define STRM_FORMAT_PCM16 1
#define STRM_FORMAT_ADPCM 2

/* NitroSystem snd: format of the stream buffer handed to the callback */
typedef enum {
    NNS_SND_STRM_FORMAT_PCM8,
    NNS_SND_STRM_FORMAT_PCM16
} NNSSndStrmFormat;

typedef struct AdpcmState {
    s16 prevSample;
    u8 prevIndex;
    u8 padding;
} AdpcmState;

typedef struct NNSSndStrmPlayer {
    u8 stream_file[0xc0];
    struct {
        u8 format;
        u8 loopFlag;
        u8 numChannels;
        u8 pad_;
        u16 sampleRate;
        u16 timer;
        u32 loopStart;
        u32 loopEnd;
        u32 dataOffset;
        u32 numBlocks;
        u32 blockSize;
        u32 blockSamples;
        u32 lastBlockSize;
        u32 lastBlockSamples;
    } info;                                 /* 0x0c0 */
    u8 fader[0x10];
    AdpcmState adpcmState[STRM_CHANNEL_MAX]; /* 0x0f8 */
    BOOL activeFlag : 1;                    /* 0x110 */
    BOOL playFlag : 1;
    BOOL startFlag : 1;
    BOOL fadeOutFlag : 1;
    BOOL dirtyFlag : 1;
    BOOL finishFlag : 1;
    BOOL monoFlag : 1;
    volatile int finishCounter;             /* 0x114 */
    volatile BOOL prepareFlag;              /* 0x118 */
    volatile int commandCount;
    int allocChannelCount;
    u8 numChannels;
    u8 padding;
    u8 chNoList[STRM_CHANNEL_MAX];
    void *buffer;
    u32 bufSize;
    void (*strmCallback)(s32 status, int numChannels, void *buffer[], u32 len, s32 format, void *arg); /* 0x134 */
    void *strmCallbackArg;
    void *sndArcStrmCallback;               /* 0x13c */
    void *sndArcStrmCallbackArg;
    int strmNo;
    int playerNo;
    void *handle;
    int prio;
    int initVolume;
    int extVolume;
    u32 curSample;                          /* 0x15c */
    void *openStreamFunc;
    void *closeStreamFunc;
    s32 (*readStreamFunc)(struct NNSSndStrmPlayer *player, void *dest, u32 size, u32 offset); /* 0x168 */
    void *cancelStreamFunc;
} NNSSndStrmPlayer;

typedef struct LoadCommand {
    void *link[2];
    NNSSndStrmPlayer *player;               /* 0x08 */
    s32 status;
    int numChannels;
    void *buffer[STRM_CHANNEL_MAX];         /* 0x14 */
    u32 bufLen;                             /* 0x2c */
} LoadCommand;

extern const s8 data_0211BC90[16];          /* cAdpcmIndexTable */
extern const s16 data_0211BCA0[89];         /* cAdpcmStepSizeTable */
extern u8 *data_021F6DA0;                   /* sDecodeBuffer */
extern u8 data_021F6DB0[];                  /* sDecodeBufferMutex */

#define cAdpcmIndexTable data_0211BC90
#define cAdpcmStepSizeTable data_0211BCA0
#define sDecodeBuffer data_021F6DA0
#define sDecodeBufferMutex data_021F6DB0

extern void sub_02007528(void *dest, u8 data, u32 size);       /* MI_CpuFill8 */
extern void sub_020075BC(const void *src, void *dest, u32 size); /* MI_CpuCopy8 */
extern void sub_02005B98(void *mutex);                         /* OS_LockMutex */
extern void sub_02005B28(void *mutex);                         /* OS_UnlockMutex */
extern void sub_02005CE4(void *p, u32 size);                   /* DC_FlushRange */
extern void sub_020C608C(NNSSndStrmPlayer *player);            /* OnDataEnd */

#define MI_CpuClear8(dest, size) sub_02007528(dest, 0, size)
#define MI_CpuCopy8 sub_020075BC
#define OS_LockMutex(m) sub_02005B98(sDecodeBufferMutex)
#define OS_UnlockMutex(m) sub_02005B28(sDecodeBufferMutex)
#define DC_FlushRange sub_02005CE4
#define OnDataEnd sub_020C608C
static inline s16 DecodeAdpcm (int code, AdpcmState * state)
{
    int step;
    int sample;
    int index;
    int d;

    sample = state->prevSample;
    index = state->prevIndex;

    step = cAdpcmStepSizeTable[ index ];

    d = step >> 3;
    if (code & 4) d += step;
    if (code & 2) d += step >> 1;
    if (code & 1) d += step >> 2;

    if (code & 8) {
        sample -= d;
        if (sample < -32768) sample = -32768;
    } else {
        sample += d;
        if (sample > 32767) sample = 32767;
    }

    index += cAdpcmIndexTable[ code ];

    if (index < 0) index = 0;
    else if (index > 89 - 1) index = 89 - 1;

    state->prevSample = (s16)sample;
    state->prevIndex = (u8)index;

    return (s16)sample;
}

void func_arm9_020C57FC(LoadCommand *command)
{
    NNSSndStrmPlayer * player = command->player;
    BOOL loopFlag;
    u32 destOffset;
    u32 restSize;
    u32 blockNo;
    u32 blockSize;
    u32 blockSamples;
    u32 blockOffsetSample;
    u32 blockOffset;
    u32 offset;
    u32 samples;
    u32 size;
    u32 readSize;
    int ch;

    if (player->finishFlag && player->finishCounter > 0) {
        player->finishCounter--;
    }

    destOffset = 0;

    restSize = command->bufLen;
    while (restSize > 0) {
        if (player->finishFlag) {
            for (ch = 0; ch < command->numChannels; ch++) {
                MI_CpuClear8((u8 *)(command->buffer[ ch ]) + destOffset, restSize);
            }
            break;
        }

        blockNo = player->curSample / player->info.blockSamples;

        if (blockNo < player->info.numBlocks - 1) {
            blockSize = player->info.blockSize;
            blockSamples = player->info.blockSamples;
        } else {
            blockSize = player->info.lastBlockSize;
            blockSamples = player->info.lastBlockSamples;
        }

        blockOffsetSample = player->curSample;
        blockOffsetSample -= blockNo * player->info.blockSamples;

        samples = restSize;
        if (player->info.format != STRM_FORMAT_PCM8) {
        
            samples >>= 1;
        }

        if (player->dirtyFlag) {
            if (blockOffsetSample == 0) {
                player->dirtyFlag = FALSE;
            } else {
                samples = blockOffsetSample;
                blockOffsetSample = 0;
            }
        }

        loopFlag = FALSE;
        if (blockOffsetSample + samples >= blockSamples) {
            samples = blockSamples - blockOffsetSample;

            if (blockNo >= player->info.numBlocks - 1) {
                if (player->info.loopFlag) {
                    loopFlag = TRUE;
                } else {
                    player->finishFlag = TRUE;
                }
            }
        }

        blockOffset = blockOffsetSample;
        size = samples;
        switch (player->info.format) {
        case STRM_FORMAT_PCM8:
            readSize = size;
            break;
        case STRM_FORMAT_PCM16:
            blockOffset <<= 1;
            size <<= 1;
            readSize = size;
            break;
        case STRM_FORMAT_ADPCM: {
            u32 endSample = blockOffsetSample + samples;
            blockOffset >>= 1;
            endSample++; endSample >>= 1;
            readSize = endSample - blockOffset;
            if (blockOffsetSample == 0) {
                readSize += sizeof(AdpcmState);
            } else {
                blockOffset += sizeof(AdpcmState);
            }
            size <<= 1;

            break;
        }
        }

        offset = blockOffset;
        offset += blockNo * player->info.blockSize * player->info.numChannels;
        offset += player->info.dataOffset;

        for (ch = 0; ch < command->numChannels; ch++) {
            void * dest;
            void * read_dest;

            dest = read_dest = (u8 *)(command->buffer[ ch ]) + destOffset;

            if (ch < player->info.numChannels) {
                s32 resultSize;

                if (player->info.format == STRM_FORMAT_ADPCM) {
                    OS_LockMutex(&sDecodeBufferMutex);
                    read_dest = sDecodeBuffer;
                }

                resultSize = player->readStreamFunc(
                    player,
                    read_dest,
                    readSize,
                    offset + ch * blockSize
                    );

                if (resultSize != readSize) {
                    size = 0;
                    samples = 0;
                    loopFlag = FALSE;
                    player->finishFlag = TRUE;
                    if (player->info.format == STRM_FORMAT_ADPCM) {
                        OS_UnlockMutex(&sDecodeBufferMutex);
                    }
                    break;
                }

                if (player->info.format == STRM_FORMAT_ADPCM) {
                    AdpcmState * state = &player->adpcmState[ ch ];
                    u8 * srcp = sDecodeBuffer;
                    s16 * destp = dest;
                    u32 i;
                    u32 end;

                    if (blockOffsetSample == 0) {
                        *state = *((AdpcmState *)srcp)++;
                    }

                    end = blockOffsetSample + samples;

                    i = blockOffsetSample;
                    if (i & 0x01) {
                        *destp++ = DecodeAdpcm((*srcp >> 4) & 0x0f, state); i++;
                        srcp++;
                    }
                    while (i < (end & ~0x01)) {
                        *destp++ = DecodeAdpcm(*srcp & 0x0f, state); i++;
                        *destp++ = DecodeAdpcm((*srcp >> 4) & 0x0f, state); i++;
                        srcp++;
                    }
                    if (i < end) {
                        *destp++ = DecodeAdpcm(*srcp & 0x0f, state); i++;
                    }
                    OS_UnlockMutex(&sDecodeBufferMutex);
                }
            } else {
                if (player->monoFlag) {
                    MI_CpuClear8(dest, size);
                } else {
                    MI_CpuCopy8((u8 *)(command->buffer[ 0 ]) + destOffset, dest, size);
                }
            }
        }

        if (player->dirtyFlag) {
            player->dirtyFlag = FALSE;
            continue;
        }

        if (loopFlag) {
            player->curSample = player->info.loopStart;
        } else {
            player->curSample += samples;
        }

        destOffset += size;

        restSize -= size;

        if (player->finishFlag && player->sndArcStrmCallback) {
            OnDataEnd(player);
        }
    }

    if (player->strmCallback != NULL) {
        player->strmCallback(
            command->status,
            command->numChannels,
            command->buffer,
            command->bufLen,
            player->info.format == STRM_FORMAT_PCM8 ? NNS_SND_STRM_FORMAT_PCM8 : NNS_SND_STRM_FORMAT_PCM16,
            player->strmCallbackArg
            );
    }

    for (ch = 0; ch < command->numChannels; ch++) {
        DC_FlushRange(command->buffer[ ch ], command->bufLen);
    }

    if (command->status == 0) {
        player->prepareFlag = TRUE;
    }
}




