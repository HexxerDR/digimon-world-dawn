#include "types.h"

/* NitroSystem g2d_CellAnimation.c, ApplyCurrentAnimResult_ (an older version, without pActiveCurrent) */

#define NNS_G2D_SRTCONTROLTYPE_SRT 1
#define NNS_G2D_INVALID_CELL_TRANSFER_STATE_HANDLE (u32)0xFFFFFFFF

typedef enum {
    NNS_G2D_ANIMELEMENT_INDEX = 0x0,
    NNS_G2D_ANIMELEMENT_INDEX_SRT,
    NNS_G2D_ANIMELEMENT_INDEX_T,
    NNS_G2D_ANIMELEMENT_MAX
} NNSG2dAnimationElement;

typedef struct {
    u16 index;
    u16 rotZ;
    s32 sx;
    s32 sy;
    s16 px;
    s16 py;
} NNSG2dAnimDataSRT;

typedef struct {
    u16 index;
    u16 pad_;
    s16 px;
    s16 py;
} NNSG2dAnimDataT;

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
    s32 type;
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

typedef struct {
    u32 srcDataOffset;
    u32 szByte;
} NNSG2dCellVramTransferData;

typedef struct {
    u32 szByteMax;
    NNSG2dCellVramTransferData *pCellTransferDataArray;
} NNSG2dVramTransferData;

typedef struct {
    u16 numCells;
    u16 cellBankAttr;
    void *pCellDataArrayHead;
    s32 mappingMode;
    NNSG2dVramTransferData *pVramTransferData; /* 0x0c */
} NNSG2dCellDataBank;

typedef struct {
    NNSG2dAnimController animCtrl;          /* 0x00 */
    const void *pCurrentCell;               /* 0x2c */
    const NNSG2dCellDataBank *pCellDataBank; /* 0x30 */
    u32 cellTransferStateHandle;            /* 0x34 */
    u8 srtCtrl[0x18];                       /* 0x38 */
} NNSG2dCellAnimation;

void *sub_020c7e98(NNSG2dAnimController *);
const void *sub_020c78f0(const NNSG2dCellDataBank *, u16);
void sub_020c801c(void *, s32);
void sub_020c8068(void *, s16, s16);
void sub_020c802c(void *, s32, s32);
void sub_020c804c(void *, u16);
void sub_020c8228(u32, u32, u32);

static inline NNSG2dAnimationElement NNSi_G2dGetAnimSequenceElementType(u32 animType)
{
    return (NNSG2dAnimationElement)(animType & 0xFF);
}

static inline BOOL NNS_G2dCellDataBankHasVramTransferData(const NNSG2dCellDataBank *pCellBank)
{
    return (BOOL)(pCellBank->pVramTransferData != NULL);
}

static inline BOOL NNSi_G2dIsCellAnimVramTransferHandleValid(const NNSG2dCellAnimation *pCellAnim)
{
    return (BOOL)(pCellAnim->cellTransferStateHandle != NNS_G2D_INVALID_CELL_TRANSFER_STATE_HANDLE);
}

static inline const NNSG2dCellVramTransferData *NNSi_G2dGetCellVramTransferData(const NNSG2dCellDataBank *pCellBank, u16 cellIdx)
{
    const NNSG2dVramTransferData *pTransferData = pCellBank->pVramTransferData;
    return &pTransferData->pCellTransferDataArray[cellIdx];
}

void func_arm9_020C8114(NNSG2dCellAnimation *pCellAnim)
{
    const NNSG2dAnimDataSRT *pAnimResult = NULL;
    const NNSG2dCellDataBank *pCellBank = NULL;

    if (pCellAnim->animCtrl.pCurrent->frames == 0) {
        return;
    }
    pAnimResult = (const NNSG2dAnimDataSRT *)sub_020c7e98(&pCellAnim->animCtrl);
    pCellBank = pCellAnim->pCellDataBank;

    pCellAnim->pCurrentCell = sub_020c78f0(pCellBank, pAnimResult->index);

    {
        const NNSG2dAnimationElement elemType = NNSi_G2dGetAnimSequenceElementType(pCellAnim->animCtrl.pAnimSequence->animType);
        sub_020c801c(&pCellAnim->srtCtrl, NNS_G2D_SRTCONTROLTYPE_SRT);

        if (elemType != NNS_G2D_ANIMELEMENT_INDEX) {
            if (elemType == NNS_G2D_ANIMELEMENT_INDEX_T) {
                const NNSG2dAnimDataT *pAnmResT = (const NNSG2dAnimDataT *)pAnimResult;
                sub_020c8068(&pCellAnim->srtCtrl, pAnmResT->px, pAnmResT->py);
            } else {
                sub_020c802c(&pCellAnim->srtCtrl, pAnimResult->sx, pAnimResult->sy);
                sub_020c804c(&pCellAnim->srtCtrl, pAnimResult->rotZ);
                sub_020c8068(&pCellAnim->srtCtrl, pAnimResult->px, pAnimResult->py);
            }
        }
    }

    if (NNS_G2dCellDataBankHasVramTransferData(pCellBank) &&
        NNSi_G2dIsCellAnimVramTransferHandleValid(pCellAnim)) {
        const NNSG2dCellVramTransferData *pCellTransferData = NNSi_G2dGetCellVramTransferData(pCellBank, pAnimResult->index);

        sub_020c8228(pCellAnim->cellTransferStateHandle,
                     pCellTransferData->srcDataOffset,
                     pCellTransferData->szByte);
    }
}
