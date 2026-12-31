/* FCE Ultra - NES/Famicom Emulator
 *
 * Copyright notice for this file:
 *  Copyright (C) 2002 Xodnizel
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
 */

#include <string.h>
#include <stdlib.h>

#include <string/stdstring.h>
#include <file/file_path.h>
#include <streams/file_stream.h>

#include "fceu-types.h"
#include "fceu.h"
#include "ppu.h"

#include "cart.h"
#include "cheat.h"
#include "fceu-memory.h"
#include "x6502.h"

#include "general.h"
#include "boards/cartram.h"

romData_t ROM;

/* This file contains all code for coordinating the mapping in of the
   address space external to the NES.
   It's also (ab)used by the NSF code.
 */

<<<<<<< HEAD
uint8_t *Page[32], *VPage[8];
uint8_t **VPageR = VPage;
uint8_t *VPageG[8];
uint8_t *MMC5SPRVPage[8];
uint8_t *MMC5BGVPage[8];

static uint8_t PRGIsRAM[32];	/* This page is/is not PRG RAM. */
=======
uint8 *Page[32], *VPage[8];
uint8 **VPageR = VPage;
uint8 *MMC5SPRVPage[8];
uint8 *MMC5BGVPage[8];

static uint8 PRGIsRAM[32];	/* This page is/is not PRG RAM. */
>>>>>>> a3807750 (Update)

/* 16 are (sort of) reserved for UNIF/iNES and 16 to map other stuff. */
static uint8 CHRram[32];
static uint8 PRGram[32];

uint8_t *PRGptr[32];
uint8_t *CHRptr[32];

uint32_t PRGsize[32];
uint32_t CHRsize[32];

uint32_t PRGmask2[32];
uint32_t PRGmask4[32];
uint32_t PRGmask8[32];
uint32_t PRGmask16[32];
uint32_t PRGmask32[32];

uint32_t CHRmask1[32];
uint32_t CHRmask2[32];
uint32_t CHRmask4[32];
uint32_t CHRmask8[32];

<<<<<<< HEAD
int geniestage = 0;

static int modcon;

<<<<<<< HEAD
uint8_t genieval[3];
uint8_t geniech[3];

uint32_t genieaddr[3];
=======
static uint8 genieval[3];
static uint8 geniech[3];

static uint32 genieaddr[3];
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

<<<<<<< HEAD
/* What a page with nothing mapped reads as, unless its handler returns
 * the open bus. */
static uint8_t unmapped[2048];

=======
<<<<<<< HEAD
>>>>>>> 6134b78e (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
static INLINE void setpageptr(int s, uint32_t A, uint8_t *p, int ram) {
	uint32_t AB = A >> 11;
=======
static uint8 *GENIEROM = 0;

static readfunc GenieBackup[3];

static int mirrorhard = 0;

static INLINE void setpageptr(int s, uint32 A, uint8 *p, int ram) {
=======
static INLINE void setpageptr(int s, uint16 A, uint8 *p, uint8 ram) {
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	uint32 AB = A >> 11;
>>>>>>> 7a00f483 (src/cart.c - turn some functions static)
	int x;

	if (p) {
		for (x = (s >> 1) - 1; x >= 0; x--) {
			PRGIsRAM[AB + x] = ram;
			Page[AB + x] = p - A;
			X6502_PageChanged(AB + x);
		}
	} else {
		for (x = (s >> 1) - 1; x >= 0; x--) {
			PRGIsRAM[AB + x] = 0;
			Page[AB + x] = unmapped - ((AB + x) << 11);
			X6502_PageChanged(AB + x);
		}
	}
}

<<<<<<< HEAD
<<<<<<< HEAD
int CartPageUnmapped(int page) {
	return Page[page] + (page << 11) == unmapped;
}

int CartPageIsRAM(int page) {
	return PRGIsRAM[page];
}

=======
<<<<<<< HEAD
>>>>>>> f8f8f55b (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
<<<<<<< HEAD
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
static uint8_t nothing[8192];
=======
>>>>>>> 7a00f483 (src/cart.c - turn some functions static)
=======
static uint8 nothing[8192];
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
void ResetCartMapping(void) {
	int x;

	for (x = 0; x < 32; x++) {
		Page[x] = nothing - x * 2048;
		PRGIsRAM[x] = 0;
		X6502_PageChanged(x);
		PRGptr[x] = CHRptr[x] = 0;
		PRGsize[x] = CHRsize[x] = 0;
	}
	for (x = 0; x < 8; x++) {
		MMC5SPRVPage[x] = MMC5BGVPage[x] = VPageR[x] = nothing - 0x400 * x;
<<<<<<< HEAD
<<<<<<< HEAD
	}
	CartFourScreenRAM = NULL;
<<<<<<< HEAD
	WRAMSize = 0; /* not every board sets it, and VRC2 boards differ without */
=======
=======
>>>>>>> 55d09626 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
<<<<<<< HEAD
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
=======
	}
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

<<<<<<< HEAD
void SetupCartPRGMapping(int chip, uint8_t *p, uint32_t size, int ram) {
=======
void SetupCartPRGMapping(int chip, uint8 *p, uint32 size, uint8 ram) {
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	PRGptr[chip] = p;
	PRGsize[chip] = size;

	PRGmask2[chip] = (size >> 11) - 1;
	PRGmask4[chip] = (size >> 12) - 1;
	PRGmask8[chip] = (size >> 13) - 1;
	PRGmask16[chip] = (size >> 14) - 1;
	PRGmask32[chip] = (size >> 15) - 1;

	PRGram[chip] = ram ? TRUE : FALSE;
}

<<<<<<< HEAD
void SetupCartCHRMapping(int chip, uint8_t *p, uint32_t size, int ram) {
=======
void SetupCartCHRMapping(int chip, uint8 *p, uint32 size, uint8 ram) {
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	CHRptr[chip] = p;
	CHRsize[chip] = size;

	CHRmask1[chip] = (size >> 10) - 1;
	CHRmask2[chip] = (size >> 11) - 1;
	CHRmask4[chip] = (size >> 12) - 1;
	CHRmask8[chip] = (size >> 13) - 1;

	CHRram[chip] = ram ? TRUE : FALSE;
}

<<<<<<< HEAD
<<<<<<< HEAD
/* What is mapped of a ROM is 'size' bytes, a power of two, of which it has the
 * first 'used'. A smaller chip repeats. If it's no power of two there are two
 * chips, of which the second repeats: with 80K, the last 16K are in the last
 * bank of 128K as well. */
void RepeatChip(uint8_t *p, uint32_t used, uint32_t size) {
	while (used && used < size) {
		uint32_t half = size >> 1;
		if (used <= half) {
			RepeatChip(p, used, half);
			memcpy(p + half, p, half);
			return;
		}
		p    += half;
		used -= half;
		size  = half;
	}
=======
=======
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
<<<<<<< HEAD
/* A chip smaller than what is mapped of it repeats: fills 'size' bytes
 * with the first 'chip', a power of two. */
void RepeatChip(uint8_t *p, uint32_t chip, uint32_t size) {
	for (; chip < size; chip <<= 1)
		memcpy(p + chip, p, chip);
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

DECLFR(CartBR) {
	return Page[A >> 11][A];
}

void FCEU_CartFindSave(CartInfo *info) {
	if (info->battery && !info->SaveGame[0] && PRGram[0x10] && PRGptr[0x10]) {
		info->SaveGame[0]    = PRGptr[0x10];
		info->SaveGameLen[0] = PRGsize[0x10];
	}
}

void FCEU_CartMapRAM(void) {
	uint32_t A;
	for (A = 0x6000; A < 0x8000; A += 0x400) {
		readfunc read = GetReadHandler(A);
		if (!MMapPtrs[A >> 10] && PRGIsRAM[A >> 11] && Page[A >> 11]
				&& (read == CartBR || read == CartBROB))
			FCEU_CheatAddRAM(1, A, Page[A >> 11] + A);
	}
}

DECLFW(CartBW) {
	if (PRGIsRAM[A >> 11])
		Page[A >> 11][A] = V;
}

DECLFR(CartBROB) {
	if (Page[A >> 11] + (A & 0xF800) == unmapped)
=======
uint8 CartBR(uint32 A) {
=======
DECLFR(CartBR) {
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	return Page[A >> 11][A];
}

DECLFW(CartBW) {
	if (PRGIsRAM[A >> 11] && Page[A >> 11])
		Page[A >> 11][A] = V;
}

<<<<<<< HEAD
uint8 CartBROB(uint32 A) {
	if (!Page[A >> 11])
<<<<<<< HEAD
<<<<<<< HEAD
>>>>>>> 55d09626 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
		return(X.DB);
=======
		return(cpu.DB);
>>>>>>> cd2346d1 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
		return(cpu.openbus);
>>>>>>> 9772e0f5 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	return Page[A >> 11][A];
=======
DECLFR(CartBROB) {
	if (!Page[A >> 11]) {
		return(cpu.openbus);
	} else {
		return Page[A >> 11][A];
	}
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

<<<<<<< HEAD
<<<<<<< HEAD
void FASTAPASS(3) setprg2r(int r, uint32_t A, uint32_t V) {
	/* If the registered chip size is < 2KB, PRGmask2[r] underflowed to
	 * 0xFFFFFFFF in SetupCartPRGMapping. Clear the page rather than
	 * indexing past PRGptr[r]. (The only currently-shipped caller that
	 * registers a chip this small is malee.c with size==2048, which
	 * gives mask==0 and works fine; this guard is defensive for any
	 * future board.) */
	if (!PRGptr[r] || PRGsize[r] < 2048) {
		setpageptr(2, A, NULL, PRGram[r]);
		return;
	}
=======
void setprg2r(int r, uint32 A, uint32 V) {
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
void setprg2r(int r, uint16 A, uint16 V) {
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	V &= PRGmask2[r];
	setpageptr(2, A, &PRGptr[r][V << 11], PRGram[r]);
}

<<<<<<< HEAD
<<<<<<< HEAD
void FASTAPASS(2) setprg2(uint32_t A, uint32_t V) {
	setprg2r(0, A, V);
}

void FASTAPASS(3) setprg4r(int r, uint32_t A, uint32_t V) {
	if (!PRGptr[r] || PRGsize[r] < 4096) {
		/* Fall back to two 2KB pages if size is at least 2KB; else
		 * clear both 2KB pages. */
		if (PRGptr[r] && PRGsize[r] >= 2048) {
			uint32_t mask2 = PRGmask2[r];
			uint32_t VA = V << 1;
			int x;
			for (x = 0; x < 2; x++)
				setpageptr(2, A + (x << 11), &PRGptr[r][((VA + x) & mask2) << 11], PRGram[r]);
		} else {
			setpageptr(2, A,            NULL, PRGram[r]);
			setpageptr(2, A + 0x800,    NULL, PRGram[r]);
		}
		return;
	}
=======
void setprg2(uint32 A, uint32 V) {
	setprg2r(0, A, V);
}

void setprg4r(int r, uint32 A, uint32 V) {
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
void setprg2(uint16 A, uint16 V) {
	setprg2r(0, A, V);
}

void setprg4r(int r, uint16 A, uint16 V) {
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	V &= PRGmask4[r];
	setpageptr(4, A, &PRGptr[r][V << 12], PRGram[r]);
}

<<<<<<< HEAD
<<<<<<< HEAD
void FASTAPASS(2) setprg4(uint32_t A, uint32_t V) {
	setprg4r(0, A, V);
}

void FASTAPASS(3) setprg8r(int r, uint32_t A, uint32_t V) {
=======
void setprg4(uint32 A, uint32 V) {
	setprg4r(0, A, V);
}

void setprg8r(int r, uint32 A, uint32 V) {
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
void setprg4(uint16 A, uint16 V) {
	setprg4r(0, A, V);
}

void setprg8r(int r, uint16 A, uint16 V) {
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	if (PRGsize[r] >= 8192) {
		V &= PRGmask8[r];
		setpageptr(8, A, PRGptr[r] ? (&PRGptr[r][V << 13]) : 0, PRGram[r]);
	} else {
		uint32_t VA = V << 2;
		int x;
<<<<<<< HEAD
		for (x = 0; x < 4; x++)
			setpageptr(2, A + (x << 11), PRGptr[r] && PRGsize[r] >= 2048 ? (&PRGptr[r][((VA + x) & PRGmask2[r]) << 11]) : 0, PRGram[r]);
=======
		for (x = 0; x < 4; x++) {
			setpageptr(2, A + (x << 11), PRGptr[r] ? (&PRGptr[r][((VA + x) & PRGmask2[r]) << 11]) : 0, PRGram[r]);
		}
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	}
}

<<<<<<< HEAD
<<<<<<< HEAD
void FASTAPASS(2) setprg8(uint32_t A, uint32_t V) {
	setprg8r(0, A, V);
}

void FASTAPASS(3) setprg16r(int r, uint32_t A, uint32_t V) {
=======
void setprg8(uint32 A, uint32 V) {
	setprg8r(0, A, V);
}

void setprg16r(int r, uint32 A, uint32 V) {
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
void setprg8(uint16 A, uint16 V) {
	setprg8r(0, A, V);
}

void setprg16r(int r, uint16 A, uint16 V) {
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	if (PRGsize[r] >= 16384) {
		V &= PRGmask16[r];
		setpageptr(16, A, PRGptr[r] ? (&PRGptr[r][V << 14]) : 0, PRGram[r]);
	} else {
		uint32_t VA = V << 3;
		int x;

<<<<<<< HEAD
		for (x = 0; x < 8; x++)
			setpageptr(2, A + (x << 11), PRGptr[r] && PRGsize[r] >= 2048 ? (&PRGptr[r][((VA + x) & PRGmask2[r]) << 11]) : 0, PRGram[r]);
=======
		for (x = 0; x < 8; x++) {
			setpageptr(2, A + (x << 11), PRGptr[r] ? (&PRGptr[r][((VA + x) & PRGmask2[r]) << 11]) : 0, PRGram[r]);
		}
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	}
}

<<<<<<< HEAD
<<<<<<< HEAD
void FASTAPASS(2) setprg16(uint32_t A, uint32_t V) {
	setprg16r(0, A, V);
}

void FASTAPASS(3) setprg32r(int r, uint32_t A, uint32_t V) {
=======
void setprg16(uint32 A, uint32 V) { setprg16r(0, A, V); }

void setprg32r(int r, uint32 A, uint32 V) {
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
void setprg16(uint16 A, uint16 V) {
	setprg16r(0, A, V);
}

void setprg32r(int r, uint16 A, uint16 V) {
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	if (PRGsize[r] >= 32768) {
		V &= PRGmask32[r];
		setpageptr(32, A, PRGptr[r] ? (&PRGptr[r][V << 15]) : 0, PRGram[r]);
	} else {
		uint32_t VA = V << 4;
		int x;

<<<<<<< HEAD
		for (x = 0; x < 16; x++)
			setpageptr(2, A + (x << 11), PRGptr[r] && PRGsize[r] >= 2048 ? (&PRGptr[r][((VA + x) & PRGmask2[r]) << 11]) : 0, PRGram[r]);
=======
		for (x = 0; x < 16; x++) {
			setpageptr(2, A + (x << 11), PRGptr[r] ? (&PRGptr[r][((VA + x) & PRGmask2[r]) << 11]) : 0, PRGram[r]);
		}
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	}
}

<<<<<<< HEAD
<<<<<<< HEAD
void FASTAPASS(2) setprg32(uint32_t A, uint32_t V) {
	setprg32r(0, A, V);
}

void FASTAPASS(3) setchr1r(int r, uint32_t A, uint32_t V) {
=======
void setprg32(uint32 A, uint32 V) { setprg32r(0, A, V); }

void setchr1r(int r, uint32 A, uint32 V) {
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	if (!CHRptr[r]) return;
	if (CHRsize[r] < 1024) return;	/* mask underflow guard */
=======
void setprg32(uint16 A, uint16 V) {
	setprg32r(0, A, V);
}

void setchr1r(int r, uint16 A, uint16 V) {
	if (!CHRptr[r]) {
		return;
	}
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	FCEUPPU_LineUpdate();
	V &= CHRmask1[r];
	if (CHRram[r]) {
		PPUCHRRAM |= (1 << (A >> 10));
	} else {
		PPUCHRRAM &= ~(1 << (A >> 10));
	}
	VPageR[(A) >> 10] = &CHRptr[r][(V) << 10] - (A);
}

<<<<<<< HEAD
<<<<<<< HEAD
void FASTAPASS(3) setchr2r(int r, uint32_t A, uint32_t V) {
=======
void setchr2r(int r, uint32 A, uint32 V) {
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	if (!CHRptr[r]) return;
	if (CHRsize[r] < 2048) return;	/* mask underflow guard */
=======
void setchr2r(int r, uint16 A, uint16 V) {
	if (!CHRptr[r]) {
		return;
	}
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	FCEUPPU_LineUpdate();
	V &= CHRmask2[r];
	VPageR[(A) >> 10] = VPageR[((A) >> 10) + 1] = &CHRptr[r][(V) << 11] - (A);
	if (CHRram[r]) {
		PPUCHRRAM |= (3 << (A >> 10));
	} else {
		PPUCHRRAM &= ~(3 << (A >> 10));
	}
}

<<<<<<< HEAD
<<<<<<< HEAD
void FASTAPASS(3) setchr4r(int r, uint32_t A, uint32_t V) {
=======
void setchr4r(int r, uint32 A, uint32 V) {
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	if (!CHRptr[r]) return;
	if (CHRsize[r] < 4096) return;	/* mask underflow guard */
=======
void setchr4r(int r, uint16 A, uint16 V) {
	if (!CHRptr[r]) {
		return;
	}
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	FCEUPPU_LineUpdate();
	V &= CHRmask4[r];
	VPageR[(A) >> 10] = VPageR[((A) >> 10) + 1] =
	VPageR[((A) >> 10) + 2] = VPageR[((A) >> 10) + 3] = &CHRptr[r][(V) << 12] - (A);
	if (CHRram[r]) {
		PPUCHRRAM |= (15 << (A >> 10));
	} else {
		PPUCHRRAM &= ~(15 << (A >> 10));
	}
}

<<<<<<< HEAD
<<<<<<< HEAD
void FASTAPASS(2) setchr8r(int r, uint32_t V) {
=======
void setchr8r(int r, uint32 V) {
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
void setchr8r(int r, uint16 V) {
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	int x;

<<<<<<< HEAD
	if (!CHRptr[r]) return;
	if (CHRsize[r] < 1024) return;	/* mask underflow guard */
=======
	if (!CHRptr[r]) {
		return;
	}
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	FCEUPPU_LineUpdate();
<<<<<<< HEAD
	if (CHRsize[r] < 8192) {
		/* A chip smaller than the pattern tables repeats in them. */
		for (x = 7; x >= 0; x--)
			VPageR[x] = &CHRptr[r][(x % (CHRsize[r] >> 10)) << 10] - (x << 10);
	} else {
		V &= CHRmask8[r];
		for (x = 7; x >= 0; x--)
			VPageR[x] = &CHRptr[r][V << 13];
	}
<<<<<<< HEAD
	if (CHRram[r])
		PPUCHRRAM |= (255);
	else
=======
	for (x = 7; x >= 0; x--)
=======
	V &= CHRmask8[r];
	for (x = 7; x >= 0; x--) {
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
		VPageR[x] = &CHRptr[r][V << 13];
	}
	if (CHRram[r]) {
		PPUCHRRAM |= 0xFF;
	} else {
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
		PPUCHRRAM = 0;
	}
}

<<<<<<< HEAD
<<<<<<< HEAD
void FASTAPASS(2) setchr1(uint32_t A, uint32_t V) {
	setchr1r(0, A, V);
}

void FASTAPASS(2) setchr2(uint32_t A, uint32_t V) {
	setchr2r(0, A, V);
}

void FASTAPASS(2) setchr4(uint32_t A, uint32_t V) {
	setchr4r(0, A, V);
}

void FASTAPASS(1) setchr8(uint32_t V) {
	setchr8r(0, V);
}

/* This function can be called without calling SetupCartMirroring(). */

void FASTAPASS(3) setntamem(uint8_t * p, int ram, uint32_t b) {
=======
void setchr1(uint32 A, uint32 V) { setchr1r(0, A, V); }
void setchr2(uint32 A, uint32 V) { setchr2r(0, A, V); }
void setchr4(uint32 A, uint32 V) { setchr4r(0, A, V); }
void setchr8(uint32 V) { setchr8r(0, V); }

/* This function can be called without calling SetupCartMirroring(). */

void setntamem(uint8 * p, int ram, uint32 b) {
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
void setchr1(uint16 A, uint16 V) {
	setchr1r(0, A, V);
}

void setchr2(uint16 A, uint16 V) {
	setchr2r(0, A, V);
}

void setchr4(uint16 A, uint16 V) {
	setchr4r(0, A, V);
}

void setchr8(uint16 V) {
	setchr8r(0, V);
}

/* This function can be called without calling SetupCartMirroring(). */

void setntamem(uint8 *p, int ram, int b) {
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	FCEUPPU_LineUpdate();
	vnapage[b] = p;
	PPUNTARAM &= ~(1 << b);
	if (ram) {
		PPUNTARAM |= 1 << b;
	}
}

<<<<<<< HEAD
<<<<<<< HEAD
static int mirrorhard = 0;
uint8_t *CartFourScreenRAM = NULL;
=======
>>>>>>> 6134b78e (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
static int mirrorhard = 0;
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
void setmirrorw(int a, int b, int c, int d) {
	FCEUPPU_LineUpdate();
	vnapage[0] = NTARAM + a * 0x400;
	vnapage[1] = NTARAM + b * 0x400;
	vnapage[2] = NTARAM + c * 0x400;
	vnapage[3] = NTARAM + d * 0x400;
	PPUNTARAM = 0xF;
}

void setmirror(int t) {
	FCEUPPU_LineUpdate();

	if (mirrorhard) {
		return;
	}

	switch (t) {
	case MI_H:
		vnapage[0] = vnapage[1] = NTARAM;
		vnapage[2] = vnapage[3] = NTARAM + 0x400;
		break;
	case MI_V:
		vnapage[0] = vnapage[2] = NTARAM;
		vnapage[1] = vnapage[3] = NTARAM + 0x400;
		break;
	case MI_0:
		vnapage[0] = vnapage[1] = vnapage[2] = vnapage[3] = NTARAM;
		break;
	case MI_1:
		vnapage[0] = vnapage[1] = vnapage[2] = vnapage[3] = NTARAM + 0x400;
		break;
	case MI_4:
		vnapage[0] = NTARAM;
		vnapage[1] = NTARAM + 0x400;
		vnapage[2] = NTARAM + 0x800;
		vnapage[3] = NTARAM + 0xC00;
		break;
	}
	PPUNTARAM = 0xF;
}

void SetupCartMirroring(int m, int hard, uint8_t *extra) {
	if (m < 4) {
		mirrorhard = 0;
		setmirror(m);
		CartFourScreenRAM = NULL;
	} else {
		vnapage[0] = NTARAM;
		vnapage[1] = NTARAM + 0x400;
		vnapage[2] = extra;
		vnapage[3] = extra + 0x400;
		PPUNTARAM = 0xF;
		CartFourScreenRAM = extra;
	}
	mirrorhard = hard;
}
<<<<<<< HEAD

<<<<<<< HEAD
static uint8_t *GENIEROM = 0;
=======
static uint8 GenieFix1(uint32 A) {
	uint8 r = GenieBackup[0](A);

	if ((modcon >> 1) & 1)	/* No check */
		return genieval[0];
	else if (r == geniech[0])
		return genieval[0];

	return r;
}

static uint8 GenieFix2(uint32 A) {
	uint8 r = GenieBackup[1](A);

	if ((modcon >> 2) & 1)	/* No check */
		return genieval[1];
	else if (r == geniech[1])
		return genieval[1];

	return r;
}

static uint8 GenieFix3(uint32 A) {
	uint8 r = GenieBackup[2](A);

	if ((modcon >> 3) & 1)	/* No check */
		return genieval[2];
	else if (r == geniech[2])
		return genieval[2];

	return r;
}



static void FixGenieMap(void) {
	int x;

	geniestage = 2;

	for (x = 0; x < 8; x++)
		VPage[x] = VPageG[x];

	VPageR = VPage;
	FlushGenieRW();
	for (x = 0; x < 3; x++)
		if ((modcon >> (4 + x)) & 1) {
			readfunc tmp[3] = { GenieFix1, GenieFix2, GenieFix3 };
			GenieBackup[x] = GetReadHandler(genieaddr[x]);
			SetReadHandler(genieaddr[x], genieaddr[x], tmp[x]);
		}
}
>>>>>>> 7a00f483 (src/cart.c - turn some functions static)


/* Called when a game(file) is opened successfully. */
void FCEU_OpenGenie(void) {
	RFILE *fp = NULL;
	int x;

	if (!GENIEROM) {
		char *fn;

		if (!(GENIEROM = (uint8_t*)FCEU_malloc(4096 + 1024))) return;

		fn = FCEU_MakeFName(FCEUMKF_GGROM, 0, 0);

		if (!string_is_empty(fn) && path_is_valid(fn))
			fp = filestream_open(fn,
					RETRO_VFS_FILE_ACCESS_READ,
					RETRO_VFS_FILE_ACCESS_HINT_NONE);

		free(fn);
		fn = NULL;

		if (!fp) {
			FCEU_PrintError("Error opening Game Genie ROM image!\n");
			FCEUD_DispMessage(RETRO_LOG_WARN, 3000, "Game Genie ROM image (gamegenie.nes) missing");
			free(GENIEROM);
			GENIEROM = 0;
			return;
		}
		if (filestream_read(fp, GENIEROM, 16) != 16) {
 grerr:
			FCEU_PrintError("Error reading from Game Genie ROM image!\n");
			FCEUD_DispMessage(RETRO_LOG_WARN, 3000, "Failed to read Game Genie ROM image (gamegenie.nes)");
			free(GENIEROM);
			GENIEROM = 0;
			filestream_close(fp);
			return;
		}
		if (GENIEROM[0] == 0x4E) {	/* iNES ROM image */
			if (filestream_read(fp, GENIEROM, 4096) != 4096)
				goto grerr;
			if (filestream_seek(fp, 16384 - 4096, RETRO_VFS_SEEK_POSITION_CURRENT))
				goto grerr;
			if (filestream_read(fp, GENIEROM + 4096, 256) != 256)
				goto grerr;
		} else {
			if (filestream_read(fp, GENIEROM + 16, 4352 - 16) != (4352 - 16))
				goto grerr;
		}
		filestream_close(fp);

		/* Workaround for the FCE Ultra CHR page size only being 1KB */
		for (x = 0; x < 4; x++)
			memcpy(GENIEROM + 4096 + (x << 8), GENIEROM + 4096, 256);
	}

	geniestage = 1;
}

/* Called when a game is closed. */
void FCEU_CloseGenie(void) {
	/* No good reason to free() the Game Genie ROM image data. */
	geniestage = 0;
	FlushGenieRW();
	VPageR = VPage;
}

void FCEU_KillGenie(void) {
	if (GENIEROM) {
		free(GENIEROM);
		GENIEROM = 0;
	}
}

static uint8 GenieRead(uint32 A) { return GENIEROM[A & 4095]; }

static void GenieWrite(uint32 A, uint8 V) {
	switch (A) {
	case 0x800c:
	case 0x8008:
	case 0x8004: genieval[((A - 4) & 0xF) >> 2] = V; break;

	case 0x800b:
	case 0x8007:
	case 0x8003: geniech[((A - 3) & 0xF) >> 2] = V; break;

	case 0x800a:
	case 0x8006:
	case 0x8002: genieaddr[((A - 2) & 0xF) >> 2] &= 0xFF00; genieaddr[((A - 2) & 0xF) >> 2] |= V; break;

	case 0x8009:
	case 0x8005:
	case 0x8001: genieaddr[((A - 1) & 0xF) >> 2] &= 0xFF; genieaddr[((A - 1) & 0xF) >> 2] |= (V | 0x80) << 8; break;

	case 0x8000:
		if (!V)
			FixGenieMap();
		else {
			modcon = V ^ 0xFF;
			if (V == 0x71)
				modcon = 0;
		}
		break;
	}
}

<<<<<<< HEAD
static readfunc GenieBackup[3];

<<<<<<< HEAD
static DECLFR(GenieFix1) {
	uint8_t r = GenieBackup[0](A);
=======
static uint8 GenieFix1(uint32 A) {
	uint8 r = GenieBackup[0](A);
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

	if ((modcon >> 1) & 1)	/* No check */
		return genieval[0];
	else if (r == geniech[0])
		return genieval[0];

	return r;
}

<<<<<<< HEAD
static DECLFR(GenieFix2) {
	uint8_t r = GenieBackup[1](A);
=======
static uint8 GenieFix2(uint32 A) {
	uint8 r = GenieBackup[1](A);
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

	if ((modcon >> 2) & 1)	/* No check */
		return genieval[1];
	else if (r == geniech[1])
		return genieval[1];

	return r;
}

<<<<<<< HEAD
static DECLFR(GenieFix3) {
	uint8_t r = GenieBackup[2](A);
=======
static uint8 GenieFix3(uint32 A) {
	uint8 r = GenieBackup[2](A);
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

	if ((modcon >> 3) & 1)	/* No check */
		return genieval[2];
	else if (r == geniech[2])
		return genieval[2];

	return r;
}


void FixGenieMap(void) {
	int x;

	geniestage = 2;

	for (x = 0; x < 8; x++)
		VPage[x] = VPageG[x];

	VPageR = VPage;
	FlushGenieRW();
	for (x = 0; x < 3; x++)
		if ((modcon >> (4 + x)) & 1) {
			readfunc tmp[3] = { GenieFix1, GenieFix2, GenieFix3 };
			GenieBackup[x] = GetReadHandler(genieaddr[x]);
			SetReadHandler(genieaddr[x], genieaddr[x], tmp[x]);
		}
}

=======
>>>>>>> 7a00f483 (src/cart.c - turn some functions static)
void FCEU_GeniePower(void) {
	uint32_t x;

	if (!geniestage)
		return;

	geniestage = 1;
	for (x = 0; x < 3; x++) {
		genieval[x] = 0xFF;
		geniech[x] = 0xFF;
		genieaddr[x] = 0xFFFF;
	}
	modcon = 0;

	SetWriteHandler(0x8000, 0xFFFF, GenieWrite);
	SetReadHandler(0x8000, 0xFFFF, GenieRead);

	for (x = 0; x < 8; x++)
		VPage[x] = GENIEROM + 4096 - 0x400 * x;

	if (AllocGenieRW())
		VPageR = VPageG;
	else
		geniestage = 2;
}
=======
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
