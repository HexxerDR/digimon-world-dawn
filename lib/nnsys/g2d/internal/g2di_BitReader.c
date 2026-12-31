/* NitroSystem g2d: bit reader of the glyph data (020C9F40).
 * Public code: ntrtwl, NitroSystem/libraries/g2d/src/internal/g2di_BitReader.c. Unchanged. */
#include <nnsys/g2d/g2d_config.h>

#include "g2di_BitReader.h"

static NNS_G2D_INLINE void BitReaderReload (NNSiG2dBitReader * reader)
{
    reader->bits = *(reader->src)++;
    reader->availableBits = 8;
}

u32 NNSi_G2dBitReaderRead (NNSiG2dBitReader * reader, int nBits)
{
    u32 val = reader->bits;
    int nAvlBits = reader->availableBits;

    SDK_ASSERT(nBits <= 8);

    if (nAvlBits < nBits) {
        int lack = nBits - nAvlBits;
        val <<= lack;
        BitReaderReload(reader);
        val |= NNSi_G2dBitReaderRead(reader, lack);
    } else {
        val >>= (nAvlBits - nBits);
        reader->availableBits = (s8)(nAvlBits - nBits);
    }

    val &= 0xFF >> (8 - nBits);
    return val;
}
