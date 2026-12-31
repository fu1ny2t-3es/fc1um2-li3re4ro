/* FCEUmm - NES/Famicom Emulator
 *
 * Copyright notice for this file:
 *  Copyright (C) 1998 BERO
 *  Copyright (C) 2003 Xodnizel
 *  Mapper 12 code Copyright (C) 2003 CaH4e3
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

/*  Code for emulating iNES mappers 4,12,44,45,47,49,52,74,114,115,116,118,
 119,165,205,245,249,250,254,361,366,367,373,392,472,555
*/

#include "mapinc.h"
#include "mmc3.h"

<<<<<<< HEAD
uint8_t MMC3_cmd;
static uint8_t *WRAM;
static uint32_t WRAMSIZE;
static uint8_t *CHRRAM;
static uint32_t CHRRAMSIZE;
uint8_t DRegBuf[8];
uint8_t EXPREGS[8];	/* For bootleg games, mostly. */
uint8_t A000B, A001B;
uint8_t mmc3opts = 0;
=======
MMC3 mmc3;
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

static uint8_t IRQCount, IRQLatch, IRQa;
static uint8_t IRQReload;
static uint8_t submapper;

static SFORMAT MMC3_StateRegs[] =
{
	{ mmc3.reg, 8, "REGS" },
	{ &mmc3.cmd, 1, "CMD" },
	{ &mmc3.mirr, 1, "A000" },
	{ &mmc3.wram, 1, "A001" },
	{ &IRQReload, 1, "IRQR" },
	{ &IRQCount, 1, "IRQC" },
	{ &IRQLatch, 1, "IRQL" },
	{ &IRQa, 1, "IRQA" },
	{ 0 }
};

<<<<<<< HEAD
static int isRevB = 1;
static int isMMC6;	/* or NEC's: as the older revision, but $C001 always has it interrupt */
=======
static void GENFIXPRG(void);
static void GENFIXCHR(void);
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

<<<<<<< HEAD
void (*pwrap)(uint32_t A, uint8_t V);
void (*cwrap)(uint32_t A, uint8_t V);
void (*mwrap)(uint8_t V);
=======
static void GENPWRAP(uint16 A, uint16 V);
static void GENCWRAP(uint16 A, uint16 V);
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

int isRevB = 1;

void (*MMC3_FixPRG)(void);
void (*MMC3_FixCHR)(void);
void (*MMC3_FixMIR)(void);

void (*MMC3_pwrap)(uint16 A, uint16 V);
void (*MMC3_cwrap)(uint16 A, uint16 V);

static void GENCWRAP(uint16 A, uint16 V) {
	setchr1(A, V & 0xFF);
}

static void GENPWRAP(uint16 A, uint16 V) {
	setprg8(A, (V & 0x7F));
}

/* ----------------------------------------------------------------------
 * ------------------------- Generic MM3 Code ---------------------------
 * ----------------------------------------------------------------------
 */

<<<<<<< HEAD
int MMC3CanWriteToWRAM(void) {
	return ((A001B & 0x80) && !(A001B & 0x40));
}

static void MMC3_hb (void);
static void MMC3_hb_KickMasterHack (void);
static void MMC3_hb_PALStarWarsHack (void);
void FixMMC3PRG(int V) {
	if (V & 0x40) {
		pwrap(0xC000, DRegBuf[6]);
		pwrap(0x8000, ~1);
	} else {
		pwrap(0x8000, DRegBuf[6]);
		pwrap(0xC000, ~1);
=======
uint8 MMC3_GetPRGBank(int V) {
	if ((~V & 0x01) && (mmc3.cmd & 0x40)) {
		V ^= 0x02;
>>>>>>> 37453f6 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	}
<<<<<<< HEAD
	pwrap(0xA000, DRegBuf[7]);
	pwrap(0xE000, ~0);
	/* Enable or disable the Kick Master hack on multicarts */
	if (CartBR(0xF885) == 0xA2 && CartBR(0xF886) == 0x08 && CartBR(0xF887) == 0xCA && CartBR(0xF888) == 0xD0 &&
	    CartBR(0xF894) == 0x20 && CartBR(0xF895) == 0xA7 && CartBR(0xF896) == 0xFA && CartBR(0xF897) == 0xAD) { 
		/* Kick Master is active. If the previous Horizontal Blanking handler was the standard MMC3 handler, switch it to the Kick-Master-specific one. */
		if (GameHBIRQHook == MMC3_hb) GameHBIRQHook = MMC3_hb_KickMasterHack;
	} else {
		/* Kick Master is not or no longer active. If the previous handler was the Kick-Master-specific one, switch it to the standard MMC3 one. */
		if (GameHBIRQHook == MMC3_hb_KickMasterHack) GameHBIRQHook = MMC3_hb;
	}
=======
	if (V & 0x02) {
		return (0xFE | (V & 0x01));
	}
	return mmc3.reg[6 | (V & 0x01)];
>>>>>>> 15c1ee6c (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

uint8 MMC3_GetCHRBank(int V) {
	if (mmc3.cmd & 0x80) {
		V ^= 0x04;
	}
	if (V & 0x04) {
		return mmc3.reg[V - 2];
	}
	return ((mmc3.reg[V >> 1] & ~0x01) | (V & 0x01));
}

int MMC3_WramIsWritable(void) {
	return ((mmc3.wram & 0x80) && !(mmc3.wram & 0x40)) ? TRUE : FALSE;
}

static void GENFIXPRG(void) {
	MMC3_pwrap(0x8000, MMC3_GetPRGBank(0));
	MMC3_pwrap(0xA000, MMC3_GetPRGBank(1));
	MMC3_pwrap(0xC000, MMC3_GetPRGBank(2));
	MMC3_pwrap(0xE000, MMC3_GetPRGBank(3));
}

static void GENFIXCHR(void) {
	MMC3_cwrap(0x0000, MMC3_GetCHRBank(0));
	MMC3_cwrap(0x0400, MMC3_GetCHRBank(1));
	MMC3_cwrap(0x0800, MMC3_GetCHRBank(2));
	MMC3_cwrap(0x0C00, MMC3_GetCHRBank(3));

	MMC3_cwrap(0x1000, MMC3_GetCHRBank(4));
	MMC3_cwrap(0x1400, MMC3_GetCHRBank(5));
	MMC3_cwrap(0x1800, MMC3_GetCHRBank(6));
	MMC3_cwrap(0x1C00, MMC3_GetCHRBank(7));
}

static void GENFIXMIR(void) {
	setmirror((mmc3.mirr & 0x01) ^ 0x01);
}

void MMC3_Reset(void) {
	IRQCount = IRQLatch = IRQa = mmc3.cmd = 0;
	mmc3.mirr = mmc3.wram = 0;

	mmc3.reg[0] = 0;
	mmc3.reg[1] = 2;
	mmc3.reg[2] = 4;
	mmc3.reg[3] = 5;
	mmc3.reg[4] = 6;
	mmc3.reg[5] = 7;
	mmc3.reg[6] = 0;
	mmc3.reg[7] = 1;

	MMC3_FixPRG();
	MMC3_FixCHR();
	MMC3_FixMIR();
}

DECLFW(MMC3_CMDWrite) {
	uint8 oldcmd = mmc3.cmd;
	/*	FCEU_printf("bs %04x %02x\n",A,V); */
	switch (A & 0xE001) {
	case 0x8000:
		mmc3.cmd = V;
		if ((oldcmd & 0x40) != (mmc3.cmd & 0x40)) {
			MMC3_FixPRG();
		}
		if ((oldcmd & 0x80) != (mmc3.cmd & 0x80)) {
			MMC3_FixCHR();
		}
		break;
	case 0x8001: {
		int cbase = (mmc3.cmd & 0x80) << 5;
		mmc3.reg[mmc3.cmd & 0x7] = V;
		switch (mmc3.cmd & 0x07) {
		case 0:
			MMC3_cwrap((cbase ^ 0x000), V & (~1));
			MMC3_cwrap((cbase ^ 0x400), V | 1);
			break;
		case 1:
			MMC3_cwrap((cbase ^ 0x800), V & (~1));
			MMC3_cwrap((cbase ^ 0xC00), V | 1);
			break;
		case 2:
			MMC3_cwrap(cbase ^ 0x1000, V);
			break;
		case 3:
			MMC3_cwrap(cbase ^ 0x1400, V);
			break;
		case 4:
			MMC3_cwrap(cbase ^ 0x1800, V);
			break;
		case 5:
			MMC3_cwrap(cbase ^ 0x1C00, V);
			break;
		case 6:
			if (mmc3.cmd & 0x40) {
				MMC3_pwrap(0xC000, V);
			} else {
				MMC3_pwrap(0x8000, V);
			}
			break;
		case 7:
			MMC3_pwrap(0xA000, V);
			break;
		}
		break;
	}
	case 0xA000:
		mmc3.mirr = V;
		MMC3_FixMIR();
		break;
	case 0xA001:
		mmc3.wram = V;
		break;
	}
}

DECLFW(MMC3_IRQWrite) {
	/*	FCEU_printf("%04x:%04x\n",A,V); */
	switch (A & 0xE001) {
	case 0xC000:
		IRQLatch = V;
		break;
	case 0xC001:
		IRQCount = 0;
		IRQReload = 1;
		break;
	case 0xE000:
		X6502_IRQEnd(FCEU_IQEXT);
		IRQa = 0;
		break;
	case 0xE001:
		IRQa = 1;
		break;
	}
}

<<<<<<< HEAD
static void ClockMMC3Counter(void) {
	int count = IRQCount | (IRQReload & isMMC6);
	if (!IRQCount || IRQReload) {
=======
DECLFW(MMC3_Write) {
	/*	FCEU_printf("bs %04x %02x\n",A,V); */
	switch (A & 0xE000) {
	case 0x8000:
	case 0xA000:
		MMC3_CMDWrite(A, V);
		break;
	case 0xC000:
	case 0xE000:
		MMC3_IRQWrite(A, V);
		break;
	}
}

void MMC3_IRQHBHook(void) {
	int count = IRQCount;
	if (!count || IRQReload) {
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
		IRQCount = IRQLatch;
		IRQReload = 0;
	} else {
		IRQCount--;
	}
	if ((count | isRevB) && !IRQCount && IRQa) {
		X6502_IRQBegin(FCEU_IQEXT);
	}
}

static void MMC3_hb(void) {
	MMC3_IRQHBHook();
}

/* Unless a board has a counter of its own */
static void MMC3_a12(void) {
	if (GameHBIRQHook == MMC3_hb || GameHBIRQHook == MMC3_hb_KickMasterHack || GameHBIRQHook == MMC3_hb_PALStarWarsHack)
		ClockMMC3Counter();
}

static void MMC3_hb_KickMasterHack(void) {
	if (scanline == 238) {
		MMC3_IRQHBHook();
	}
	MMC3_IRQHBHook();
}

static void MMC3_hb_PALStarWarsHack(void) {
	if (scanline == 240) {
		MMC3_IRQHBHook();
	}
	MMC3_IRQHBHook();
}

static void StateRestore(int version) {
	MMC3_FixPRG();
	MMC3_FixCHR();
	MMC3_FixMIR();
}

<<<<<<< HEAD
static void GENCWRAP(uint32_t A, uint8_t V) {
	setchr1(A, V);			/* Business Wars NEEDS THIS for 8K CHR-RAM */
}

static void GENPWRAP(uint32_t A, uint8_t V) {
   /* [NJ102] Mo Dao Jie (C) has 1024Mb MMC3 BOARD, maybe something other will be broken
    * also HengGe BBC-2x boards enables this mode as default board mode at boot up
    */
   setprg8(A, (V & 0x7F));
}

static void GENMWRAP(uint8_t V) {
	A000B = V;
	setmirror((V & 1) ^ 1);
}

static void GENNOMWRAP(uint8_t V) {
	A000B = V;
}

static void MBWRAMMMC6(uint32 A, uint8 V) {
	WRAM[A & 0x3ff] = V;
}

static uint8 MAWRAMMMC6(uint32 A) {
	return(WRAM[A & 0x3ff]);
}

void GenMMC3Power(void) {
	if (UNIFchrrama) setchr8(0);
=======
void MMC3_Power(void) {
	if (UNIFchrrama) {
		setchr8(0);
	}
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

	SetWriteHandler(0x8000, 0xBFFF, MMC3_CMDWrite);
	SetWriteHandler(0xC000, 0xFFFF, MMC3_IRQWrite);
	SetReadHandler(0x8000, 0xFFFF, CartBR);

	setmirror(1);
<<<<<<< HEAD
	if (mmc3opts & 1) {
		if (WRAMSIZE == 1024) {
			FCEU_CheatAddRAM(1, 0x7000, WRAM);
			SetReadHandler(0x7000, 0x7FFF, MAWRAMMMC6);
			SetWriteHandler(0x7000, 0x7FFF, MBWRAMMMC6);
		} else {
         FCEU_CheatAddRAM((WRAMSIZE >> 10) < 8 ? (WRAMSIZE >> 10) : 8, 0x6000, WRAM);
			SetWriteHandler(0x6000, 0x6000 + ((WRAMSIZE - 1) & 0x1fff), CartBW);
			SetReadHandler(0x6000, 0x6000 + ((WRAMSIZE - 1) & 0x1fff), CartBR);
			setprg8r(0x10, 0x6000, 0);
=======
	if (mmc3.opts & 1) {
		FCEU_CheatAddRAM(WRAMSIZE >> 10, 0x6000, WRAM);
		SetWriteHandler(0x6000, 0x6000 + ((WRAMSIZE - 1) & 0x1fff), CartBW);
		SetReadHandler(0x6000, 0x6000 + ((WRAMSIZE - 1) & 0x1fff), CartBR);
		setprg8r(0x10, 0x6000, 0);
		if (!(mmc3.opts & 2)) {
			FCEU_MemoryRand(WRAM, WRAMSIZE);
>>>>>>> c0a60450 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
		}
	}
	MMC3_Reset();
}

void MMC3_Close(void) {
}

<<<<<<< HEAD
void GenMMC3_Init(CartInfo *info, int prg, int chr, int wram, int battery) {
	isRevB = 1;
	isMMC6 = 0;
	mmc3opts = 0;
	pwrap = GENPWRAP;
	cwrap = GENCWRAP;
	mwrap = GENMWRAP;
	memset(EXPREGS, 0, sizeof(EXPREGS));
=======
void MMC3_Init(CartInfo *info, int wram, int battery) {
	MMC3_FixPRG = GENFIXPRG;
	MMC3_FixCHR = GENFIXCHR;
	MMC3_FixMIR = GENFIXMIR;

	MMC3_pwrap = GENPWRAP;
	MMC3_cwrap = GENCWRAP;
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

	WRAMSIZE = wram << 10;

	if (wram) {
<<<<<<< HEAD
		mmc3opts |= 1;
		WRAM = (uint8_t*)FCEU_gmalloc(WRAMSIZE);
=======
		mmc3.opts |= 1;
		WRAM = (uint8 *)FCEU_gmalloc(WRAMSIZE);
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
		SetupCartPRGMapping(0x10, WRAM, WRAMSIZE, 1);
		AddExState(WRAM, WRAMSIZE, 0, "WRAM");
	}

	if (battery) {
		mmc3.opts |= 2;
		info->SaveGame[0] = WRAM;
		info->SaveGameLen[0] = WRAMSIZE;
	}

	AddExState(MMC3_StateRegs, ~0, 0, 0);

	info->Power = MMC3_Power;
	info->Reset = MMC3_Reset;
	info->Close = MMC3_Close;

	if (info->CRC32 == 0x5104833e) { /* Kick Master */
		GameHBIRQHook = MMC3_hb_KickMasterHack;
	} else if (info->CRC32 == 0x5a6860f1 || info->CRC32 == 0xae280e20) { /* Shougi Meikan '92/'93 */
		GameHBIRQHook = MMC3_hb_KickMasterHack;
	} else if (info->CRC32 == 0xfcd772eb) { /* PAL Star Wars, similar problem as Kick Master. */
		GameHBIRQHook = MMC3_hb_PALStarWarsHack;
<<<<<<< HEAD
	else
		GameHBIRQHook = MMC3_hb;
	GameA12Hook = MMC3_a12;
	GameStateRestore = GenMMC3Restore;
}

/* ----------------------------------------------------------------------
 * -------------------------- MMC3 Based Code ---------------------------
 *  ----------------------------------------------------------------------
 */

/* ---------------------------- Mapper 4 -------------------------------- */

static int hackm4 = 0;	/* For Karnov, maybe others.  BLAH.  Stupid iNES format.*/

static void M4Power(void) {
	GenMMC3Power();
	A000B = (hackm4 ^ 1) & 1;
	setmirror(hackm4);
}

void Mapper4_Init(CartInfo *info) {
	int ws = 8;

	if ((info->CRC32 == 0x93991433 || info->CRC32 == 0xaf65aa84)) {
		FCEU_printf("Low-G-Man can not work normally in the iNES format.\nThis game has been recognized by its CRC32 value, and the appropriate changes will be made so it will run.\nIf you wish to hack this game, you should use the UNIF format for your hack.\n\n");
		ws = 0;
	}
	GenMMC3_Init(info, 512, 256, ws, info->battery);
	if (info->CRC32 == 0x97b6cb19)
		isRevB = 0;
	if (info->iNES2 && (info->submapper == 1 || info->submapper == 4)) {
		isRevB = 0;
		isMMC6 = 1;
	}
	info->Power = M4Power;
	hackm4 = info->mirror;
}

/* ---------------------------- Mapper 12 ------------------------------- */

static void M12CW(uint32_t A, uint8_t V) {
	setchr1(A, (EXPREGS[(A & 0x1000) >> 12] << 8) + V);
}

static void M12Write(uint32 A, uint8 V) {
	EXPREGS[0] = V & 0x01;
	EXPREGS[1] = (V & 0x10) >> 4;
}

static uint8 M12Read(uint32 A) {
	return EXPREGS[2];
}

static void M12Power(void) {
	EXPREGS[0] = EXPREGS[1] = 0;
	EXPREGS[2] = 1; /* chinese is default */
	GenMMC3Power();
	SetWriteHandler(0x4100, 0x5FFF, M12Write);
	SetReadHandler(0x4100, 0x5FFF, M12Read);
}

static void M12Reset(void) {
	EXPREGS[0] = EXPREGS[1] = 0;
	EXPREGS[2] ^= 1;
	MMC3RegReset();
}

void Mapper12_Init(CartInfo *info) {
	if (info->submapper ==1) {
		FFE_Init(info);
		return;
	}
	GenMMC3_Init(info, 512, 256, 8, info->battery);
	cwrap = M12CW;
	isRevB = 0;

	info->Power = M12Power;
	info->Reset = M12Reset;
	AddExState(EXPREGS, 2, 0, "EXPR");
}

/* ---------------------------- Mapper 37 ------------------------------- */

static void M37PW(uint32_t A, uint8_t V) {
	if (EXPREGS[0] != 2)
		V &= 0x7;
	else
		V &= 0xF;
	V |= EXPREGS[0] << 3;
	setprg8(A, V);
}

static void M37CW(uint32_t A, uint8_t V) {
	uint32_t NV = V;
	NV &= 0x7F;
	NV |= EXPREGS[0] << 6;
	setchr1(A, NV);
}

static void M37Write(uint32 A, uint8 V) {
	EXPREGS[0] = (V & 6) >> 1;
	FixMMC3PRG(MMC3_cmd);
	FixMMC3CHR(MMC3_cmd);
}

static void M37Reset(void) {
	EXPREGS[0] = 0;
	MMC3RegReset();
}

static void M37Power(void) {
	EXPREGS[0] = 0;
	GenMMC3Power();
	SetWriteHandler(0x6000, 0x7FFF, M37Write);
}

void Mapper37_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 256, 8, info->battery);
	pwrap = M37PW;
	cwrap = M37CW;
	info->Power = M37Power;
	info->Reset = M37Reset;
	AddExState(EXPREGS, 1, 0, "EXPR");
}

/* ---------------------------- Mapper 44 ------------------------------- */

static void M44PW(uint32_t A, uint8_t V) {
	uint32_t NV = V;
	if (EXPREGS[0] >= 6) NV &= 0x1F;
	else NV &= 0x0F;
	NV |= EXPREGS[0] << 4;
	setprg8(A, NV);
}

static void M44CW(uint32_t A, uint8_t V) {
	uint32_t NV = V;
	if (EXPREGS[0] < 6) NV &= 0x7F;
	NV |= EXPREGS[0] << 7;
	setchr1(A, NV);
}

static void M44Write(uint32 A, uint8 V) {
	if (A & 1) {
		EXPREGS[0] = (V & 7) < 6 ? V & 7 : 6; /* the last block has two numbers */
		FixMMC3PRG(MMC3_cmd);
		FixMMC3CHR(MMC3_cmd);
	} else
		MMC3_CMDWrite(A, V);
}

static void M44Power(void) {
	EXPREGS[0] = 0;
	GenMMC3Power();
	SetWriteHandler(0xA000, 0xBFFF, M44Write);
	FixMMC3PRG(MMC3_cmd);
	FixMMC3CHR(MMC3_cmd);
}

static void M44Reset(void) {
	EXPREGS[0] =0;
	FixMMC3PRG(0);
	FixMMC3CHR(0);
}

void Mapper44_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 256, 8, info->battery);
	cwrap = M44CW;
	pwrap = M44PW;
	info->Power = M44Power;
	info->Reset = M44Reset;
	AddExState(EXPREGS, 1, 0, "EXPR");
}

/* ---------------------------- Mapper 45 ------------------------------- */

static void M45CW(uint32_t A, uint8_t V) {
	if (CHRsize[0] ==8192)
		setchr1(A, V);
	else {
		int chrAND =0xFF >>(~EXPREGS[2] &0xF);
		int chrOR  =EXPREGS[0] | EXPREGS[2] <<4 &0xF00;
		setchr1(A, V &chrAND | chrOR &~chrAND);
	}
}

static uint8 M45ReadOB(uint32 A) { return cpu.openbus; }

static void M45PW(uint32_t A, uint8_t V) {
	int prgAND =~EXPREGS[3] &0x3F;
	int prgOR  =EXPREGS[1] | EXPREGS[2] <<2 &0x300;
	setprg8(A, V &prgAND | prgOR &~prgAND);

	/* Some multicarts select between five different menus by connecting one of the higher address lines to PRG /CE.
	   The menu code selects between menus by checking which of the higher address lines disables PRG-ROM when set. */
	if (PRGsize[0] <0x200000 && EXPREGS[5] ==1 && EXPREGS[1] &0x80 ||
	    PRGsize[0] <0x200000 && EXPREGS[5] ==2 && EXPREGS[2] &0x40 ||
	    PRGsize[0] <0x100000 && EXPREGS[5] ==3 && EXPREGS[1] &0x40 ||
	    PRGsize[0] <0x100000 && EXPREGS[5] ==4 && EXPREGS[2] &0x20)
		SetReadHandler(0x8000, 0xFFFF, M45ReadOB);
	else
		SetReadHandler(0x8000, 0xFFFF, CartBR);
}

<<<<<<< HEAD
static void M373PW(uint32_t A, uint8_t V) {
=======
<<<<<<< HEAD
static void M373PW(uint32 A, uint8 V) {
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	int prgAND =~EXPREGS[3] &0x3F;
	int prgOR  =EXPREGS[1] | EXPREGS[2] <<2 &0x300;
	if (EXPREGS[2] &0x20) {
		if (A <0xC000) {
			setprg8(A, V &prgAND | prgOR &~prgAND);
			setprg8(A | 0x4000, V &prgAND | prgOR &~prgAND | 0x02);
		}
	} else
		setprg8(A, V &prgAND | prgOR &~prgAND);
}

static DECLFW(M45Write) {
=======
static void M45Write(uint32 A, uint8 V) {
>>>>>>> c714a41 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	if (EXPREGS[3] & 0x40) {
		WRAM[A - 0x6000] = V;
		return;
	}
	EXPREGS[EXPREGS[4] & 3] = V;
	EXPREGS[4] = (EXPREGS[4] + 1) & 3;
	FixMMC3PRG(MMC3_cmd);
	FixMMC3CHR(MMC3_cmd);
}

<<<<<<< HEAD
static DECLFR(M45Read) {
<<<<<<< HEAD
	uint32_t addr = 1 << ((EXPREGS[5] & 7) + 4);
=======
	uint32_t addr = 1 << (EXPREGS[5] + 4);
=======
static uint8 M45Read(uint32 A) {
	uint32 addr = 1 << (EXPREGS[5] + 4);
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 55d09626 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	if (A & (addr | (addr - 1)))
		return cpu.openbus | 1;
	return cpu.openbus;
}

static void M45Reset(void) {
	EXPREGS[0] = EXPREGS[1] = EXPREGS[3] = EXPREGS[4] = 0;
	EXPREGS[2] = 0x0F;
	EXPREGS[5]++;
	EXPREGS[5] &= 7;
	MMC3RegReset();
}

static void M45Power(void) {
	GenMMC3Power();
	EXPREGS[0] = EXPREGS[1] = EXPREGS[3] = EXPREGS[4] = EXPREGS[5] = 0;
	EXPREGS[2] = 0x0F;
	SetWriteHandler(0x6000, 0x7FFF, M45Write);
	SetReadHandler(0x5000, 0x5FFF, M45Read);
}

void Mapper45_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 256, 8, info->battery);
	cwrap = M45CW;
	pwrap = M45PW;
	info->Reset = M45Reset;
	info->Power = M45Power;
	AddExState(EXPREGS, 5, 0, "EXPR");
	AddExState(&EXPREGS[5], 1, 0, "DPSW");
}

void Mapper373_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 256, 8, info->battery);
	cwrap = M45CW;
	pwrap = M373PW;
	info->Reset = M45Reset;
	info->Power = M45Power;
	AddExState(EXPREGS, 5, 0, "EXPR");
	AddExState(&EXPREGS[5], 1, 0, "DPSW");
}

/* ---------------------------- Mapper 47 ------------------------------- */

static void M47PW(uint32_t A, uint8_t V) {
	V &= 0xF;
	V |= EXPREGS[0] << 4;
	setprg8(A, V);
}

static void M47CW(uint32_t A, uint8_t V) {
	uint32_t NV = V;
	NV &= 0x7F;
	NV |= EXPREGS[0] << 7;
	setchr1(A, NV);
}

<<<<<<< HEAD
static DECLFW(M47Write) {
	if (submapper == 0 | ~EXPREGS[0] &0x80) {
		EXPREGS[0] = V;
		FixMMC3PRG(MMC3_cmd);
		FixMMC3CHR(MMC3_cmd);
	}
	CartBW(A, V);
}

static void M47Reset(void) {
	EXPREGS[0] = 0;	
=======
static void M47Write(uint32 A, uint8 V) {
	EXPREGS[0] = V & 1;
>>>>>>> 66df110 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	FixMMC3PRG(MMC3_cmd);
	FixMMC3CHR(MMC3_cmd);
}

static void M47Power(void) {
	EXPREGS[0] = 0;
	GenMMC3Power();
	SetWriteHandler(0x6000, 0x7FFF, M47Write);
/*	SetReadHandler(0x6000,0x7FFF,0); */
}

void Mapper47_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 256, 8, 0);
	pwrap = M47PW;
	cwrap = M47CW;
	submapper = info->submapper;
	info->Reset = M47Reset;
	info->Power = M47Power;
	AddExState(EXPREGS, 1, 0, "EXPR");
}

/* ---------------------------- Mapper 49 ------------------------------- */
/* -------------------- BMC-STREETFIGTER-GAME4IN1 ----------------------- */
/* added 6-24-19:
 * BMC-STREETFIGTER-GAME4IN1 - Sic. $6000 set to $41 rather than $00 on power-up.
 */

static void M49PW(uint32_t A, uint8_t V) {
	if (EXPREGS[0] & 1) {
		V &= 0xF;
		V |= (EXPREGS[0] & 0xC0) >> 2;
		setprg8(A, V);
	} else
		setprg32(0x8000, (EXPREGS[0] >> 4) & 15);
}

static void M49CW(uint32_t A, uint8_t V) {
	uint32_t NV = V;
	NV &= 0x7F;
	NV |= (EXPREGS[0] & 0xC0) << 1;
	setchr1(A, NV);
}

<<<<<<< HEAD
static DECLFW(M49Write) {
	if (submapper == 1 && A &0x800) V = EXPREGS[0] &0xC1 | V &~0xC1;
	EXPREGS[0] = V;
	FixMMC3PRG(MMC3_cmd);
	FixMMC3CHR(MMC3_cmd);
=======
static void M49Write(uint32 A, uint8 V) {
	if (A001B & 0x80) {
		EXPREGS[0] = V;
		FixMMC3PRG(MMC3_cmd);
		FixMMC3CHR(MMC3_cmd);
	}
>>>>>>> 38cb0e69 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

static void M49Reset(void) {
	EXPREGS[0] = submapper == 1? 0x41 : 0;
	MMC3RegReset();
}

static void M49Power(void) {
	EXPREGS[0] = submapper == 1? 0x41 : 0;
	M49Reset();
	GenMMC3Power();
	SetWriteHandler(0x6000, 0x7FFF, M49Write);
	SetReadHandler(0x6000, 0x7FFF, 0);
}

void Mapper49_Init(CartInfo *info) {
	submapper = info->submapper;
	GenMMC3_Init(info, 512, 256, 0, 0);
	cwrap = M49CW;
	pwrap = M49PW;
	info->Reset = M49Reset;
	info->Power = M49Power;
	AddExState(EXPREGS, 1, 0, "EXPR");
}

void BMCSFGAME4IN1_Init(CartInfo *info) {
	submapper = 1;
	GenMMC3_Init(info, 512, 512, 0, 0);
	cwrap = M49CW;
	pwrap = M49PW;
	info->Reset = M49Reset;
	info->Power = M49Power;
	AddExState(EXPREGS, 1, 0, "EXPR");
}

/* ---------------------------- Mapper 52 ------------------------------- */
static void M52PW(uint32_t A, uint8_t V) {
	uint32_t mask = 0x1F ^ ((EXPREGS[0] & 8) << 1);
	uint32_t bank = ((EXPREGS[0] & 6) | ((EXPREGS[0] >> 3) & EXPREGS[0] & 1)) << 4;
	setprg8(A, bank | (V & mask));
}

static void M52CW(uint32_t A, uint8_t V) {
	uint32_t mask = 0xFF ^ ((EXPREGS[0] & 0x40) << 1);
	uint32_t bank = (((EXPREGS[0] >> 4) & 2) | (EXPREGS[0] & 4) | ((EXPREGS[0] >> 6) & (EXPREGS[0] >> 4) & 1)) << 7;	/* actually 256K CHR banks index bits is inverted! */
	if (CHRRAM && (EXPREGS[0] &3) ==3)
		setchr1r(0x10, A, bank | (V & mask));
	else
		setchr1(A, bank | (V & mask));
}

static void M52S14CW(uint32_t A, uint8_t V) {
	uint32_t mask = 0xFF ^ ((EXPREGS[0] & 0x40) << 1);
	uint32_t bank = EXPREGS[0] <<3 &0x80 | EXPREGS[0] <<7 &0x300;
	if (CHRRAM && EXPREGS[0] &0x20)
		setchr1r(0x10, A, bank | (V & mask));
	else
		setchr1(A, bank &~mask | (V & mask));
}

static void M52Write(uint32 A, uint8 V) {
	if (EXPREGS[1]) {
		WRAM[A - 0x6000] = V;
		return;
	}
	EXPREGS[1] = V & 0x80;
	EXPREGS[0] = V;
	FixMMC3PRG(MMC3_cmd);
	FixMMC3CHR(MMC3_cmd);
}

static void M52Reset(void) {
	EXPREGS[0] = EXPREGS[1] = 0;
	MMC3RegReset();
}

static void M52Power(void) {
	M52Reset();
	GenMMC3Power();
	SetWriteHandler(0x6000, 0x7FFF, M52Write);
}

void Mapper52_Init(CartInfo *info) {
	GenMMC3_Init(info, 256, 256, 8, info->battery);
	isRevB = 0; /* For Aladdin in NT-8062 */
	cwrap = info->submapper ==14? M52S14CW: M52CW;
	pwrap = M52PW;
	info->Reset = M52Reset;
	info->Power = M52Power;
	AddExState(EXPREGS, 2, 0, "EXPR");
	if (info->iNES2 && info->CHRRomSize && info->CHRRamSize) {
		CHRRAMSIZE = 8192;
		CHRRAM = (uint8_t*)FCEU_gmalloc(CHRRAMSIZE);
		SetupCartCHRMapping(0x10, CHRRAM, CHRRAMSIZE, 1);
		AddExState(CHRRAM, CHRRAMSIZE, 0, "CHRR");		
	}
}

/* ---------------------------- Mapper 76 ------------------------------- */

static void M76CW(uint32_t A, uint8_t V) {
	if (A >= 0x1000)
		setchr2((A & 0xC00) << 1, V);
}

void Mapper76_Init(CartInfo *info) {
	GenMMC3_Init(info, 128, 128, 0, 0);
	cwrap = M76CW;
}

/* ---------------------------- Mapper 74 ------------------------------- */

static void M74CW(uint32_t A, uint8_t V) {
	if ((V == 8) || (V == 9))	/* Di 4 Ci - Ji Qi Ren Dai Zhan (As).nes, Ji Jia Zhan Shi (As).nes */
		setchr1r(0x10, A, V);
	else
		setchr1r(0, A, V);
}

void Mapper74_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 256, 8, info->battery);
	cwrap = M74CW;
	CHRRAMSIZE = 2048;
	CHRRAM = (uint8_t*)FCEU_gmalloc(CHRRAMSIZE);
	SetupCartCHRMapping(0x10, CHRRAM, CHRRAMSIZE, 1);
	AddExState(CHRRAM, CHRRAMSIZE, 0, "CHRR");
}

/* ---------------------------- Mapper 114 ------------------------------ */

static uint8_t type_Boogerman = 0;
uint8_t boogerman_perm[8] = { 0, 2, 5, 3, 6, 1, 7, 4 };
uint8_t m114_perm[8] = { 0, 3, 1, 5, 6, 7, 2, 4 };

static void M114PWRAP(uint32_t A, uint8_t V) {
	if (EXPREGS[0] & 0x80) {
		if (EXPREGS[0] & 0x20)
			setprg32(0x8000, (EXPREGS[0] & 0x0F) >> 1);
		else {
			setprg16(0x8000, (EXPREGS[0] & 0x0F));
			setprg16(0xC000, (EXPREGS[0] & 0x0F));
		}
	} else
		setprg8(A, V);
}

static void M114CWRAP(uint32_t A, uint8_t V) {
	setchr1(A, (uint32_t)V | ((EXPREGS[1] & 1) << 8));
}

static void M114Write(uint32 A, uint8 V) {
	switch (A & 0xE001) {
	case 0x8001: MMC3_CMDWrite(0xA000, V); break;
	case 0xA000: MMC3_CMDWrite(0x8000, (V & 0xC0) | (m114_perm[V & 7])); break;
	case 0xC000: MMC3_CMDWrite(0x8001, V); break;
	case 0xA001: IRQLatch = V; break;
	case 0xC001: IRQReload = 1; break;
	case 0xE000: X6502_IRQEnd(FCEU_IQEXT); IRQa = 0; break;
	case 0xE001: IRQa = 1; break;
	}
}

static void BoogermanWrite(uint32 A, uint8 V) {
	switch (A & 0xE001) {
	case 0x8001: MMC3_CMDWrite(0x8001, V); break;
	case 0xA000: MMC3_CMDWrite(0x8000, (V & 0xC0) | (boogerman_perm[V & 7])); break;
	case 0xA001: IRQReload = 1; break;
	case 0xC000: MMC3_CMDWrite(0xA000, V); break;
	case 0xC001: IRQLatch = V; break;
	case 0xE000: X6502_IRQEnd(FCEU_IQEXT); IRQa = 0; break;
	case 0xE001: IRQa = 1; break;
	}
}

static void M114ExWrite(uint32 A, uint8 V) {
	if (A <= 0x7FFF) {
		if (A & 1)
			EXPREGS[1] = V;
		else
			EXPREGS[0] = V;
		FixMMC3PRG(MMC3_cmd);
		FixMMC3CHR(MMC3_cmd);
	}
}

static void M114Power(void) {
	EXPREGS[0] = EXPREGS[1] = 0;
	GenMMC3Power();
	SetWriteHandler(0x6000, 0x7FFF, M114ExWrite);
	SetWriteHandler(0x8000, 0xFFFF, M114Write);
	if (type_Boogerman)
		SetWriteHandler(0x8000, 0xFFFF, BoogermanWrite);
}

static void M114Reset(void) {
	EXPREGS[0] = EXPREGS[1] = 0;
	MMC3RegReset();
}

void Mapper114_Init(CartInfo *info) {
	/* Use NES 2.0 submapper to identify scrambling pattern, otherwise CRC32 for Boogerman and test rom */
	type_Boogerman = info->iNES2? (info->submapper ==1): (info->CRC32 ==0x80eb1839 || info->CRC32 ==0x071e4ee8);

	GenMMC3_Init(info, 256, 256, 0, 0);
	isRevB = 0;
	pwrap = M114PWRAP;
	cwrap = M114CWRAP;
	info->Power = M114Power;
	info->Reset = M114Reset;
	AddExState(EXPREGS, 2, 0, "EXPR");
}

/* ---------------------------- Mapper 115 KN-658 board ------------------------------ */

static void M115PW(uint32_t A, uint8_t V) {
	int prgOR =EXPREGS[0] &0xF | EXPREGS[0] >>2 &0x10;
	if (EXPREGS[0] & 0x80) {
		if (EXPREGS[0] & 0x20)
			setprg32(0x8000, prgOR >> 1);
		else {
			setprg16(0x8000, prgOR);
			setprg16(0xC000, prgOR);
		}
	} else
		setprg8(A, V &0x1F | prgOR <<1 &~0x1F);
}

<<<<<<< HEAD
static void M115CW(uint32_t A, uint8_t V) {
=======
static void M115CW(uint32 A, uint8 V) {
<<<<<<< HEAD
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	setchr1(A, V | EXPREGS[1] <<8);
}

static DECLFR(M115Read) {
	return (A &3) ==2? EXPREGS[2]: X.DB;
}

static DECLFW(M115Write) {
	EXPREGS[A &3] =V;
	FixMMC3PRG(MMC3_cmd);
	FixMMC3CHR(MMC3_cmd);
}

static void M115Reset(void) {
	EXPREGS[2]++;
=======
	setchr1(A, (uint32)V | ((EXPREGS[1] & 1) << 8));
}

static void M115Write(uint32 A, uint8 V) {
	if (A == 0x5080)
		EXPREGS[2] = V;	/* Extra prot hardware 2-in-1 mode */
	else if (A == 0x6000)
		EXPREGS[0] = V;
	else if (A == 0x6001)
		EXPREGS[1] = V;
	FixMMC3PRG(MMC3_cmd);
}

static uint8 M115Read(uint32 A) {
	return EXPREGS[2];
>>>>>>> 66df110 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

static void M115Power(void) {
	EXPREGS[2] =0;
	GenMMC3Power();
	SetWriteHandler(0x6000, 0x7FFF, M115Write);
	SetReadHandler(0x6000, 0x7FFF, M115Read);
}

void Mapper115_Init(CartInfo *info) {
	GenMMC3_Init(info, 128, 512, 0, 0);
	cwrap = M115CW;
	pwrap = M115PW;
	info->Reset = M115Reset;
	info->Power = M115Power;
	AddExState(EXPREGS, 3, 0, "EXPR");
}

/* ---------------------------- Mapper 118 ------------------------------ */

static uint8_t PPUCHRBus;
static uint8_t TKSMIR[8];

<<<<<<< HEAD
static void FP_FASTAPASS(1) TKSPPU(uint32_t A) {
=======
static void TKSPPU(uint32 A) {
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	A &= 0x1FFF;
	A >>= 10;
	PPUCHRBus = A;
	setmirror(MI_0 + TKSMIR[A]);
}

static void TKSWRAP(uint32_t A, uint8_t V) {
	TKSMIR[A >> 10] = V >> 7;
	setchr1(A, V & 0x7F);
	if (PPUCHRBus == (A >> 10))
		setmirror(MI_0 + (V >> 7));
}

/* ---------------------------- Mapper 119 ------------------------------ */

static void TQWRAP(uint32_t A, uint8_t V) {
	setchr1r((V & 0x40) >> 2, A, V & 0x3F);
}

void Mapper119_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 64, 0, 0);
	cwrap = TQWRAP;
	CHRRAMSIZE = 8192;
	CHRRAM = (uint8_t*)FCEU_gmalloc(CHRRAMSIZE);
	SetupCartCHRMapping(0x10, CHRRAM, CHRRAMSIZE, 1);
   AddExState(CHRRAM, CHRRAMSIZE, 0, "CHRR");
}

/* ---------------------------- Mapper 165 ------------------------------ */

static void M165CW(uint32_t A, uint8_t V) {
	if (V == 0)
		setchr4r(0x10, A, 0);
	else
		setchr4(A, V >> 2);
}

/* EXPREGS has the latch of each half: 1 for FE, else FD. */
static void M165Sync(void) {
	M165CW(0x0000, DRegBuf[EXPREGS[0] == 1 ? 1 : 0]);
	M165CW(0x1000, DRegBuf[EXPREGS[1] == 1 ? 4 : 2]);
}

static void M165CWM(uint32_t A, uint8_t V) {
	M165Sync();
}

<<<<<<< HEAD
static void FP_FASTAPASS(1) M165PPU(uint32_t A) {
<<<<<<< HEAD
	uint32_t tile = A & 0x2FF0;
	if (tile == 0x0FD0 || tile == 0x0FE0) {
		EXPREGS[(A >> 12) & 1] = tile == 0x0FE0;
		M165Sync();
=======
=======
static void M165PPU(uint32 A) {
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	if ((A & 0x1FF0) == 0x1FD0) {
		EXPREGS[0] = 0xFD;
		M165PPUFD();
	} else if ((A & 0x1FF0) == 0x1FE0) {
		EXPREGS[0] = 0xFE;
		M165PPUFE();
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	}
}

static void M165Power(void) {
	EXPREGS[0] = EXPREGS[1] = 0;
	GenMMC3Power();
}

void Mapper165_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 128, 8, info->battery);
	cwrap = M165CWM;
	PPU_hook = M165PPU;
	info->Power = M165Power;
	CHRRAMSIZE = 4096;
	CHRRAM = (uint8_t*)FCEU_gmalloc(CHRRAMSIZE);
	SetupCartCHRMapping(0x10, CHRRAM, CHRRAMSIZE, 1);
	AddExState(CHRRAM, CHRRAMSIZE, 0, "CHRR");
	AddExState(EXPREGS, 4, 0, "EXPR");
}

/* ---------------------------- Mapper 192 ------------------------------- */

static void M192CW(uint32_t A, uint8_t V) {
	/* Ying Lie Qun Xia Zhuan (Chinese),
	* You Ling Xing Dong (China) (Unl) [this will be mistakenly headered as m074 sometimes]
	*/
	if ((V == 8) || (V == 9) || (V == 0xA) || (V == 0xB))
		setchr1r(0x10, A, V);
	else
		setchr1r(0, A, V);
}

void Mapper192_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 256, 8, info->battery);
	cwrap = M192CW;
	CHRRAMSIZE = 4096;
	CHRRAM = (uint8_t*)FCEU_gmalloc(CHRRAMSIZE);
	SetupCartCHRMapping(0x10, CHRRAM, CHRRAMSIZE, 1);
	AddExState(CHRRAM, CHRRAMSIZE, 0, "CHRR");
}

/* ---------------------------- Mapper 194 ------------------------------- */

static void M194CW(uint32_t A, uint8_t V) {
	if (V <= 1)	/* Dai-2-Ji - Super Robot Taisen (As).nes */
		setchr1r(0x10, A, V);
	else
		setchr1r(0, A, V);
}

void Mapper194_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 256, 8, info->battery);
	cwrap = M194CW;
	CHRRAMSIZE = 2048;
	CHRRAM = (uint8_t*)FCEU_gmalloc(CHRRAMSIZE);
	SetupCartCHRMapping(0x10, CHRRAM, CHRRAMSIZE, 1);
	AddExState(CHRRAM, CHRRAMSIZE, 0, "CHRR");
}

<<<<<<< HEAD
=======
/* ---------------------------- Mapper 196 ------------------------------- */
/* MMC3 board with optional command address line connection, allows to
 * make three-four different wirings to IRQ address lines and separately to
 * CMD address line, Mali Boss additionally check if wiring are correct for
 * game
 */

static void M196PW(uint32_t A, uint8_t V) {
	if (EXPREGS[0])
		setprg32(0x8000, EXPREGS[1]);
	else
		setprg8(A, V);
}

static void Mapper196Write(uint32 A, uint8 V) {
	A =A &0xF000 | (!!(A &0xE) ^(A &1));
	if (A >= 0xC000)
		MMC3_IRQWrite(A, V);
	else
		MMC3_CMDWrite(A, V);
}

static void Mapper196WriteLo(uint32 A, uint8 V) {
	EXPREGS[0] = 1;
	EXPREGS[1] = (V & 0xf) | (V >> 4);
	FixMMC3PRG(MMC3_cmd);
}

static void Mapper196Power(void) {
	GenMMC3Power();
	EXPREGS[0] = EXPREGS[1] = 0;
	SetWriteHandler(0x6000, 0x6FFF, Mapper196WriteLo);
	SetWriteHandler(0x8000, 0xFFFF, Mapper196Write);
}

void Mapper196_Init(CartInfo *info) {
	GenMMC3_Init(info, 128, 128, 0, 0);
	pwrap = M196PW;
	info->Power = Mapper196Power;
}

>>>>>>> 8aea6a14 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
/* ---------------------------- Mali Splash Bomb---------------------------- */
/* The same board as for 196 mapper games, but with additional data bit swap
 * Also, it is impossible to work on the combined 196 mapper source with
 * all data bits merged, because it's using one of them as 8000 reg...
 */

static void UNLMaliSBPW(uint32_t A, uint8_t V) {
	setprg8(A, (V & 3) | ((V & 8) >> 1) | ((V & 4) << 1));
}

static void UNLMaliSBCW(uint32_t A, uint8_t V) {
	setchr1(A, (V & 0xDD) | ((V & 0x20) >> 4) | ((V & 2) << 4));
}

static void UNLMaliSBWrite(uint32 A, uint8 V) {
	if (A >= 0xC000) {
		A = (A & 0xFFFE) | ((A >> 2) & 1) | ((A >> 3) & 1);
		MMC3_IRQWrite(A, V);
=======
>>>>>>> f4cdc73 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	} else {
		GameHBIRQHook = MMC3_hb;
	}
<<<<<<< HEAD
}

static void UNLMaliSBPower(void) {
	GenMMC3Power();
	SetWriteHandler(0x8000, 0xFFFF, UNLMaliSBWrite);
}

void UNLMaliSB_Init(CartInfo *info) {
	GenMMC3_Init(info, 128, 128, 0, 0);
	pwrap = UNLMaliSBPW;
	cwrap = UNLMaliSBCW;
	info->Power = UNLMaliSBPower;
}

/* ---------------------------- Mapper 197 ------------------------------- */

static void M197S0CW(uint32_t A, uint8_t V) {
	switch(A) {
	case 0x0000: setchr2(0x0000, V); break;
	case 0x0400: setchr2(0x0800, V); break;
	case 0x1000: setchr2(0x1000, V); break;
	case 0x1400: setchr2(0x1800, V); break;
	}
}

static void M197S1CW(uint32_t A, uint8_t V) {
	switch(A) {
	case 0x0800: setchr2(0x0000, V); break;
	case 0x0C00: setchr2(0x0800, V); break;
	case 0x1800: setchr2(0x1000, V); break;
	case 0x1C00: setchr2(0x1800, V); break;
	}
}

static void M197S2CW(uint32_t A, uint8_t V) {
	switch(A) {
	case 0x0000: setchr2(0x0000, V); break;
	case 0x0C00: setchr2(0x0800, V); break;
	case 0x1000: setchr2(0x1000, V); break;
	case 0x1C00: setchr2(0x1800, V); break;
	}
}

static void M197S3CW(uint32_t A, uint8_t V) {
	switch(A) {
	case 0x0000: setchr2(0x0000, V | EXPREGS[0] <<7 &0x100); break;
	case 0x0400: setchr2(0x0800, V | EXPREGS[0] <<7 &0x100); break;
	case 0x1000: setchr2(0x1000, V | EXPREGS[0] <<7 &0x100); break;
	case 0x1400: setchr2(0x1800, V | EXPREGS[0] <<7 &0x100); break;
	}
}

static void M197S3PW(uint32_t A, uint8_t V) {
	setprg8(A, EXPREGS[0] &8? V &0x0F | EXPREGS[0] <<4 &0x10: V &0x1F);
}

<<<<<<< HEAD
static DECLFW(Mapper197S3Write) {
	if (MMC3CanWriteToWRAM()) {
=======
static void Mapper197S3Write(uint32 A, uint8 V) {
	if (A001B &0x80) {
>>>>>>> 55d09626 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
		EXPREGS[0] =V;
		FixMMC3PRG(MMC3_cmd);
		FixMMC3CHR(MMC3_cmd);
	}
}

static void Mapper197S3_Reset(void) {
	EXPREGS[0] =0;
	FixMMC3PRG(MMC3_cmd);
	FixMMC3CHR(MMC3_cmd);
}

static void Mapper197S3_Power(void) {
	EXPREGS[0] =0;
	GenMMC3Power();
	SetWriteHandler(0x6000, 0x7fff, Mapper197S3Write);
}

void Mapper197_Init(CartInfo *info) {
	GenMMC3_Init(info, 128, 512, 8, 0);	
	switch(info->submapper) {
		case 0: cwrap =M197S0CW; break;
		case 1: cwrap =M197S1CW; break;
		case 2: cwrap =M197S2CW; break;
		case 3: cwrap =M197S3CW;
		        pwrap =M197S3PW;
			info->Power = Mapper197S3_Power;
			info->Reset = Mapper197S3_Reset;
			break;
	}
	AddExState(EXPREGS, 1, 0, "EXPR");
}

/* ---------------------------- Mapper 198 ------------------------------- */

static void M198Power(void) {
	GenMMC3Power();
	setprg4r(0x10, 0x5000, 2);
	SetWriteHandler(0x5000, 0x5fff, CartBW);
	SetReadHandler(0x5000, 0x5fff, CartBR);
}

/* 512 KiB in one chip and 128 KiB, with the fixed banks, in another */
static void M198PW(uint32_t A, uint8_t V) {
	if (PRGsize[0] > 0x80000)
		V &= V & 0x40 ? 0x4F : 0x3F;
	setprg8(A, V);
}

void Mapper198_Init(CartInfo *info) {
	GenMMC3_Init(info, 1024, 0, 16, info->battery);
	pwrap = M198PW;
	info->Power = M198Power;
}

<<<<<<< HEAD
=======
/* ---------------------------- Mapper 205,367 ------------------------------ */
/* UNIF boardname BMC-JC-016-2
https://wiki.nesdev.com/w/index.php/INES_Mapper_205 */

static void M205_367PW(uint32_t A, uint8_t V) {
	uint8_t bank = V & ((EXPREGS[0] & 0x02) ? 0x0F : 0x1F);
	setprg8(A, EXPREGS[0] << 4 | bank);
}

static void M205_367CW(uint32_t A, uint8_t V) {
	uint8_t bank = V & ((EXPREGS[0] & 0x02) ? 0x7F : 0xFF);
	setchr1(A, (EXPREGS[0] << 7) | bank);
}

<<<<<<< HEAD
static DECLFW(M205Write) {
	EXPREGS[0] = V;
	FixMMC3PRG(MMC3_cmd);
	FixMMC3CHR(MMC3_cmd);
}

static DECLFW(M367Write) {
	EXPREGS[0] = A &0xFF;
	FixMMC3PRG(MMC3_cmd);
	FixMMC3CHR(MMC3_cmd);
=======
static void M205Write0(uint32 A, uint8 V) {
	if (EXPREGS[1] == 0) {
		EXPREGS[0] = V & 0x03;
		EXPREGS[1] = A & 0x80;
		FixMMC3PRG(MMC3_cmd);
		FixMMC3CHR(MMC3_cmd);
	} else
		CartBW(A, V);
}

static void M205Write1(uint32 A, uint8 V) {
	if (EXPREGS[1] == 0) {
		EXPREGS[0] = V & 0xF0;
		FixMMC3PRG(MMC3_cmd);
		FixMMC3CHR(MMC3_cmd);
	} else
		CartBW(A, V);
>>>>>>> c714a41 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

static void M205_367Reset(void) {
	EXPREGS[0] = 0;
	MMC3RegReset();
}

static void M205Power(void) {
	EXPREGS[0] = 0;
	GenMMC3Power();
	SetWriteHandler(0x6000, 0x7fff, M205Write);
}

static void M367Power(void) {
	EXPREGS[0] = 0;
	GenMMC3Power();
	SetWriteHandler(0x6000, 0x7fff, M367Write);
}

void Mapper205_Init(CartInfo *info) {
	GenMMC3_Init(info, 256, 128, 8, 0);
	pwrap = M205_367PW;
	cwrap = M205_367CW;
	info->Power = M205Power;
	info->Reset = M205_367Reset;
	AddExState(EXPREGS, 1, 0, "EXPR");
}

void Mapper367_Init(CartInfo *info) {
	GenMMC3_Init(info, 256, 128, 8, 0);
	pwrap = M205_367PW;
	cwrap = M205_367CW;
	info->Power = M367Power;
	info->Reset = M205_367Reset;
	AddExState(EXPREGS, 1, 0, "EXPR");
}

>>>>>>> 8aea6a14 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
/* --------------------------- GN-45 BOARD ------------------------------ */

/* Mapper 361 and 366, previously assigned as Mapper 205 */
static void GN45PW(uint32_t A, uint8_t V) {
/* GN-30A - \ED\E0\F7\E0\EB\FC\ED\E0\FF \EC\E0\F1\EA\E0 \E4\EE\EB\E6\ED\E0 \E1\FB\F2\FC 1F + \E0\EF\EF\E0\F0\E0\F2\ED\FB\E9 \EF\E5\F0\E5\EA\EB\FE\F7\E0\F2\E5\EB\FC \ED\E0 \F8\E8\ED\E5 \E0\E4\F0\E5\F1\E0 */
	setprg8(A, (V & 0x0f) | EXPREGS[0] &~0x0F);
}

static void GN45CW(uint32_t A, uint8_t V) {
/* GN-30A - \ED\E0\F7\E0\EB\FC\ED\E0\FF \EC\E0\F1\EA\E0 \E4\EE\EB\E6\ED\E0 \E1\FB\F2\FC FF */
	setchr1(A, (V & 0x7F) | (EXPREGS[0] << 3 &~0x7F));
}

static void GN45Write0(uint32 A, uint8 V) {
	if (EXPREGS[2] == 0) {
		EXPREGS[0] = A & 0x30;
		EXPREGS[2] = A & 0x80;
		FixMMC3PRG(MMC3_cmd);
		FixMMC3CHR(MMC3_cmd);
	} else
		CartBW(A, V);
}

static void GN45Write1(uint32 A, uint8 V) {
	if (EXPREGS[2] == 0) {
		EXPREGS[0] = V & 0x30;
		FixMMC3PRG(MMC3_cmd);
		FixMMC3CHR(MMC3_cmd);
	} else
		CartBW(A, V);
}

static void GN45Reset(void) {
	EXPREGS[0] = EXPREGS[2] = 0;
	MMC3RegReset();
}

static void GN45Power(void) {
	GenMMC3Power();
	SetWriteHandler(0x6000, 0x6fff, GN45Write0);
	SetWriteHandler(0x7000, 0x7fff, GN45Write1);	/* OK-411 boards, the same logic, but data latched, 2-in-1 frankenstein */
}

static void GN45_Init(CartInfo *info) {
	GenMMC3_Init(info, 128, 128, 8, 0);
	pwrap = GN45PW;
	cwrap = GN45CW;
	info->Power = GN45Power;
	info->Reset = GN45Reset;
	AddExState(EXPREGS, 1, 0, "EXPR");
}


/* ---------------------------- Mapper 245 ------------------------------ */

static void M245CW(uint32_t A, uint8_t V) {
	if (!UNIFchrrama)	/* Yong Zhe Dou E Long - Dragon Quest VI (As).nes NEEDS THIS for RAM cart */
		setchr1(A, V & 7);
}

/* PRG A19 is CHR A11, from the bank at PPU $0000. */
static void M245PW(uint32_t A, uint8_t V) {
	setprg8(A, (V & 0x3F) | ((DRegBuf[MMC3_cmd & 0x80 ? 2 : 0] & 2) << 5));
}

static DECLFW(M245Write) {
	MMC3_CMDWrite(A, V);
	if (A < 0xA000)
		FixMMC3PRG(MMC3_cmd);
}

static void M245Power(void) {
	GenMMC3Power();
	SetWriteHandler(0x8000, 0xBFFF, M245Write);
}

void Mapper245_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 256, 8, info->battery);
	cwrap = M245CW;
	pwrap = M245PW;
	info->Power = M245Power;
}

/* ---------------------------- Mapper 249 ------------------------------ */

/* The register selects which bit of a bank number each address line gets. */
static uint32_t M249Scramble(const uint8_t *lines, int count, uint32_t V) {
	uint32_t out = 0;
	while (count--)
		out = out << 1 | (V >> lines[count] & 1);
	return out;
}

static const uint8_t M249CHR[8][6] = {
	{ 2, 3, 4, 5, 6, 7 }, { 5, 6, 7, 4, 3, 2 }, { 3, 7, 6, 2, 4, 5 }, { 4, 5, 7, 6, 2, 3 },
	{ 3, 4, 2, 5, 7, 6 }, { 2, 3, 7, 4, 5, 6 }, { 6, 7, 2, 3, 4, 5 }, { 5, 4, 3, 2, 6, 7 }
};

static void M249PW(uint32_t A, uint8_t V) {
	static const uint8_t lines[4][4] = {
		{ 1, 2, 3, 4 }, { 2, 1, 4, 3 }, { 4, 3, 1, 2 }, { 3, 4, 2, 1 }
	};
	if ((EXPREGS[0] & 3) == 2 && V >= 0x20) {
		V -= 0x20;
		V = (V & 3) | M249Scramble(M249CHR[2], 6, V) << 2;
	} else
		V = (V & 0xE1) | M249Scramble(lines[EXPREGS[0] & 3], 4, V) << 1;
	setprg8(A, V);
}

static void M249CW(uint32_t A, uint8_t V) {
	setchr1(A, (V & 3) | M249Scramble(M249CHR[EXPREGS[0] & 7], 6, V) << 2);
}

static void M249Write(uint32 A, uint8 V) {
	EXPREGS[0] = V;
	FixMMC3PRG(MMC3_cmd);
	FixMMC3CHR(MMC3_cmd);
}

static void M249Power(void) {
	EXPREGS[0] = 0;
	GenMMC3Power();
	SetWriteHandler(0x5000, 0x5FFF, M249Write);
}

void Mapper249_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 256, 8, info->battery);
	cwrap = M249CW;
	pwrap = M249PW;
	info->Power = M249Power;
	AddExState(EXPREGS, 1, 0, "EXPR");
}

/* ---------------------------- Mapper 250 ------------------------------ */

static void M250Write(uint32 A, uint8 V) {
	MMC3_CMDWrite((A & 0xE000) | ((A & 0x400) >> 10), A & 0xFF);
}

static void M250IRQWrite(uint32 A, uint8 V) {
	MMC3_IRQWrite((A & 0xE000) | ((A & 0x400) >> 10), A & 0xFF);
}

static void M250_Power(void) {
	GenMMC3Power();
	SetWriteHandler(0x8000, 0xBFFF, M250Write);
	SetWriteHandler(0xC000, 0xFFFF, M250IRQWrite);
}

void Mapper250_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 256, 8, info->battery);
	info->Power = M250_Power;
}

/* ---------------------------- Mapper 254 ------------------------------ */

static uint8 MR254WRAM(uint32 A) {
	if (EXPREGS[0])
		return WRAM[A - 0x6000];
	return WRAM[A - 0x6000] ^ EXPREGS[1];
}

static void M254Write(uint32 A, uint8 V) {
	switch (A) {
	case 0x8000: EXPREGS[0] = 0xff; break;
	case 0xA001: EXPREGS[1] = V; break;
	}
	MMC3_CMDWrite(A, V);
}

static void M254_Power(void) {
	GenMMC3Power();
	SetWriteHandler(0x8000, 0xBFFF, M254Write);
	SetReadHandler(0x6000, 0x7FFF, MR254WRAM);
}

void Mapper254_Init(CartInfo *info) {
	GenMMC3_Init(info, 128, 128, 8, info->battery);
	info->Power = M254_Power;
	AddExState(EXPREGS, 2, 0, "EXPR");
}

/* ---------------------------- Mapper 472 ------------------------------ */
static void M472PW(uint32_t A, uint8_t V) {
	setprg8(A, V &0x0F | EXPREGS[0] &0xF0);
}

static void M472CW(uint32_t A, uint8_t V) {
	int chrAND =EXPREGS[0] &0x20? 0x7F: 0xFF;
	setchr1(A, V &chrAND | EXPREGS[0] <<3 &~chrAND);
}

static DECLFR(M472Read) {
	return EXPREGS[0];
}

static DECLFW(M472Write) {
	EXPREGS[0] = EXPREGS[0] &0x80 | V &0x7F;
	FixMMC3PRG(MMC3_cmd);
	FixMMC3CHR(MMC3_cmd);
}

static void M472Reset(void) {
	EXPREGS[0] =(EXPREGS[0] ^0x80) &0x80;
	FixMMC3PRG(MMC3_cmd);
	FixMMC3CHR(MMC3_cmd);
}

static void M472Power(void) {
	EXPREGS[0] = 0;	
	GenMMC3Power();
	SetReadHandler(0x6000, 0x7FFF, M472Read);
	SetWriteHandler(0x6000, 0x7FFF, M472Write);
}

void Mapper472_Init(CartInfo *info) {
	GenMMC3_Init(info, 128, 256, 8, 0);
	pwrap = M472PW;
	cwrap = M472CW;
	info->Reset = M472Reset;
	info->Power = M472Power;
	AddExState(EXPREGS, 1, 0, "EXPR");
}


/* ---------------------------- Mapper 555 ------------------------------ */

static uint8_t m555_reg[2];
static uint8_t m555_count_expired;
static uint32_t m555_count;
static uint32_t m555_count_target = 0x20000000;

static SFORMAT M555StateRegs[] = {
	{ m555_reg, 2, "REGS" },
	{ &m555_count, 4 | FCEUSTATE_RLSB, "CNTR" },
	{ &m555_count_expired, 1, "CNTE" },
	{ 0 }
};

static void M555CW(uint32_t A, uint8_t V)
{
	uint16_t base = (m555_reg[0] << 5) & 0x80;

	if ((m555_reg[0] & 0x06) == 0x02) {
		if (V & 0x40) {
			setchr1r(0x10, A, base | (V & 0x07));
		} else {
			setchr1(A, base | (V & 0xFF));
		}
	} else {
		setchr1(A, base | (V & 0x7F));
	}
}

static void M555PW(uint32_t A, uint8_t V) {
	uint16_t mask = ((m555_reg[0] << 3) & 0x18) | 0x07;
	uint16_t base = ((m555_reg[0] << 3) & 0x20);

	setprg8(A, base | (V & mask));
}

static DECLFR(M555Read5)
{
	if (A & 0x800)
		return (0x5C | (m555_count_expired ? 0x80 : 0));
	return WRAM[0x2000 | (A & 0xFFF)];
}

static DECLFW(M555Write5) {
	if (A & 0x800) {
		m555_reg[(A >> 10) & 0x01] = V;
		FixMMC3PRG(MMC3_cmd);
		FixMMC3CHR(MMC3_cmd);
	} else {
		WRAM[0x2000 | (A & 0xFFF)] = V;
	}
}

static void M555Reset(void) {
	m555_count_target = 0x20000000 | ((uint32_t)GameInfo->cspecial << 25);
	m555_count = 0;
	memset(m555_reg, 0, sizeof(m555_reg));
	MMC3RegReset();
}

static void M555Power(void) {
	m555_count_target = 0x20000000 | ((uint32_t)GameInfo->cspecial << 25);
	m555_count = 0;
	memset(m555_reg, 0, sizeof(m555_reg));
	GenMMC3Power();

	SetReadHandler(0x5000, 0x5FFF, M555Read5);
	SetWriteHandler(0x5000, 0x5FFF, M555Write5);

	setprg8r(0x10, 0x6000, 0);
	SetReadHandler(0x6000, 0x7FFF, CartBR);
	SetWriteHandler(0x6000, 0x7FFF, CartBW);
}

static void M555CPUIRQHook(int a) {
	while (a--) {
		if (!(m555_reg[0] & 0x08))
		{
			m555_count = 0;
			m555_count_expired = false;
		}
		else
		{
			if (++m555_count == m555_count_target)
				m555_count_expired = true;
		}
	}
}

void Mapper555_Init(CartInfo *info) {
	GenMMC3_Init(info, 0, 0, 0, info->battery);
	cwrap       = M555CW;
	pwrap       = M555PW;
	info->Power = M555Power;
	info->Reset = M555Reset;
	MapIRQHook  = M555CPUIRQHook;
	AddExState(M555StateRegs, ~0, 0, NULL);

	WRAMSIZE = 16 * 1024;
	WRAM = (uint8_t *)FCEU_gmalloc(WRAMSIZE);
	SetupCartPRGMapping(0x10, WRAM, WRAMSIZE, 1);
	AddExState(WRAM, WRAMSIZE, 0, "WRAM");

	CHRRAMSIZE = 8 * 1024;
	CHRRAM = (uint8_t *)FCEU_gmalloc(CHRRAMSIZE);
	SetupCartCHRMapping(0x10, CHRRAM, CHRRAMSIZE, 1);
	AddExState(CHRRAM, CHRRAMSIZE, 0, "CHRR");
}

/* ---------------------------- Mapper 392 ------------------------------ */
static void M392PW(uint32_t A, uint8_t V) {
	if (EXPREGS[0] &0x10)
		setprg8(A, V &0x0F | EXPREGS[0] <<4);
	else
		setprg32(0x8000, 0x20);
}

static void M392CW(uint32_t A, uint8_t V) {
	if (EXPREGS[0] &0x10)
		setchr1(A, V &0x7F | EXPREGS[0] <<7);
	else
		setchr8r(0x10, 0);
}

static DECLFW(M392Write) {
	if (~EXPREGS[0] &0x10) {
		EXPREGS[0] = V;
		FixMMC3PRG(MMC3_cmd);
		FixMMC3CHR(MMC3_cmd);
	}
	CartBW(A, V);
}

static void M392Power(void) {
	EXPREGS[0] = 0;
	GenMMC3Power();
	SetWriteHandler(0x6000, 0x7fff, M392Write);
}

static void M392Reset(void) {
	EXPREGS[0] = 0;
	FixMMC3PRG(MMC3_cmd);
	FixMMC3CHR(MMC3_cmd);
}

void Mapper392_Init(CartInfo *info) {
	GenMMC3_Init(info, 128, 128, 8, info->battery);
	cwrap = M392CW;
	pwrap = M392PW;
	info->Power = M392Power;
	info->Reset = M392Reset;
	AddExState(EXPREGS, 1, 0, "EXPR");

	CHRRAMSIZE = 8 * 1024;
	CHRRAM = (uint8_t *)FCEU_gmalloc(CHRRAMSIZE);
	SetupCartCHRMapping(0x10, CHRRAM, CHRRAMSIZE, 1);
}

/* ---------------------------- UNIF Boards ----------------------------- */

void TBROM_Init(CartInfo *info) {
	GenMMC3_Init(info, 64, 64, 0, 0);
}

void TEROM_Init(CartInfo *info) {
	GenMMC3_Init(info, 32, 32, 0, 0);
}

void TFROM_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 64, 0, 0);
}

void TGROM_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 0, 0, 0);
}

void TKROM_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 256, 8, info->battery);
}

void TLROM_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 256, 0, 0);
}

void TSROM_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 256, 8, 0);
}

void TLSROM_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 256, 8, 0);
	cwrap = TKSWRAP;
	mwrap = GENNOMWRAP;
	PPU_hook = TKSPPU;
	AddExState(&PPUCHRBus, 1, 0, "PPUC");
}

void TKSROM_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 256, 8, info->battery);
	cwrap = TKSWRAP;
	mwrap = GENNOMWRAP;
	PPU_hook = TKSPPU;
	AddExState(&PPUCHRBus, 1, 0, "PPUC");
}

void TQROM_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 64, 0, 0);
	cwrap = TQWRAP;
	CHRRAMSIZE = 8192;
	CHRRAM = (uint8_t*)FCEU_gmalloc(CHRRAMSIZE);
	SetupCartCHRMapping(0x10, CHRRAM, CHRRAMSIZE, 1);
   AddExState(CHRRAM, CHRRAMSIZE, 0, "CHRR");
}

void HKROM_Init(CartInfo *info) {
	GenMMC3_Init(info, 512, 512, 1, info->battery);
<<<<<<< HEAD
	isRevB = 0;
	isMMC6 = 1;
=======
=======
	GameStateRestore = StateRestore;
>>>>>>> 2713ffd (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}
