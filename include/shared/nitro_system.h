/* Functions of NitroSystem that the game calls: heaps, 2D graphics files, sound. */
#ifndef SHARED_NITRO_SYSTEM_H
#define SHARED_NITRO_SYSTEM_H
#include "types.h"

/* ---- functions, by the file that defines them ---- */

/* lib/nnsys/snd/main.c */
void NNS_SndInit(void);
void NNS_SndMain(void);

/* lib/nnsys/snd/player.c */
/* handle: one word */
void NNS_SndPlayerStopSeq(void *handle, s32 fadeFrame);
void NNS_SndPlayerPauseAll(s32 flag);
void NNS_SndHandleInit(void *handle);

/* lib/nnsys/snd/sndarc.c */
void NNS_SndArcInit(void *archive, const void *path, s32 heap, s32 loadSymbol);

/* lib/nnsys/snd/heap.c */
/* The game keeps the handles of these heaps and of those of expheap.c in an s32 */
s32 NNS_SndHeapCreate(void *start, u32 size);
s32 NNS_SndHeapSaveState(s32 heap);
void NNS_SndHeapLoadState(s32 heap, s32 level);

/* lib/nnsys/snd/sndarc_loader.c */
s32 NNS_SndArcLoadSeq(s32 seqNo, s32 heap);
s32 NNS_SndArcLoadSeqArc(s32 seqArcNo, s32 heap);
s32 NNS_SndArcLoadBank(s32 bankNo, s32 heap);

/* lib/nnsys/snd/sndarc_player.c */
s32 NNS_SndArcPlayerSetup(s32 heap);
s32 NNS_SndArcPlayerStartSeq(void *handle, s32 seqNo);
s32 NNS_SndArcPlayerStartSeqArc(void *handle, s32 seqArcNo, s32 index);

/* lib/nnsys/snd/sndarc_stream.c */
void NNS_SndArcStrmInit(s32 priority, s32 heap);

/* lib/nnsys/fnd/expheap.c */
s32 NNS_FndCreateExpHeapEx(void *start, u32 size, u32 flags);
void *NNS_FndAllocFromExpHeapEx(s32 heap, u32 size, s32 align);
void NNS_FndFreeToExpHeap(s32 heap, void *block);
u32 NNS_FndGetTotalFreeSizeForExpHeap(s32 heap);

/* lib/nnsys/g2d/load/g2d_NAN_load.c */
/* NNS_G2dGetUnpacked...: file in memory, address of the pointer that receives the unpacked block. They return 1 or 0 */
s32 NNS_G2dGetUnpackedAnimBank(void *file, void *out);
const void *NNS_G2dGetAnimSequenceByIdx(const void *bank, u16 idx);

/* lib/nnsys/g2d/load/g2d_NOB_load.c */
s32 NNS_G2dGetUnpackedCellBank(void *file, void *out);

/* lib/nnsys/g2d/load/g2d_NCG_load.c */
s32 NNS_G2dGetUnpackedCharacterData(void *file, void *out);
s32 NNS_G2dGetUnpackedBGCharacterData(void *file, void *out);

/* lib/nnsys/g2d/load/g2d_NCL_load.c */
s32 NNS_G2dGetUnpackedPaletteData(void *file, void *out);
s32 NNS_G2dGetUnpackedPaletteCompressInfo(void *file, void *out);

/* lib/nnsys/g2d/load/g2d_NSC_load.c */
s32 NNS_G2dGetUnpackedScreenData(void *file, void *out);

/* lib/nnsys/g2d/g2d_CellAnimation.c */
void NNS_G2dInitCellAnimation(void *anim, const void *seq, const void *bank);
void NNS_G2dSetCellAnimationSequence(void *anim, const void *seq);
void NNS_G2dSetCellAnimationCurrentFrame(void *anim, u16 frame);

#endif
