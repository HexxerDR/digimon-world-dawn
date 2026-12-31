#include "types.h"

/* NitroSDK wm_mp.c: WM_StartMPEx (older version: 0x1c-byte WMMPParam, no mpFreq != 0 test) */

typedef struct WMMPParam_02012038 {
    u32 mask;
    u16 minFrequency;
    u16 frequency;
    u16 maxFrequency;
    u16 unk_0a[6];
    u16 defaultRetryCount;
    u8 minPollBmpMode;
    u8 singlePacketMode;
    u8 ignoreFatalErrorMode;
    u8 reserved[1];
} WMMPParam_02012038;

void sub_02007478(u32, void *, u32);
s32 sub_020120dc(void *, u16 *, u16, u16 *, u16, WMMPParam_02012038 *);

s32 func_arm9_02012038(void *callback, u16 *recvBuf, u16 recvBufSize, u16 *sendBuf, u16 sendBufSize,
                       u16 mpFreq, u16 defaultRetryCount, BOOL minPollBmpMode, BOOL singlePacketMode, BOOL fixFreqMode,
                       BOOL ignoreFatalError)
{
    WMMPParam_02012038 param;

    sub_02007478(0, &param, sizeof(param));
    param.mask = 0x1e03;
    param.minFrequency = mpFreq;
    param.frequency = mpFreq;
    param.defaultRetryCount = defaultRetryCount;
    param.minPollBmpMode = (u8)minPollBmpMode;
    param.singlePacketMode = (u8)singlePacketMode;
    param.ignoreFatalErrorMode = (u8)ignoreFatalError;
    if (fixFreqMode != FALSE) {
        param.mask |= 4;
        param.maxFrequency = mpFreq;
    }
    return sub_020120dc(callback, recvBuf, recvBufSize, sendBuf, sendBufSize, &param);
}
