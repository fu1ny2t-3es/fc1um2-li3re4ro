/* FCEUmm - NES/Famicom Emulator
 *
 * Copyright notice for this file:
 *  Copyright (C) 2012 CaH4e3
 *  Copyright (C) 2002 Xodnizel
 *  Copyright (C) 2023-2024 negativeExponent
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

#include "mapinc.h"

<<<<<<< HEAD
static uint8_t preg[3], creg[6], isExMirr;
static uint8_t mirr, cmd, wram_enable, wram[256];
static uint8_t mcache[8];
static uint32_t lastppu;
<<<<<<< HEAD
static uint8_t lastmirr;	/* the nametable in effect, always mcache[lastppu] */
=======
=======
static uint8 prg[3], chr[6], mirr;
static uint8 wram[256];
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

static SFORMAT StateRegs[] = {
	{ prg, 3, "PREG" },
	{ chr, 6, "CREG" },
	{ &mirr, 1, "MIRR" },
<<<<<<< HEAD
	{ &wram_enable, 1, "WRME" },
	{ 0 }
};

static SFORMAT StateRegs95[] =
{
	{ &cmd, 1, "CMDR" },
	{ preg, 3, "PREG" },
	{ creg, 6, "CREG" },
	{ mcache, 8, "MCCH" },
	{ &lastppu, 4 | FCEUSTATE_RLSB, "LPPU" },
	{ 0 }
};

static SFORMAT StateRegs207[] =
{
	{ preg, 3, "PREG" },
	{ creg, 6, "CREG" },
	{ mcache, 8, "MCCH" },
	{ &lastppu, 4 | FCEUSTATE_RLSB, "LPPU" },
=======
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	{ 0 }
};

static void Sync(void) {
	setprg8(0x8000, prg[0]);
	setprg8(0xA000, prg[1]);
	setprg8(0xC000, prg[2]);
	setprg8(0xE000, ~0);
<<<<<<< HEAD
	setchr2(0x0000, (creg[0] >> 1) & 0x3F);
	setchr2(0x0800, (creg[1] >> 1) & 0x3F);
	setchr1(0x1000, creg[2]);
	setchr1(0x1400, creg[3]);
	setchr1(0x1800, creg[4]);
	setchr1(0x1C00, creg[5]);
	if (isExMirr) {
		lastmirr = mcache[lastppu];
		setmirror(MI_0 + lastmirr);
	} else
		setmirror(mirr);
=======

	setchr2(0x0000, chr[0] >> 1);
	setchr2(0x0800, chr[1] >> 1);
	setchr1(0x1000, chr[2]);
	setchr1(0x1400, chr[3]);
	setchr1(0x1800, chr[4]);
	setchr1(0x1C00, chr[5]);

	if (iNESCart.mapper == 207) {
		setmirrorw(chr[0] >>7, chr[0] >>7, chr[1] >>7, chr[1] >>7);
	} else {
		setmirror(mirr & 0x01);
	}
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

static DECLFW(M080RamWrite) {
	wram[A & 0xFF] = V;
}

static DECLFR(M080RamRead) {
	return wram[A & 0xFF];
}

static DECLFW(M080Write) {
	switch (A) {
	case 0x7EF0:
	case 0x7EF1:
	case 0x7EF2:
	case 0x7EF3:
	case 0x7EF4:
	case 0x7EF5:
		chr[A & 0x07] = V;
		Sync();
		break;
	case 0x7EF6:
		mirr = V;
		Sync();
		break;
	case 0x7EF8:
		break;
	case 0x7EFA:
	case 0x7EFB:
	case 0x7EFC:
	case 0x7EFD:
	case 0x7EFE:
	case 0x7EFF:
		prg[(A - 0x7EFA) >> 1] = V;
		Sync();
		break;
	}
}

<<<<<<< HEAD
<<<<<<< HEAD
static void FP_FASTAPASS(1) MExMirrPPU(uint32_t A) {
<<<<<<< HEAD
	uint8_t curmirr;
=======
	static int8_t lastmirr = -1, curmirr;
=======
static void MExMirrPPU(uint32 A) {
	static int8 lastmirr = -1, curmirr;
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 55d09626 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	if (A < 0x2000) {
		lastppu = A >> 10;
		curmirr = mcache[lastppu];
		if (curmirr != lastmirr) {
			setmirror(MI_0 + curmirr);
			lastmirr = curmirr;
		}
	}
}

static void M80Power(void) {
	memset(preg, 0, sizeof(preg));
	memset(creg, 0, sizeof(creg));
	mirr = 0;
	wram_enable = 0xFF;
=======
static void M080Power(void) {
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	Sync();
	SetReadHandler(0x7F00, 0x7FFF, M080RamRead);
	SetWriteHandler(0x7F00, 0x7FFF, M080RamWrite);
	SetWriteHandler(0x7EF0, 0x7EFF, M080Write);
	SetReadHandler(0x8000, 0xFFFF, CartBR);
}

static void M207Power(void) {
<<<<<<< HEAD
	memset(preg, 0, sizeof(preg));
	memset(creg, 0, sizeof(creg));
	memset(mcache, 0, sizeof(mcache));
	lastppu = 0;
	Sync();
	SetWriteHandler(0x7EF0, 0x7EFF, M80Write);
	SetReadHandler(0x8000, 0xFFFF, CartBR);
}

static void M95Power(void) {
	memset(preg, 0, sizeof(preg));
	memset(creg, 0, sizeof(creg));
	memset(mcache, 0, sizeof(mcache));
	lastppu = 0;
	preg[2] = ~1;
	cmd = 0;
	Sync();
	SetWriteHandler(0x8000, 0xFFFF, M95Write);
=======
	Sync();
	SetWriteHandler(0x7EF0, 0x7EFF, M080Write);
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	SetReadHandler(0x8000, 0xFFFF, CartBR);
}

static void StateRestore(int version) {
	lastppu &= 7;	/* an index into mcache */
	Sync();
}

<<<<<<< HEAD
void Mapper80_Init(CartInfo *info) {
	memset(wram, 0, sizeof(wram));
	isExMirr = 0;
	info->Power = M80Power;
=======
void Mapper080_Init(CartInfo *info) {
	info->Power = M080Power;
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	GameStateRestore = StateRestore;
	AddExState(StateRegs, ~0, 0, NULL);
	if (info->battery) {
		info->SaveGame[0] = wram;
		info->SaveGameLen[0] = 256;
		AddExState(wram, sizeof(wram), 0, "WRAM");
	}
}

void Mapper207_Init(CartInfo *info) {
	info->Power = M207Power;
	GameStateRestore = StateRestore;
	AddExState(StateRegs, ~0, 0, NULL);
}
