/* FCE Ultra - NES/Famicom Emulator
 *
 * Copyright notice for this file:
 *  Copyright (C) 2009 CaH4e3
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
 * All regs access only by READ
 *
 * 5000 - I/O - when read, 0 goes to tape output
 *  ---m3210
 *  3210 - lower scancode nibble
 *  m         - tape input bit
 * 5001 - I
 *  ----7654
 *  7654 - higher scancode nibble
 * 5002 - I   - reset scancode buffer, ready to new input
 * 5004 - O   - when read, 1 goes to tape output
 *
 */

#include "mapinc.h"

<<<<<<< HEAD:src/mappers/unif_transformer.c
<<<<<<< HEAD
static uint8_t *WRAM = NULL;
static uint32_t WRAMSIZE;
=======
static uint8 *WRAM = NULL;

#ifndef WRAM_SIZE
#define WRAM_SIZE 8192
#endif
>>>>>>> 0daf5c03 (Update libretro_core_options.h)

<<<<<<< HEAD
const char *GetKeyboard(void);
=======
char *GetKeyboard(void); /* forward declaration */
<<<<<<< HEAD:src/mappers/unif_transformer.c
>>>>>>> 8b8742b5 (Update libretro_core_options.h)
=======
=======
char *GetKeyboard(void);
>>>>>>> f6dccad9 (Update libretro_core_options.h):src/mappers/unifTransformer.c
>>>>>>> 5a7e845f (Update libretro_core_options.h):src/mappers/unifTransformer.c

static const char *TransformerKeys;
static char oldkeys[256];
static int32_t TransformerCycleCount, TransformerChar;

static void TransformerIRQHook(int a) {
	TransformerCycleCount += a;
	if (TransformerCycleCount >= 1000) {
		uint32_t i;
		TransformerCycleCount -= 1000;
		TransformerKeys = GetKeyboard();

		for (i = 0; i < 256; i++) {
			if (oldkeys[i] != TransformerKeys[i]) {
				if (oldkeys[i] == 0)
					TransformerChar = i;
				else
					TransformerChar = i | 0x80;
				X6502_IRQBegin(FCEU_IQEXT);
				memcpy(oldkeys, TransformerKeys, sizeof(oldkeys));
				break;
			}
		}
	}
}

<<<<<<< HEAD:src/mappers/unif_transformer.c
<<<<<<< HEAD
static DECLFR(TransformerRead) {
	uint8_t ret = 0;
=======
static uint8 TransformerRead(uint32 A) {
=======
static DECLFR(TransformerRead) {
>>>>>>> f6dccad9 (Update libretro_core_options.h):src/mappers/unifTransformer.c
	uint8 ret = 0;
>>>>>>> 3cd7a223 (Update libretro_core_options.h)
	switch (A & 3) {
	case 0: ret = TransformerChar & 15; break;
	case 1: ret = (TransformerChar >> 4); break;
	case 2: X6502_IRQEnd(FCEU_IQEXT); break;
	case 4: break;
	}
	return ret;
}

static void TransformerPower(void) {
	TransformerCycleCount = TransformerChar = 0;
	memset(oldkeys, 0, sizeof(oldkeys));
	setprg8r(0x10, 0x6000, 0);
	setprg16(0x8000, 0);
	setprg16(0xC000, ~0);
	setchr8(0);

	SetReadHandler(0x5000, 0x5004, TransformerRead);
	SetReadHandler(0x6000, 0x7FFF, CartBR);
	SetWriteHandler(0x6000, 0x7FFF, CartBW);
	SetReadHandler(0x8000, 0xFFFF, CartBR);
	FCEU_CheatAddRAM(WRAMSIZE >> 10, 0x6000, WRAM);

	MapIRQHook = TransformerIRQHook;
}

static void TransformerClose(void) {
}

void Transformer_Init(CartInfo *info) {
	info->Power = TransformerPower;
	info->Close = TransformerClose;
<<<<<<< HEAD:src/mappers/unif_transformer.c
<<<<<<< HEAD

	WRAMSIZE = 8192;
	WRAM = (uint8_t*)FCEU_gmalloc(WRAMSIZE);
	SetupCartPRGMapping(0x10, WRAM, WRAMSIZE, 1);
=======
	WRAM = (uint8*)FCEU_gmalloc(WRAM_SIZE);
	SetupCartPRGMapping(0x10, WRAM, WRAM_SIZE, 1);
>>>>>>> 0daf5c03 (Update libretro_core_options.h)
=======

	WRAMSIZE = 8192;
	WRAM = (uint8*)FCEU_gmalloc(WRAMSIZE);
	SetupCartPRGMapping(0x10, WRAM, WRAMSIZE, 1);
>>>>>>> f6dccad9 (Update libretro_core_options.h):src/mappers/unifTransformer.c
	if (info->battery) {
		info->SaveGame[0] = WRAM;
		info->SaveGameLen[0] = WRAMSIZE;
	}
<<<<<<< HEAD:src/mappers/unif_transformer.c
<<<<<<< HEAD
	AddExState(WRAM, WRAMSIZE, 0, "WRAM");
	AddExState(oldkeys, sizeof(oldkeys), 0, "KEYS");
	AddExState(&TransformerCycleCount, 4, 1, "CYCC");
	AddExState(&TransformerChar, 4, 1, "CHAR");
=======
	AddExState(WRAM, WRAM_SIZE, 0, "WRAM");
>>>>>>> 77d68ed6 (Update libretro_core_options.h)
=======
	AddExState(WRAM, WRAMSIZE, 0, "WRAM");
>>>>>>> 5a7e845f (Update libretro_core_options.h):src/mappers/unifTransformer.c
}
