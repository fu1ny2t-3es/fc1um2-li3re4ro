/* FCE Ultra - NES/Famicom Emulator
 *
 * Copyright notice for this file:
 *  Copyright (C) 2008 CaH4e3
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

/* T-227-1, 820632, MMC3 based, multimenu, 60000in1 (0010) dip switches */

#include "mapinc.h"
#include "mmc3.h"

<<<<<<< HEAD:src/mappers/unif_t-227-1.c
static uint8_t reset_flag = 0x07;
static uint8_t last;	/* 1 if $A000's bank was the last one set */

static void BMCT2271CW(uint32_t A, uint8_t V) {
	uint32_t va = V;
	if (EXPREGS[0] & 0x20) {
=======
static uint8 reset_flag = 0x07;
static uint8 reg;

static void BMCT2271CW(uint16 A, uint16 V) {
	uint32 va = V;
	if (reg & 0x20) {
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_):src/mappers/unifT2271.c
		va |= 0x200;
		va |= (reg & 0x10) << 4;
	} else {
		va &= 0x7F;
		va |= (reg & 0x18) << 4;
	}
	setchr1(A, va);
}

<<<<<<< HEAD:src/mappers/unif_t-227-1.c
static void BMCT2271PW(uint32_t A, uint8_t V) {
	uint32_t va = V & 0x3F;
	if (A < 0xC000)
		last = (A >> 13) & 1;
	if (EXPREGS[0] & 0x20) {
=======
static void BMCT2271PW(uint16 A, uint16 V) {
	uint32 va = V & 0x3F;
	if (reg & 0x20) {
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_):src/mappers/unifT2271.c
		va &= 0x1F;
		va |= 0x40;
		va |= (reg & 0x10) << 1;
	} else {
		va &= 0x0F;
		va |= (reg & 0x18) << 1;
	}
	switch (reg & 3) {
	case 0x00: setprg8(A, va); break;
	case 0x02:
	{
		va = (va & 0xFD) | ((reg & 4) >> 1);
		if (A < 0xC000) {
			setprg16(0x8000, va >> 1);
			setprg16(0xC000, va >> 1);
		}
		break;
	}
	case 0x01:
	case 0x03: if (A < 0xC000) setprg32(0x8000, va >> 2); break;
	}
}

<<<<<<< HEAD:src/mappers/unif_t-227-1.c
<<<<<<< HEAD
/* In all but the first mode one register's bank covers the others'. */
static void BMCT2271Restore(int version) {
	uint8_t l = last;
	GenMMC3Restore(version);
	if (!l)
		BMCT2271PW(0x8000, MMC3_cmd & 0x40 ? 0xFE : DRegBuf[6]);
}

static DECLFW(BMCT2271LoWrite) {
=======
static void BMCT2271LoWrite(uint32 A, uint8 V) {
>>>>>>> 55d09626 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	if (!(EXPREGS[0] & 0x80))
		EXPREGS[0] = A & 0xFF;
	FixMMC3PRG(MMC3_cmd);
	FixMMC3CHR(MMC3_cmd);
=======
static DECLFW(BMCT2271LoWrite) {
	if (!(reg & 0x80))
		reg = A & 0xFF;
	MMC3_FixPRG();
	MMC3_FixCHR();
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_):src/mappers/unifT2271.c
}

<<<<<<< HEAD:src/mappers/unif_t-227-1.c
<<<<<<< HEAD
static DECLFR(BMCT2271HiRead) {
	uint32_t av = A;
=======
static uint8 BMCT2271HiRead(uint32 A) {
	uint32 av = A;
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	if (EXPREGS[0] & 0x40) av = (av & 0xFFF0) | reset_flag;
=======
static DECLFR(BMCT2271HiRead) {
	uint32 av = A;
	if (reg & 0x40) av = (av & 0xFFF0) | reset_flag;
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_):src/mappers/unifT2271.c
	return CartBR(av);
}

static void BMCT2271Reset(void) {
	reg = 0x00;
	reset_flag++;
	reset_flag &= 0x0F;
	MMC3_Reset();
}

static void BMCT2271Power(void) {
<<<<<<< HEAD:src/mappers/unif_t-227-1.c
	reset_flag = 0x07;
	EXPREGS[0] = 0x00;
	GenMMC3Power();
=======
	reg = 0x00;
	MMC3_Power();
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_):src/mappers/unifT2271.c
	SetWriteHandler(0x6000, 0x7FFF, BMCT2271LoWrite);
	SetReadHandler(0x8000, 0xFFFF, BMCT2271HiRead);
}

void BMCT2271_Init(CartInfo *info) {
	MMC3_Init(info, 8, 0);
	MMC3_pwrap = BMCT2271PW;
	MMC3_cwrap = BMCT2271CW;
	info->Power = BMCT2271Power;
	info->Reset = BMCT2271Reset;
<<<<<<< HEAD:src/mappers/unif_t-227-1.c
	GameStateRestore = BMCT2271Restore;
	AddExState(EXPREGS, 1, 0, "EXPR");
	AddExState(&last, 1, 0, "LAST");
	AddExState(&reset_flag, 1, 0, "RSTF");
=======
	AddExState(&reg, 1, 0, "EXPR");
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_):src/mappers/unifT2271.c
}
