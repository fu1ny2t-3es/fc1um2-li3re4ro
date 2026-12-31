/* FCEUmm - NES/Famicom Emulator
 *
 * Copyright notice for this file:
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

/* Mapper 369 (BMC-N49C-300) - Super Mario Bros. Party multicart */

#include "mapinc.h"
#include "mmc3.h"

<<<<<<< HEAD
static uint8_t mode;
static uint8_t mmc3_count, mmc3_latch, mmc3_enabled, mmc3_reload;
static uint8_t smb2_reg;
static uint8_t smb2j_enabled;
static uint16_t smb2j_count;
<<<<<<< HEAD
/* What is mapped, which modes other than the five below leave alone. */
static uint8_t prgBank[4], wramMapped;
static uint16_t chrBank[8];

static SFORMAT StateRegs[] = {
	{ &mode, 1, "MODE" },
	{ &mmc3_reload, 1, "IRQR" },
	{ &mmc3_count, 1, "IRQC" },
	{ &mmc3_latch, 1, "IRQL" },
	{ &mmc3_enabled, 1, "IRQA" },
	{ &smb2_reg, 1, "MBRG" },
	{ &smb2j_enabled, 1, "MIRQ" },
	{ &smb2j_count, 2 | FCEUSTATE_RLSB, "MIQC" },
	{ prgBank, 4, "PRGB" },
	{ &wramMapped, 1, "WRMP" },
	{ chrBank, 16 | FCEUSTATE_RLSB_ARRAY(2), "CHRB" },
=======
=======
static uint8 reg;
static uint8 smb2j;
static uint8 IRQa;
static uint16 IRQCount;
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

static SFORMAT StateRegs[] = {
	{ &reg, 1, "MODE" },
	{ &smb2j, 1, "SMB2" },
	{ &IRQa, 1, "MIQA" },
	{ &IRQCount, 2, "MIQC" },
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	{ 0 }
};

<<<<<<< HEAD
static void SyncPRG(uint32_t A, uint8_t V) {
	int i, all = 0;
	switch (mode) {
=======
static void M369PW(uint16 A, uint16 V) {
	uint8 mask = (reg == 0xFF) ? 0x1F : 0x0F;
	uint8 base = (reg == 0xFF) ? 0x20 : 0x10;

	setprg8(A, (base & ~mask) | (V & mask));
}

static void M369CW(uint16 A, uint16 V) {
	uint16 mask = (reg == 0xFF) ? 0xFF : 0x7F;
	uint16 base = (reg == 0xFF) ? 0x100 : 0x80;

	setchr1(A, (base & ~mask) | (V & mask));
}

static void M369Sync(void) {
	switch (reg) {
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	case 0x00:
	case 0x01: /* NROM */
<<<<<<< HEAD
		for (i = 0; i < 4; i++)
			prgBank[i] = mode << 2 | i;
		all = 1;
		break;
	case 0x13: /* Mapper 40 */
		wramMapped = 0;
		prgBank[0] = 0x0C;
		prgBank[1] = 0x0D;
		prgBank[2] = smb2_reg | 0x08;
		prgBank[3] = 0x0F;
		all = 1;
		break;
	case 0x37: /* MMC3 128 PRG */
		wramMapped = 1;
		prgBank[(A >> 13) & 3] = (V & 0x0F) | 0x10;
		break;
	case 0xFF: /* MMC3 256 PRG */
		wramMapped = 1;
		prgBank[(A >> 13) & 3] = (V & 0x1F) | 0x20;
		break;
=======
		setprg32(0x8000, reg);
		setchr8(reg & 0x03);
		break;
	case 0x13: /* SMB2J */
		setprg8r(0, 0x6000, 0x0E);
		setprg8(0x8000, 0x0C);
		setprg8(0xA000, 0x0D);
		setprg8(0xC000, 0x08 | (smb2j & 0x03));
		setprg8(0xE000, 0x0F);
		setchr8(reg & 0x03);
		break;
	case 0x37: /* MMC3: 128 KiB CHR */
	case 0xFF: /* MMC3: 256 KiB CHR */
		setprg8r(0x10, 0x6000, 0);
		MMC3_FixPRG();
		MMC3_FixCHR();
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	}
	if (wramMapped)
		setprg8r(0x10, 0x6000, 0);
	else
		setprg8(0x6000, 0x0E);
	if (all) {
		for (i = 0; i < 4; i++)
			setprg8(0x8000 + i * 0x2000, prgBank[i]);
	} else
		setprg8(A, prgBank[(A >> 13) & 3]);
}

<<<<<<< HEAD
static void SyncCHR(uint32_t A, uint8_t V) {
	int i;
	switch (mode) {
	case 0x00:
	case 0x01: /* NROM */
	case 0x13: /* Mapper 40 */
		for (i = 0; i < 8; i++)
			chrBank[i] = (mode & 0x03) << 3 | i;
		setchr8(mode & 0x03);
		return;
	case 0x37: /* MMC3 128 CHR */
		chrBank[(A >> 10) & 7] = (V & 0x7F) | 0x80;
		break;
	case 0xFF: /* MMC3 256 CHR */
		chrBank[(A >> 10) & 7] = (V & 0xFF) | 0x100;
		break;
=======
static DECLFW(M369WriteLo) {
	if (A & 0x100) {
		reg = V;
		M369Sync();
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	}
	setchr1(A, chrBank[(A >> 10) & 7]);
}

static DECLFW(M369Write) {
	switch (A & 0xE000) {
	case 0x8000:
		if (reg == 0x13) {
			IRQa = 0;
			X6502_IRQEnd(FCEU_IQEXT);
		}
		if (A & 0x01) {
			mmc3.reg[mmc3.cmd & 0x07] = V;
			M369Sync();
		} else {
			mmc3.cmd = V;
			M369Sync();
		}
		break;
	case 0xA000:
		if (reg == 0x13) {
			IRQa = (V & 0x02) != 0;
		}
		MMC3_CMDWrite(A, V);
		break;
	case 0xC000:
		MMC3_IRQWrite(A, V);
		break;
	case 0xE000:
		if (reg == 0x13) {
			smb2j = V;
			M369Sync();
		}
		MMC3_IRQWrite(A, V);
		break;
	}
}

static void SMB2JIRQHook(int a) {
	if (reg == 0x13) {
		if (IRQa) {
			IRQCount += a;
			if (IRQCount >= 4096) {
				IRQCount -= 4096;
				X6502_IRQBegin(FCEU_IQEXT);
			}
		}
	}
}

static void MMC3IRQHook(void) {
<<<<<<< HEAD
	int32_t count = mmc3_count;

	if (mode == 0x13)
		return;
	
	if (!count || mmc3_reload) {
		mmc3_count = mmc3_latch;
		mmc3_reload = 0;
	} else
		mmc3_count--;
	if (count && !mmc3_count && mmc3_enabled)
		X6502_IRQBegin(FCEU_IQEXT);
=======
	if (reg != 0x13) {
		MMC3_IRQHBHook();
	}
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

static void M369Reset(void) {
	reg = smb2j = 0;
	IRQa = IRQCount = 0;
	MMC3_Reset();
	M369Sync();
}

static void StateRestore(int version) {
	M369Sync();
}

static void M369Power(void) {
<<<<<<< HEAD
	mode = 0;
	wramMapped = 1;
	smb2_reg = 0;
	smb2j_enabled = 0;
	smb2j_count = 0;
	mmc3_count = mmc3_latch = mmc3_enabled = 0;
	GenMMC3Power();
=======
	reg = smb2j = 0;
	IRQa = IRQCount = 0;
	MMC3_Power();
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	SetWriteHandler(0x4100, 0x4FFF, M369WriteLo);
	SetWriteHandler(0x8000, 0xFFFF, M369Write);
	M369Sync();
}

void Mapper369_Init(CartInfo *info) {
	MMC3_Init(info, 8, 0);
	MMC3_pwrap = M369PW;
	MMC3_cwrap = M369CW;
	info->Power = M369Power;
	info->Reset = M369Reset;
	MapIRQHook = SMB2JIRQHook;
	GameHBIRQHook = MMC3IRQHook;
	GameStateRestore = StateRestore;
	AddExState(StateRegs, ~0, 0, NULL);
}
