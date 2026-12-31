/* FCE Ultra - NES/Famicom Emulator
 *
 * Copyright notice for this file:
 *  Copyright (C) 2003 Xodnizel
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
#include "share.h"

static uint32_t bs, bss;
static uint32_t boop;

<<<<<<< HEAD
SFORMAT FCEU_TopRiderState[] = {
	{ &bs, 4 | FCEUSTATE_RLSB, "TRBS" },
	{ &bss, 4 | FCEUSTATE_RLSB, "TRSS" },
	{ &boop, 4 | FCEUSTATE_RLSB, "TRBP" },
	{ 0 }
};

=======
<<<<<<< HEAD
>>>>>>> f5deee33 (Update libretro_core_options.h)
static uint8_t FP_FASTAPASS(2) Read(int w, uint8_t ret) {
=======
static uint8 Read(int w, uint8 ret) {
>>>>>>> d5085b8d (Update libretro_core_options.h)
	if (w) {
		ret |= (bs & 1) << 3;
		ret |= (boop & 1) << 4;
		bs >>= 1;
		boop >>= 1;
	}
	return(ret);
}

<<<<<<< HEAD
<<<<<<< HEAD
static void FP_FASTAPASS(1) Write(uint8_t V) {
	bs = bss;
}

static void FP_FASTAPASS(2) Update(void *data, int arg) {
	bss = *(uint8_t*)data;
=======
static void Write(uint8 V) { bs = bss; }
=======
static void Write(uint8 V) {
	bs = bss;
}
>>>>>>> a1c8c17c (Update libretro_core_options.h)

static void Update(void *data, int arg) {
	bss = *(uint8*)data;
>>>>>>> d5085b8d (Update libretro_core_options.h)
	bss |= bss << 8;
	bss |= bss << 8;
}

static INPUTCFC TopRider = { Read, Write, 0, Update, 0, 0 };

<<<<<<< HEAD
<<<<<<< HEAD
INPUTCFC *FCEU_InitTopRider(void) {
	bs = bss = boop = 0;
	return(&TopRider);
}

=======
INPUTCFC *FCEU_InitTopRider(void) { return(&TopRider); }
>>>>>>> f5deee33 (Update libretro_core_options.h)
=======
INPUTCFC *FCEU_InitTopRider(void) {
	return(&TopRider);
}

>>>>>>> 600fc274 (Update libretro_core_options.h)
