/* FCEUmm - NES/Famicom Emulator
 *
 * Copyright notice for this file:
 *  Copyright (C) 2012 CaH4e3
 *  Copyright (C) 2020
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

/* added 2020-2-15
 * Street Fighter 3, Mortal Kombat II, Dragon Ball Z 2, Mario & Sonic 2 (JY-016)
 * 1995 Super HIK 4-in-1 (JY-016), 1995 Super HiK 4-in-1 (JY-017)
 * submapper 1 - Super Fighter III
 * NOTE: nesdev's notes for IRQ is different that whats implemented here
 */

#include "mapinc.h"

<<<<<<< HEAD
static uint8_t cregs[4], pregs[2];
static uint8_t IRQCount, IRQa;
static uint8_t submapper;
static uint8_t outerbank;
static uint8_t mirr;
<<<<<<< HEAD
static uint16_t IRQLatch;	/* submapper 1 */
static int32_t IRQClocks;
=======
=======
static uint8 chr[4], prg[2];
static uint8 outerbank;
static uint8 mirr;
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

static uint8 IRQa;
static uint8 IRQPrescaler;
static uint8 IRQCount;
static int16 IRQCount16;

static SFORMAT StateRegs[] = {
	{ chr, 4, "CREG" },
	{ prg, 2, "PREG" },
	{ &IRQa, 1, "IRQA" },
	{ &IRQPrescaler, 1, "IRQP" },
	{ &IRQCount, 1, "IRQC" },
	{ &IRQCount16, 4, "IRQ2" },
	{ &outerbank, 1, "OUTB" },
	{ &mirr, 1, "MIRR" },
	{ 0 }
};

static SFORMAT StateRegs1[] =
{
	{ &IRQLatch, 2 | FCEUSTATE_RLSB, "IRQL" },
	{ &IRQClocks, 4 | FCEUSTATE_RLSB, "IRQK" },
	{ 0 }
};

static void Sync(void) {
	/*	FCEU_printf("P0:%02x P1:%02x outerbank:%02x\n", prg[0], prg[1], outerbank);*/
	setprg8(0x8000, ((outerbank << 3) & ~0x0F) | prg[0]);
	setprg8(0xa000, ((outerbank << 3) & ~0x0F) | prg[1]);
	setprg8(0xc000, ((outerbank << 3) & ~0x0F) | 0x0E);
	setprg8(0xe000, ((outerbank << 3) & ~0x0F) | 0x0F);

<<<<<<< HEAD
	if (submapper == 1) {
		setprg16(0xc000, ~0);
		setmirror(mirr ^ 1);
=======
	setchr2(0x0000, ((outerbank << 8) & 0x100) | chr[0]);
	setchr2(0x0800, ((outerbank << 8) & 0x100) | chr[1]);
	setchr2(0x1000, ((outerbank << 8) & 0x100) | chr[2]);
	setchr2(0x1800, ((outerbank << 8) & 0x100) | chr[3]);

	if (iNESCart.submapper != 0) {
		setmirror((mirr & 0x01) ^ 0x01);
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	}
}

static DECLFW(M091CHRWrite) {
	if (iNESCart.submapper == 1) {
		switch (A & 0x07) {
		case 0:
		case 1:
		case 2:
		case 3:
			chr[A & 0x03] = V;
			Sync();
			break;
		case 4:
		case 5:
			mirr = V;
			Sync();
			break;
		case 6:
			IRQCount16 = (IRQCount16 & 0xFF00) | V;
			break;
		case 7:
			IRQCount16 = (IRQCount16 & 0x00FF) | (V << 8);
			break;
		}
	} else {
		chr[A & 0x03] = V;
		Sync();
	}
}

static DECLFW(M091IRQWrite) {
	switch (A & 0x03) {
	case 0:
	case 1:
		prg[A & 0x01] = V;
		Sync();
		break;
	case 2:
<<<<<<< HEAD
	case 3: cregs[A & 3] = V; Sync(); break;
	case 4:
<<<<<<< HEAD
	case 5: mirr = ~A & 1; Sync(); break;
	case 6: IRQLatch = (IRQLatch & 0xFF00) | V; break;
	case 7: IRQLatch = (IRQLatch & 0x00FF) | (V << 8); break;
	default: /*FCEU_printf("A:%04x V:%02x\n", A, V);*/ break;
	}
}

static DECLFW(M91Write1) {
	if (submapper == 1) {
		switch (A & 7) {
		case 0:
		case 1: pregs[A & 1] = V; Sync(); break;
		case 6: IRQa = 0; X6502_IRQEnd(FCEU_IQEXT); break;
		case 7: IRQa = 1; IRQClocks = IRQLatch * 4; X6502_IRQEnd(FCEU_IQEXT); break;
		}
		return;
	}
=======
	case 5: mirr = V & 1; Sync(); break;
	default: break;
	}
}

static void M91Write1(uint32 A, uint8 V) {
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	switch (A & 3) {
	case 0:
	case 1: pregs[A & 1] = V; Sync(); break;
	case 2: IRQa = IRQCount = 0; X6502_IRQEnd(FCEU_IQEXT); break;
	case 3: IRQa = 1; X6502_IRQEnd(FCEU_IQEXT); break;
	}
}

static void M91Write2(uint32 A, uint8 V) {
	outerbank = A & 7;
=======
		IRQa = IRQCount = 0;
		X6502_IRQEnd(FCEU_IQEXT);
		break;
	case 3:
		IRQa = 1;
		IRQPrescaler = 3;
		X6502_IRQEnd(FCEU_IQEXT);
		break;
	}
}

static DECLFW(M091OuterBankWrite) {
	outerbank = A & 0xFF;
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	Sync();
}

<<<<<<< HEAD
static void M91Power(void) {
	FCEUSS_ClearRegs(StateRegs);
<<<<<<< HEAD
	FCEUSS_ClearRegs(StateRegs1);
	Sync();
	SetReadHandler(0x8000, 0xffff, CartBR);
	SetWriteHandler(0x6000, 0x6fff, M91Write0);
	SetWriteHandler(0x7000, 0x7fff, M91Write1);
	if (submapper != 1)
		SetWriteHandler(0x8000, 0x9fff, M91Write2);
=======
=======
static void M091Power(void) {
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	Sync();
	SetReadHandler(0x8000, 0xFFFF, CartBR);
	SetWriteHandler(0x6000, 0x6FFF, M091CHRWrite);
	SetWriteHandler(0x7000, 0x7FFF, M091IRQWrite);
	SetWriteHandler(0x8000, 0x9FFF, M091OuterBankWrite);
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

static void M091HBHook(void) {
	if ((IRQCount < 8) && IRQa) {
		IRQCount++;
		if (IRQCount >= 8) {
			X6502_IRQBegin(FCEU_IQEXT);
		}
	}
}

<<<<<<< HEAD
/* counts down by five in every four cycles */
static void FP_FASTAPASS(1) M91IRQCPUHook(int a) {
	if (IRQa) {
		IRQClocks -= a * 5;
		if (IRQClocks <= 0) {
			IRQa = 0;
=======
static void M091IRQHook(int a) {
	IRQPrescaler += a;
	if (IRQPrescaler >= 4) {
		IRQPrescaler -= 4;
		IRQCount16 -= 5;
		if ((IRQCount16 <= 0) && IRQa) {
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
			X6502_IRQBegin(FCEU_IQEXT);
		}
	}
}

static void StateRestore(int version) {
	Sync();
}

<<<<<<< HEAD
void Mapper91_Init(CartInfo *info) {
	submapper = 0;
	/* Super Fighter III */
	if (info->submapper == 1) submapper = info->submapper;
	info->Power = M91Power;
	if (submapper == 1) {
		MapIRQHook = M91IRQCPUHook;
		AddExState(&StateRegs1, ~0, 0, 0);
	} else
		GameHBIRQHook = M91IRQHook;
=======
void Mapper091_Init(CartInfo *info) {
	info->Power = M091Power;
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	GameStateRestore = StateRestore;
	AddExState(StateRegs, ~0, 0, NULL);
	if (info->submapper == 1) {
		MapIRQHook = M091IRQHook;
	} else {
		GameHBIRQHook = M091HBHook;
	}
}
