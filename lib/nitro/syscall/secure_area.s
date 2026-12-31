// arm9 0x02000000-0x02000800: libsyscall.a of the NitroSDK, the 2 KB at the start that the card's secure area holds.
// Hand-written assembly in the original as well (pokebw2, lib/nitro/src/syscall/secure_area.s, whose names stand here):
// BIOS calls in THUMB among filler bytes, in an order of its own for every game. The filler comes as number tables from
// secure_filler.inc: no source of it exists, Nintendo made it per game. Only an assembly file can do this: 6 of the 18 stubs start 2 bytes behind a multiple of 4.
	.include "secure_filler.inc"

	.text
	.thumb

	FILLER_000_086

	.global SVC_Halt			// 0x02000086
SVC_Halt:
	swi 6
	bx lr
	FILLER_08A_0DE

	.global SVC_WaitIntr			// 0x020000DE; the function list has 0x020000E0, behind the mov
SVC_WaitIntr:
	mov r2, #0
	swi 4
	bx lr
	FILLER_0E4_146

	.global SVC_WaitVBlankIntr		// 0x02000146
SVC_WaitVBlankIntr:
	mov r2, #0
	swi 5
	bx lr
	FILLER_14C_1B0

	.global SVC_UncompressRL8		// 0x020001B0
SVC_UncompressRL8:
	swi 0x14
	bx lr
	FILLER_1B4_216

	.global SVC_Sqrt			// 0x02000216
SVC_Sqrt:
	swi 0xd
	bx lr
	FILLER_21A_288

	.global SVC_CpuSetFast			// 0x02000288
SVC_CpuSetFast:
	swi 0xc
	bx lr
	FILLER_28C_2DC

	.global SVC_UnpackBits			// 0x020002DC
SVC_UnpackBits:
	swi 0x10
	bx lr
	FILLER_2E0_33C

	.global SVC_SoftReset			// 0x0200033C
SVC_SoftReset:
	swi 0
	bx lr
	FILLER_340_3BC

	.global SVC_DivRem			// 0x020003BC
SVC_DivRem:
	swi 9
	add r0, r1, #0
	bx lr
	FILLER_3C2_43C

	.global SVC_WaitByLoop			// 0x0200043C
SVC_WaitByLoop:
	swi 3
	bx lr
	FILLER_440_4B0

	.global SVC_UncompressLZ8		// 0x020004B0
SVC_UncompressLZ8:
	swi 0x11
	bx lr
	FILLER_4B4_508

	.global SVC_IsMmemExpanded		// 0x02000508
SVC_IsMmemExpanded:
	swi 0xf
	bx lr
	FILLER_50C_580

	.global SVC_UncompressRL16FromDevice	// 0x02000580
SVC_UncompressRL16FromDevice:
	swi 0x15
	bx lr
	FILLER_584_5E0

	.global SVC_CpuSet			// 0x020005E0
SVC_CpuSet:
	swi 0xb
	bx lr
	FILLER_5E4_65A

	.global SVC_Div				// 0x0200065A
SVC_Div:
	swi 9
	bx lr
	FILLER_65E_6CC

	.global SVC_UncompressHuffmanFromDevice	// 0x020006CC
SVC_UncompressHuffmanFromDevice:
	swi 0x13
	bx lr
	FILLER_6D0_72C

	.global SVC_GetCRC16			// 0x0200072C
SVC_GetCRC16:
	swi 0xe
	bx lr
	FILLER_730_78A

	.global SVC_UncompressLZ16FromDevice	// 0x0200078A
SVC_UncompressLZ16FromDevice:
	swi 0x12
	bx lr
	FILLER_78E_800
