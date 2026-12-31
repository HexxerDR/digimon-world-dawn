#include "types.h"

/* NitroSystem g2d_Animation.c, NNS_G2dTickAnimCtrl (an older version, without pActiveCurrent) */

#define FX32_ONE 0x1000

typedef enum {
    NNS_G2D_ANMCALLBACKTYPE_NONE = 0x0,
    NNS_G2D_ANMCALLBACKTYPE_LAST_FRM,
    NNS_G2D_ANMCALLBACKTYPE_SPEC_FRM,
    NNS_G2D_ANMCALLBACKTYPE_EVER_FRM,
    AnmCallbackType_MAX
} NNSG2dAnmCallbackType;

typedef struct {
    void *pContent;
    u16 frames;
    u16 pad16;
} NNSG2dAnimFrame;

typedef struct {
    u16 numFrames;
    u16 loopStartFrameIdx;
    u32 animType;
    s32 playMode;
    NNSG2dAnimFrame *pAnmFrameArray;
} NNSG2dAnimSequence;

typedef struct {
    NNSG2dAnmCallbackType type;
    u32 param;
    void (*pFunc)(u32, s32);
    u16 frameIdx;
} NNSG2dCallBackFunctor;

typedef struct {
    const NNSG2dAnimFrame *pCurrent;        /* 0x00 */
    BOOL bReverse;
    BOOL bActive;
    s32 currentTime;
    s32 speed;
    s32 overriddenPlayMode;
    const NNSG2dAnimSequence *pAnimSequence; /* 0x18 */
    NNSG2dCallBackFunctor callbackFunctor;  /* 0x1c */
} NNSG2dAnimController;

s32 sub_02019ac8(s32);
void sub_020c7ec8(NNSG2dAnimController *);

static inline s32 FX_Mul(s32 v1, s32 v2)
{
    return (s32)(((long long)v1 * v2 + 0x800LL) >> 12);
}

static inline const NNSG2dAnimFrame *GetFrameEnd_(const NNSG2dAnimSequence *pSequence)
{
    return pSequence->pAnmFrameArray + (pSequence->numFrames);
}

static inline const NNSG2dAnimFrame *GetFrameLoopBegin_(const NNSG2dAnimSequence *pSequence)
{
    return pSequence->pAnmFrameArray + pSequence->loopStartFrameIdx;
}

static inline u16 GetCurrentFrameIdx_(const NNSG2dAnimController *pAnimCtrl)
{
    return (u16)(((u32)pAnimCtrl->pCurrent - (u32)pAnimCtrl->pAnimSequence->pAnmFrameArray)
                 / sizeof(NNSG2dAnimFrame));
}

static inline BOOL IsAnimCtrlMovingForward_(const NNSG2dAnimController *pAnimCtrl)
{
    return (pAnimCtrl->speed > 0) ^ (pAnimCtrl->bReverse) ? TRUE : FALSE;
}

static inline BOOL ShouldAnmCtrlMoveNext_(NNSG2dAnimController *pAnimCtrl)
{
    if (pAnimCtrl->bActive &&
        (pAnimCtrl->currentTime >= FX32_ONE * (int)pAnimCtrl->pCurrent->frames)) {
        return TRUE;
    }

    return FALSE;
}

static inline void CallbackFuncHandling_(const NNSG2dCallBackFunctor *pFunctor, u16 currentFrameIdx)
{
    switch (pFunctor->type) {
    case NNS_G2D_ANMCALLBACKTYPE_SPEC_FRM:
        if (currentFrameIdx == pFunctor->frameIdx) {
            (*pFunctor->pFunc)(pFunctor->param, currentFrameIdx);
        }
        break;

    case NNS_G2D_ANMCALLBACKTYPE_EVER_FRM:
        (*pFunctor->pFunc)(pFunctor->param, currentFrameIdx);
        break;
    }
}

static inline BOOL IsReachStartEdge_(const NNSG2dAnimController *pAnimCtrl, const NNSG2dAnimFrame *pFrame)
{
    return (pFrame <= (GetFrameLoopBegin_(pAnimCtrl->pAnimSequence) - 1)) ? TRUE : FALSE;
}

static inline BOOL IsReachEdge_(const NNSG2dAnimController *pAnimCtrl, const NNSG2dAnimFrame *pFrame)
{
    if (IsAnimCtrlMovingForward_(pAnimCtrl)) {
        return (pFrame >= GetFrameEnd_(pAnimCtrl->pAnimSequence)) ? TRUE : FALSE;
    } else {
        return IsReachStartEdge_(pAnimCtrl, pFrame);
    }
}

static inline void MoveNext_(NNSG2dAnimController *pAnimCtrl)
{
    if (IsAnimCtrlMovingForward_(pAnimCtrl)) {
        pAnimCtrl->pCurrent++;
    } else {
        pAnimCtrl->pCurrent--;
    }
}

BOOL func_arm9_020C7CE4(NNSG2dAnimController *pAnimCtrl, s32 frames)
{
    BOOL bChangeFrame = FALSE;

    if (pAnimCtrl->bActive != TRUE) {
        return FALSE;
    }

    pAnimCtrl->currentTime += sub_02019ac8(FX_Mul(pAnimCtrl->speed, frames));

    while (ShouldAnmCtrlMoveNext_(pAnimCtrl)) {
        bChangeFrame = TRUE;

        pAnimCtrl->currentTime -= FX32_ONE * (int)pAnimCtrl->pCurrent->frames;
        MoveNext_(pAnimCtrl);

        if (IsReachEdge_(pAnimCtrl, pAnimCtrl->pCurrent)) {
            sub_020c7ec8(pAnimCtrl);
        }

        if (pAnimCtrl->callbackFunctor.type != NNS_G2D_ANMCALLBACKTYPE_NONE) {
            CallbackFuncHandling_(&pAnimCtrl->callbackFunctor, GetCurrentFrameIdx_(pAnimCtrl));
        }
    }
    return bChangeFrame;
}
