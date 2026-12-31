#include "types.h"

/* NitroDWC bm/dwc_backup.c: NVRAMm_ExecuteCommand, with the NitroSDK spi.h inlines expanded in it. */

typedef unsigned long long OSTick;

#define PXI_FIFO_TAG_NVRAM 4
#define SPI_PXI_START_BIT 0x02000000
#define SPI_PXI_END_BIT 0x01000000
#define SPI_PXI_INDEX_SHIFT 16

enum NVRAMCommandState {
    COMM_STATE_READ = 1,
    COMM_STATE_WRITE_ENABLE,
    COMM_STATE_WRITE,
    COMM_STATE_READ_STATUS_WRITE_ENABLE,
    COMM_STATE_READ_STATUS_WRITE,
    COMM_STATE_SOFTWARE_RESET,
    COMM_STATE_WRITE_DISABLE
};

extern s32 sub_02008e30(s32 tag, u32 data, s32 err); /* PXI_SendWordByFifo */
extern OSTick sub_02006490(void);                    /* OS_GetTick */
extern void sub_02005cac(void *p, u32 size);         /* DC_InvalidateRange */
extern void func_arm9_0200043C(s32 count);           /* SVC_WaitByLoop */

extern u8 data_021F5A00[32];        /* Work */
extern volatile s32 data_021F59E0;  /* nv_cb_occurred */
extern volatile u16 data_021F59DC;  /* nv_result */

static inline s32 SPI_NvramWriteEnable(void)
{
    if (0 > sub_02008e30(PXI_FIFO_TAG_NVRAM,
                         SPI_PXI_START_BIT | SPI_PXI_END_BIT | (0 << SPI_PXI_INDEX_SHIFT) | (0x20 << 8), 0)) {
        return 0;
    }
    return 1;
}

static inline s32 SPI_NvramWriteDisable(void)
{
    if (0 > sub_02008e30(PXI_FIFO_TAG_NVRAM,
                         SPI_PXI_START_BIT | SPI_PXI_END_BIT | (0 << SPI_PXI_INDEX_SHIFT) | (0x21 << 8), 0)) {
        return 0;
    }
    return 1;
}

static inline s32 SPI_NvramReadStatusRegister(u8 *pData)
{
    if (0 > sub_02008e30(PXI_FIFO_TAG_NVRAM,
                         SPI_PXI_START_BIT | (0 << SPI_PXI_INDEX_SHIFT) | (0x22 << 8) | ((u32)pData >> 24), 0)) {
        return 0;
    }
    if (0 > sub_02008e30(PXI_FIFO_TAG_NVRAM,
                         (1 << SPI_PXI_INDEX_SHIFT) | (((u32)pData >> 8) & 0x0000ffff), 0)) {
        return 0;
    }
    if (0 > sub_02008e30(PXI_FIFO_TAG_NVRAM,
                         SPI_PXI_END_BIT | (2 << SPI_PXI_INDEX_SHIFT) | (((u32)pData << 8) & 0x0000ff00), 0)) {
        return 0;
    }
    return 1;
}

static inline s32 SPI_NvramReadDataBytes(u32 address, u32 size, u8 *pData)
{
    if (0 > sub_02008e30(PXI_FIFO_TAG_NVRAM,
                         SPI_PXI_START_BIT | (0 << SPI_PXI_INDEX_SHIFT) | (0x23 << 8) |
                             ((address >> 16) & 0x000000ff), 0)) {
        return 0;
    }
    if (0 > sub_02008e30(PXI_FIFO_TAG_NVRAM, (1 << SPI_PXI_INDEX_SHIFT) | (address & 0x0000ffff), 0)) {
        return 0;
    }
    if (0 > sub_02008e30(PXI_FIFO_TAG_NVRAM, (2 << SPI_PXI_INDEX_SHIFT) | (size >> 16), 0)) {
        return 0;
    }
    if (0 > sub_02008e30(PXI_FIFO_TAG_NVRAM, (3 << SPI_PXI_INDEX_SHIFT) | (size & 0x0000ffff), 0)) {
        return 0;
    }
    if (0 > sub_02008e30(PXI_FIFO_TAG_NVRAM, (4 << SPI_PXI_INDEX_SHIFT) | ((u32)pData >> 16), 0)) {
        return 0;
    }
    if (0 > sub_02008e30(PXI_FIFO_TAG_NVRAM,
                         SPI_PXI_END_BIT | (5 << SPI_PXI_INDEX_SHIFT) | ((u32)pData & 0x0000ffff), 0)) {
        return 0;
    }
    return 1;
}

static inline s32 SPI_NvramPageWrite(u32 address, u16 size, const u8 *pData)
{
    if (0 > sub_02008e30(PXI_FIFO_TAG_NVRAM,
                         SPI_PXI_START_BIT | (0 << SPI_PXI_INDEX_SHIFT) | (0x25 << 8) |
                             ((address >> 16) & 0x000000ff), 0)) {
        return 0;
    }
    if (0 > sub_02008e30(PXI_FIFO_TAG_NVRAM, (1 << SPI_PXI_INDEX_SHIFT) | (address & 0x0000ffff), 0)) {
        return 0;
    }
    if (0 > sub_02008e30(PXI_FIFO_TAG_NVRAM, (2 << SPI_PXI_INDEX_SHIFT) | (u32)size, 0)) {
        return 0;
    }
    if (0 > sub_02008e30(PXI_FIFO_TAG_NVRAM, (3 << SPI_PXI_INDEX_SHIFT) | ((u32)pData >> 16), 0)) {
        return 0;
    }
    if (0 > sub_02008e30(PXI_FIFO_TAG_NVRAM,
                         SPI_PXI_END_BIT | (4 << SPI_PXI_INDEX_SHIFT) | ((u32)pData & 0x0000ffff), 0)) {
        return 0;
    }
    return 1;
}

static inline s32 SPI_NvramSoftwareReset(void)
{
    if (0 > sub_02008e30(PXI_FIFO_TAG_NVRAM,
                         SPI_PXI_START_BIT | SPI_PXI_END_BIT | (0 << SPI_PXI_INDEX_SHIFT) | (0x2d << 8), 0)) {
        return 0;
    }
    return 1;
}

s32 func_arm9_020A909C(s32 nv_state, u32 addr, u16 size, u8 *srcp)
{
    OSTick start;
    s32 nv_sending = 0;
    u8 *nvram_srp = data_021F5A00;

    while (1) {
        if (!nv_sending) {
            data_021F59E0 = 0;
            switch (nv_state) {
            case COMM_STATE_READ:
                nv_sending = SPI_NvramReadDataBytes(addr, size, srcp);
                break;
            case COMM_STATE_WRITE_ENABLE:
                nv_sending = SPI_NvramWriteEnable();
                break;
            case COMM_STATE_WRITE:
                nv_sending = SPI_NvramPageWrite(addr, size, srcp);
                start = sub_02006490();
                break;
            case COMM_STATE_READ_STATUS_WRITE_ENABLE:
            case COMM_STATE_READ_STATUS_WRITE:
                nv_sending = SPI_NvramReadStatusRegister(nvram_srp);
                break;
            case COMM_STATE_SOFTWARE_RESET:
                nv_sending = SPI_NvramSoftwareReset();
                break;
            case COMM_STATE_WRITE_DISABLE:
                nv_sending = SPI_NvramWriteDisable();
                break;
            }
        } else {
            if (data_021F59E0 == 1) {
                nv_sending = 0;
                if (data_021F59DC == 0) {
                    switch (nv_state) {
                    case COMM_STATE_READ:
                        return 1;
                    case COMM_STATE_WRITE_ENABLE:
                        nv_state = COMM_STATE_READ_STATUS_WRITE_ENABLE;
                        break;
                    case COMM_STATE_WRITE:
                        nv_state = COMM_STATE_READ_STATUS_WRITE;
                        break;
                    case COMM_STATE_READ_STATUS_WRITE_ENABLE:
                    case COMM_STATE_READ_STATUS_WRITE:
                        sub_02005cac(nvram_srp, sizeof(u8));
                        if (nv_state == COMM_STATE_READ_STATUS_WRITE_ENABLE) {
                            if (*nvram_srp & 2) {
                                nv_state = COMM_STATE_WRITE;
                            } else {
                                return 0;
                            }
                        } else {
                            if (!(*nvram_srp & 1)) {
                                return 1;
                            } else {
                                if (*nvram_srp & 0x20 || ((sub_02006490() - start) * 64) / 0x82ea > 4000) {
                                    nv_state = COMM_STATE_SOFTWARE_RESET;
                                } else {
                                    func_arm9_0200043C(0x4000);
                                }
                            }
                        }
                        break;
                    case COMM_STATE_SOFTWARE_RESET:
                        return 0;
                    case COMM_STATE_WRITE_DISABLE:
                        return 1;
                    }
                } else {
                    return 0;
                }
            }
        }
    }
}
