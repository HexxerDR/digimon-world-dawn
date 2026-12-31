/* Pictochat of the NitroSDK: does a parent that was found belong to Pictochat (libcht, pictocatch.h names it). Our own C;
 * the public project (ntrtwl) has this library only as a finished object, its headers are used here.
 * buf is volatile: the ROM reads its first word again from the stack for the second comparison (020197D0, 020197E0). */
#include <nitro.h>
#include <nitro/cht/ARM9/pictocatch.h>

#define PICTOCHAT_MAGIC     0x2348
#define PICTOCHAT_MAGIC_2   0xBD8A
#define PICTOCHAT_VERSION   4

BOOL CHT_IsPictochatParent (const WMBssDesc * pWmBssDesc)
{
	volatile u16 buf[4];

	if (pWmBssDesc == NULL) {
		return FALSE;
	}

	if (pWmBssDesc->gameInfoLength == 0) {
		return FALSE;
	}

	MI_CpuCopy8(pWmBssDesc->gameInfo.userGameInfo, (void *)buf, sizeof(buf));
	DC_StoreRange((void *)buf, sizeof(buf));

	if (pWmBssDesc->gameInfo.ggid == 0) {
		if (buf[0] == PICTOCHAT_MAGIC || buf[0] == PICTOCHAT_MAGIC_2) {
			if (buf[3] == PICTOCHAT_VERSION) {
				return TRUE;
			}
		}
	}

	return FALSE;
}
