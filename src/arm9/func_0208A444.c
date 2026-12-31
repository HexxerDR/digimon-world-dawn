#include "types.h"

void func_020075BC(u8 *src, u8 *dst, s32 n);
s32 func_020850C0(u8 *a, u8 *b, s32 n);

extern u8 data_021291B4[];
extern u8 data_021F3444;

// Template: send_packet (pokebw2 cps.c:536); the ROM calls a 3-argument sender, so the listing wins
void func_arm9_0208A444(u8 *frame, u32 len, u8 *data, u32 dataLen)
{
    if (frame + len != data) {
        func_020075BC(data, frame + len, dataLen);
    }
    func_020075BC(data_021291B4, frame + 6, 6);
    data_021F3444 = func_020850C0(frame, frame + 6, len + dataLen - 6) < 0;
}
