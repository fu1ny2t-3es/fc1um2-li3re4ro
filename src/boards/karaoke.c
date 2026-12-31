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

#include "mapinc.h"

extern uint32_t ROM_size;
static uint8_t latche;

<<<<<<< HEAD
static void Sync(void) {
	if (latche & 0x10)
		setprg16(0x8000, latche & 7);
	else /* the expansion ROM, or the last bank without it */
		setprg16(0x8000, ROM_size > 8 ? (latche & 7) | 8 : 7);
	setmirror(latche & 0x20 ? MI_H : MI_V);
=======
static void M188Sync(void) {
	if (latche) {
		if (latche & 0x10)
			setprg16(0x8000, (latche & 7));
		else
			setprg16(0x8000, (latche & 7) | 8);
	} else
		setprg16(0x8000, 7 + (ROM_size >> 4));
>>>>>>> 55d09626 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

static void M188Write(uint32 A, uint8 V) {
	latche = V;
	M188Sync();
}

static uint8 M188ExtDev(uint32 A) { return 3; }

static void M188Power(void) {
	latche = 0;
	M188Sync();
	setchr8(0);
	setprg16(0xc000, 0x7);
	SetReadHandler(0x6000, 0x7FFF, M188ExtDev);
	SetReadHandler(0x8000, 0xFFFF, CartBR);
	SetWriteHandler(0x8000, 0xFFFF, M188Write);
}

static void M188StateRestore(int version) {
	M188Sync();
}

void Mapper188_Init(CartInfo *info) {
	info->Power = M188Power;
	GameStateRestore = M188StateRestore;
	AddExState(&latche, 1, 0, "LATC");
}
