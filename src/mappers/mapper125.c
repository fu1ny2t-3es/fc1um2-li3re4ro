/* FCEUmm - NES/Famicom Emulator
 *
 * Copyright notice for this file:
 *  Copyright (C) 2007 CaH4e3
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
 *
 * NES 2.0 Mapper 125 - UNL-M125
 * FDS Conversion - Monty no Doki Doki Daisassō, Monty on the Run, cartridge code M125
 *
 */

#include "mapinc.h"
#include "fdssound.h"

<<<<<<< HEAD
<<<<<<< HEAD
static uint8_t reg;
static uint8_t *WRAM = NULL;
static uint32_t WRAMSIZE;
=======
static uint8 reg;
static uint8 *WRAM = NULL;

#ifndef WRAM_SIZE
#define WRAM_SIZE 8192
#endif
>>>>>>> 4cb56bf0 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

static SFORMAT StateRegs[] =
{
	{ &reg, 1, "REG" },
=======
static uint8 prg;

static SFORMAT StateRegs[] = {
	{ &prg, 1, "PREG" },
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	{ 0 }
};

static void Sync(void) {
	setprg8(0x6000, prg);
	setprg8(0x8000, ~3);
	setprg8(0xa000, ~2);
	setprg8r(0x10, 0xC000, 0);
	setprg8(0xE000, ~0);
	setchr8(0);
}

static DECLFW(M125WritePRG) {
	prg = V;
	Sync();
}

<<<<<<< HEAD
static void LH32Power(void) {
	FDSSoundPower();
	reg = 0;
=======
static void M125Power(void) {
	prg = 0;
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	Sync();
	FDSSound_Power();
	SetReadHandler(0x6000, 0xFFFF, CartBR);
	SetWriteHandler(0x6000, 0x6000, M125WritePRG);
	SetWriteHandler(0xC000, 0xDFFF, CartBW);
<<<<<<< HEAD
<<<<<<< HEAD
	SetWriteHandler(0x6000, 0x7FFF, LH32Write);
	FCEU_CheatAddRAM(WRAMSIZE >> 10, 0x6000, WRAM);
=======
	SetWriteHandler(0x6000, 0x6000, LH32Write);
	FCEU_CheatAddRAM(WRAM_SIZE >> 10, 0x6000, WRAM);
>>>>>>> 05714627 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
	FCEU_CheatAddRAM(WRAMSIZE >> 10, 0x6000, WRAM);
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

static void M125Close(void) {
}

static void StateRestore(int version) {
	Sync();
}

<<<<<<< HEAD
void LH32_Init(CartInfo *info) {
	info->Power = LH32Power;
	info->Close = LH32Close;

<<<<<<< HEAD
	WRAMSIZE = 8192;
	WRAM = (uint8_t*)FCEU_gmalloc(WRAMSIZE);
	SetupCartPRGMapping(0x10, WRAM, WRAMSIZE, 1);
	AddExState(WRAM, WRAMSIZE, 0, "WRAM");
=======
	WRAM = (uint8*)FCEU_gmalloc(WRAM_SIZE);
	SetupCartPRGMapping(0x10, WRAM, WRAM_SIZE, 1);
	AddExState(WRAM, WRAM_SIZE, 0, "WRAM");
>>>>>>> 4cb56bf0 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

=======
void Mapper125_Init(CartInfo *info) {
	info->Power = M125Power;
	info->Close = M125Close;
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	GameStateRestore = StateRestore;
	AddExState(StateRegs, ~0, 0, NULL);

	WRAMSIZE = 8192;
	WRAM = (uint8*)FCEU_gmalloc(WRAMSIZE);
	SetupCartPRGMapping(0x10, WRAM, WRAMSIZE, 1);
	AddExState(WRAM, WRAMSIZE, 0, "WRAM");
}
