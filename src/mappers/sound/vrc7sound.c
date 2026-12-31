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

#include "mapinc.h"
<<<<<<< HEAD
#include "vrc7_fm.h"

=======
#include "emu2413.h"
#include "vrc7sound.h"

<<<<<<< HEAD
static int32_t dwave = 0;
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
static uint8_t playing;
<<<<<<< HEAD
static uint8_t soundoff;	/* it's held in reset */
static vrc7_fm_t fm;
static vrc7_fm_state_t fmstate;	/* its state at the end of a frame, for states */
=======
static OPLL *VRC7Sound = NULL;
<<<<<<< HEAD
>>>>>>> 05714627 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
static uint8_t vrc7idx, preg[3], creg[8], mirr;
static uint8_t IRQLatch, IRQa, IRQd;
static int32_t IRQCount, CycleCount;
static uint8_t *WRAM = NULL;
static uint32_t WRAMSIZE;
=======
static uint8 vrc7idx, preg[3], creg[8], mirr;
static uint8 IRQLatch, IRQa, IRQd;
static int32 IRQCount, CycleCount;
static uint8 *WRAM = NULL;

#ifndef WRAM_SIZE
#define WRAM_SIZE 8192
#endif
>>>>>>> 4cb56bf0 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

static SFORMAT StateRegs[] =
{
	{ &vrc7idx, 1, "VRCI" },
	{ preg, 3, "PREG" },
	{ creg, 8, "CREG" },
	{ &mirr, 1, "MIRR" },
	{ &IRQa, 1, "IRQA" },
	{ &IRQd, 1, "IRQD" },
	{ &IRQLatch, 1, "IRQL" },
	{ &IRQCount, 4 | FCEUSTATE_RLSB, "IRQC" },
	{ &CycleCount, 4 | FCEUSTATE_RLSB, "CYCC" },
	{ 0 }
};

/* VRC7 Sound */

#define SAMPLE 36		/* cycles */
#define LEVEL 1196

static int32_t fmcount;		/* cycles until the next sample */
static int32_t fmlast;		/* the one that is heard */

/* Where the sound has got to, in cycles and in what is written: cycles too, or
 * sixteenths of samples in low quality */
static int32_t fmtime;
static int32_t fmpos;

static int32_t VRC7Pos(int32_t time) {
	if (FSettings.soundq >= 1)
		return time;
	return ((uint32_t)time << 16) / soundtsinc;
}

static void VRC7Add(int32_t pos, int32_t end, int32_t sample) {
	int32_t amp;

	if (!sample || pos >= end)
		return;
	/* 11 dB above a square of the APU, as was measured */
	amp = GetExpOutput(SND_VRC7, sample * LEVEL / 1024);
	if (FSettings.soundq >= 1) {
		for (; pos < end; pos++)
			WaveHi[pos] += amp;
	} else {
		int32_t last = end >> 4;
		int32_t i = pos >> 4;

		amp /= 16;
		if (i == last) {
			Wave[i] += amp * (end - pos);
			return;
		}
		Wave[i] += amp * (16 - (pos & 15));
		while (++i < last)
			Wave[i] += amp * 16;
		if (end & 15)
			Wave[i] += amp * (end & 15);
	}
}

static void VRC7Run(void) {
	int32_t mix[256];
	int32_t end = SOUNDTS;
	int32_t time = fmtime + fmcount;
	int32_t left, to;
	int i, n;

	if (!FSettings.SndRate || end <= fmtime)
		return;

	left = (time < end) ? ((end - time + SAMPLE - 1) / SAMPLE) : 0;
	while (left > 0) {
		n = (left < 256) ? left : 256;
		memset(mix, 0, n * sizeof(mix[0]));
		vrc7_fm_run(&fm, mix, n, 0x3F);
		for (i = 0; i < n; i++) {
			to = VRC7Pos(time);
			VRC7Add(fmpos, to, fmlast);
			fmpos = to;
			fmlast = mix[i];
			time += SAMPLE;
		}
		left -= n;
	}
	to = VRC7Pos(end);
	VRC7Add(fmpos, to, fmlast);
	fmpos = to;
	fmcount = time - end;
	fmtime = end;
}

<<<<<<< HEAD
/* Also when states are loaded, in low quality as well */
static void VRC7HiSync(int32_t pos) {
	fmpos = pos;
	fmtime = (FSettings.soundq >= 1) ? pos : (int32_t)((soundtsinc * (uint32_t)pos) >> 16);
}

static void VRC7Fill(int Count) {
	VRC7Run();
	VRC7HiSync(Count);
	vrc7_fm_save_state(&fm, &fmstate);
=======
<<<<<<< HEAD
static void UpdateOPLNEO(int32_t *WaveBuf, int Count) {
	VRC7Mix(WaveBuf, Count, 4);
}

static void UpdateOPL(int Count) {
	int32_t z, a;
	z = ((SOUNDTS << 16) / soundtsinc) >> 4;
	a = z - dwave;
<<<<<<< HEAD
	VRC7Mix(&Wave[dwave], a, 1);
=======
=======
static void UpdateOPLNEO(int32 *Wave, int Count) {
	OPLL_fillbuf(VRC7Sound, Wave, Count, 4);
}

static void UpdateOPL(int Count) {
	int32 z = ((SOUNDTS << 16) / soundtsinc) >> 4;
	int32 a = z - dwave;
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	if (VRC7Sound && a)
		OPLL_fillbuf(VRC7Sound, &Wave[dwave], a, 1);
<<<<<<< HEAD
>>>>>>> 1837df34 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
=======
static int32 dwave = 0;

static OPLL *chip = NULL;

static void OPLL_fillbuf(OPLL *opll, int32 *buf, int32 len, int shift) {
	while (len > 0) {
		*buf += GetOutput(SND_VRC7, (OPLL_calc(chip) + 32768)) << shift;
		buf++;
		len--;
	}
}

static void UpdateOPLNEO(int32 *buf, int Count) {
	OPLL_fillbuf(chip, buf, Count, 4);
}

static void UpdateOPL(int Count) {
	int32 z, a;
	z = ((SOUNDTS << 16) / soundtsinc) >> 4;
	a = z - dwave;
	if (a) {
		OPLL_fillbuf(chip, &Wave[dwave], a, 1);
    }
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> b490c0c5 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	dwave = 0;
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

<<<<<<< HEAD
static void VRC7HiFill(void) {
	VRC7Run();
	vrc7_fm_save_state(&fm, &fmstate);
=======
DECLFW(VRC7Sound_Write) {
	if (!chip) {
		return;
	}

    switch (A & 0xF030) {
    case 0x9010:
		OPLL_writeIO(chip, 0, V);
        break;
	case 0x9030:
		GameExpSound[SND_VRC7 - 6].Fill = UpdateOPL;
		GameExpSound[SND_VRC7 - 6].NeoFill = UpdateOPLNEO;
		OPLL_writeIO(chip, 1, V);
		break;
	}
}

static void VRC7SC(void) {
	if (chip) {
		OPLL_setChipType(chip, OPLL_VRC7_TONE);
		OPLL_setRate(chip, FSettings.SndRate ? FSettings.SndRate : 44100);
		OPLL_resetPatch(chip, OPLL_VRC7_TONE);
	}
}

static void VRC7SKill(void) {
<<<<<<< HEAD
	if (VRC7Sound)
		OPLL_delete(VRC7Sound);
	VRC7Sound = NULL;
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

/* The chip is silent until it is first written to. */
static void VRC7Start(int start) {
	playing = start;
	GameExpSound.Fill = start ? VRC7Fill : NULL;
	GameExpSound.HiFill = start ? VRC7HiFill : NULL;
}

static void VRC7SC(void) {
	GameExpSound.RChange = VRC7SC;
	GameExpSound.HiSync = VRC7HiSync;
	fmtime = fmpos = 0;
}

static void VRC7_ESI(void) {
	VRC7SC();
	VRC7Start(0);
	vrc7_fm_init(&fm);
	vrc7_fm_save_state(&fm, &fmstate);
	fmcount = SAMPLE;
	fmlast = 0;
	soundoff = 0;
}

/* VRC7 Sound */

<<<<<<< HEAD
static void Sync(void) {
	uint8_t i;
=======
static void VRC7Sync(void) {
	uint8 i;
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	setprg8r(0x10, 0x6000, 0);
	setprg8(0x8000, preg[0]);
	setprg8(0xA000, preg[1]);
	setprg8(0xC000, preg[2]);
	setprg8(0xE000, ~0);
	for (i = 0; i < 8; i++)
		setchr1(i << 10, creg[i]);
	switch (mirr & 3) {
	case 0: setmirror(MI_V); break;
	case 1: setmirror(MI_H); break;
	case 2: setmirror(MI_0); break;
	case 3: setmirror(MI_1); break;
=======
	if (chip) {
		OPLL_delete(chip);
		chip = NULL;
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	}
}

<<<<<<< HEAD
<<<<<<< HEAD
static DECLFW(VRC7SW) {
	if (soundoff)
		return;
	if (!playing)
		VRC7Start(1);
	VRC7Run();
	vrc7_fm_write(&fm, vrc7idx, V);
=======
=======
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
static void VRC7SW(uint32 A, uint8 V) {
	if (FSettings.SndRate) {
		OPLL_writeReg(VRC7Sound, vrc7idx, V);
		if (!playing)
			VRC7Start(1);
=======
void VRC7Sound_ESI(void) {
	if (!(chip = OPLL_new(3579545, FSettings.SndRate ? FSettings.SndRate : 44100))) {
		return;
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	}
<<<<<<< HEAD
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

static void VRC7Write(uint32 A, uint8 V) {
	A |= (A & 8) << 1;	/* another two-in-oooone */
	if (A >= 0xA000 && A <= 0xDFFF) {
		A &= 0xF010;
		creg[((A >> 4) & 1) | ((A - 0xA000) >> 11)] = V;
		VRC7Sync();
	} else if (A == 0x9030) {
		VRC7SW(A, V);
	} else switch (A & 0xF010) {
		case 0x8000: preg[0] = V; VRC7Sync(); break;
		case 0x8010: preg[1] = V; VRC7Sync(); break;
		case 0x9000: preg[2] = V; VRC7Sync(); break;
		case 0x9010: vrc7idx = V; break;
<<<<<<< HEAD
		case 0xE000:
			mirr = V & 3;
			Sync();
			if (soundoff != ((V >> 6) & 1)) {
				if (playing)
					VRC7Run();
				soundoff = (V >> 6) & 1;
				if (soundoff)
					vrc7_fm_reset(&fm);
			}
			break;
=======
		case 0xE000: mirr = V & 3; VRC7Sync(); break;
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
		case 0xE010: IRQLatch = V; X6502_IRQEnd(FCEU_IQEXT); break;
		case 0xF000:
			/* bit 2 has it count cycles instead of scanlines */
			IRQa = (V & 2) ? V & 6 : 0;
			IRQd = V & 5;
			if (V & 2)
				IRQCount = IRQLatch;
			CycleCount = 0;
			X6502_IRQEnd(FCEU_IQEXT);
			break;
		case 0xF010:
			IRQa = (IRQd & 1) ? IRQd : 0;
			X6502_IRQEnd(FCEU_IQEXT);
			break;
		}
}

static void VRC7Power(void) {
	VRC7Sync();
	SetWriteHandler(0x6000, 0x7FFF, CartBW);
	SetReadHandler(0x6000, 0xFFFF, CartBR);
	SetWriteHandler(0x8000, 0xFFFF, VRC7Write);
	FCEU_CheatAddRAM(WRAM_SIZE >> 10, 0x6000, WRAM);
}

static void VRC7Close(void) {
	if (WRAM)
		FCEU_gfree(WRAM);
	WRAM = NULL;
}

static void VRC7IRQHook(int a) {
	if (IRQa & 4) {
		IRQCount += a;
		while (IRQCount >= 0x100) {
			IRQCount += IRQLatch - 0x100;
			X6502_IRQBegin(FCEU_IQEXT);
		}
	} else if (IRQa) {
		CycleCount += a * 3;
		while (CycleCount >= 341) {
			CycleCount -= 341;
			IRQCount++;
			if (IRQCount == 0x100) {
				IRQCount = IRQLatch;
				X6502_IRQBegin(FCEU_IQEXT);
			}
		}
=======

	GameExpSound[SND_VRC7 - 6].RChange = VRC7SC;
	GameExpSound[SND_VRC7 - 6].Kill = VRC7SKill;

	VRC7SC();
}

void VRC7Sound_AddStateInfo(void) {
	if (!chip) {
		return;
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	}

<<<<<<< HEAD
<<<<<<< HEAD
static int32_t VRC7IRQAhead(void) {
	if (IRQa & 4)
		return (IRQCount < 0xFF) ? 0x100 - IRQCount : 1;
	return IRQa ? X6502_ScanlinesAhead(341 - CycleCount, 0x100 - IRQCount) : X6502_NEVER;
}

/* What of the operators was in states before, as a build with 64-bit pointers saved
 * it and as one with 32-bit pointers did */
#define OLD_WORDS_64 34
#define OLD_WORDS_32 31
#define NO_OLD_SLOTS 0xFFFFFFFFu	/* no slot begins with this */
static uint32_t oldSlots64[12][OLD_WORDS_64];
static uint32_t oldSlots32[12][OLD_WORDS_32];
=======
=======
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
<<<<<<< HEAD
/* The slots as a build with 32-bit pointers saved them before version
 * 9901: words 0 to 16 as they are now, a pointer, then what are now words
 * 20 to 32. Read, but never written. */
#define OLD_SLOT_WORDS 31
#define NO_OLD_SLOTS   0xFFFFFFFFu	/* no slot begins with this */
static uint32_t oldSlots[12][OLD_SLOT_WORDS];
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

static void SoundRestore(int version) {
	uint8_t regs[0x40];
	int i;

	/* All follows from the registers and the state. */
	memcpy(regs, fm.regs, sizeof(regs));
	vrc7_fm_init(&fm);
	for (i = 0; i < 8; i++)
		vrc7_fm_write(&fm, i, regs[i]);
	for (i = 0x10; i < 0x40; i++)
		if ((i & 15) < 6)
			vrc7_fm_write(&fm, i, regs[i]);
	if (oldSlots64[0][0] == NO_OLD_SLOTS && oldSlots32[0][0] == NO_OLD_SLOTS)
		vrc7_fm_load_state(&fm, &fmstate);
	else {
		/* where phase, mode and level were */
		for (i = 0; i < 12; i++) {
			if (oldSlots64[0][0] != NO_OLD_SLOTS)
				vrc7_fm_load_old_slot(&fm, i, oldSlots64[i][20], oldSlots64[i][29], oldSlots64[i][30]);
			else
				vrc7_fm_load_old_slot(&fm, i, oldSlots32[i][18], oldSlots32[i][27], oldSlots32[i][28]);
		}
		vrc7_fm_save_state(&fm, &fmstate);
		fmlast = 0;
		soundoff = 0;
	}
	oldSlots64[0][0] = oldSlots32[0][0] = NO_OLD_SLOTS;

	if (fmcount < 0 || fmcount > SAMPLE)
		fmcount = SAMPLE;
	if (fmlast < -0x6000 || fmlast > 0x6000)
		fmlast = 0;
	soundoff &= 1;
	/* A state without it leaves this as it is. */
	VRC7Start(playing != 0);
<<<<<<< HEAD
=======

	/* Bounds what was loaded, and works out what follows from it. */
=======
=======
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
<<<<<<< HEAD
static void StateRestore(int version) {
	Sync();

	/* Must run unconditionally: the SLOT savestate chunk restores raw
	 * OPLL_SLOT contents including the sintbl wavetable pointer, which
	 * is only valid for the process that saved the state. forceRefresh
	 * re-derives sintbl and the other rate/patch-dependent fields.
	 * Previously guarded out on GEKKO together with the (also since-
	 * unguarded) sound-state registration. */
=======
=======
>>>>>>> aee58a21 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
static void VRC7StateRestore(int version) {
	VRC7Sync();
#ifndef GEKKO
>>>>>>> 3d5c6915 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 55d09626 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	OPLL_forceRefresh(VRC7Sound);
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

static void SoundStateAdd(void) {
	AddExState(&playing, 1, 0, "PLAY");
	AddExState(&soundoff, 1, 0, "SOFF");
	AddExState(&fm.regs[0x10], 6, 0, "LFQ0");
	AddExState(&fm.regs[0x20], 6, 0, "HFQ0");
	AddExState(&fm.regs[0x30], 6, 0, "VOLI");
	AddExState(&fm.regs[0x00], 8, 0, "CUSI");
	AddExState(&fmcount, 4 | FCEUSTATE_RLSB, 0, "FMCN");
	AddExState(&fmlast, 4 | FCEUSTATE_RLSB, 0, "FMLA");
	AddExState(&fmpos, 4 | FCEUSTATE_RLSB, 0, "FMPO");
	AddExState(&fmstate.clock, 4 | FCEUSTATE_RLSB, 0, "FMCL");
	AddExState(&fmstate.vibrato, 4 | FCEUSTATE_RLSB, 0, "FMVI");
	AddExState(&fmstate.tremolo, 4 | FCEUSTATE_RLSB, 0, "FMTR");
	AddExState(fmstate.phases, sizeof(fmstate.phases) | FCEUSTATE_RLSB_ARRAY(4), 0, "FMPH");
	AddExState(fmstate.outs, sizeof(fmstate.outs) | FCEUSTATE_RLSB_ARRAY(2), 0, "FMOU");
	AddExState(fmstate.states, sizeof(fmstate.states), 0, "FMST");
	AddExState(fmstate.levels, sizeof(fmstate.levels), 0, "FMLE");
	AddExState(&fmstate.test, 1, 0, "FMTE");
#define OLD (FCEUSTATE_RLSB_ARRAY(4) | FCEUSTATE_WAS_RAW | FCEUSTATE_LOADONLY)
	oldSlots64[0][0] = oldSlots32[0][0] = NO_OLD_SLOTS;
	AddExState(oldSlots64, sizeof(oldSlots64) | OLD, 0, "SLOT");
	AddExState(oldSlots32, sizeof(oldSlots32) | OLD, 0, "SLOT");
#undef OLD
}

static void StateRestore(int version) {
	/* It is kept below a scanline's length. */
	if (CycleCount < 0 || CycleCount >= 341)
		CycleCount = 0;
	IRQCount &= 0xFF;
	Sync();
	SoundRestore(version);
}

void Mapper85_Init(CartInfo *info) {
	info->Power = VRC7Power;
	info->Close = VRC7Close;
	MapIRQHook = VRC7IRQHook;
<<<<<<< HEAD
	X6502_SetMapIRQAhead(VRC7IRQHook, VRC7IRQAhead);
=======
<<<<<<< HEAD
>>>>>>> 05714627 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	WRAMSIZE = 8192;
	WRAM = (uint8_t*)FCEU_gmalloc(WRAMSIZE);
	SetupCartPRGMapping(0x10, WRAM, WRAMSIZE, 1);
	AddExState(WRAM, WRAMSIZE, 0, "WRAM");
=======
	WRAM = (uint8*)FCEU_gmalloc(WRAM_SIZE);
	SetupCartPRGMapping(0x10, WRAM, WRAM_SIZE, 1);
	AddExState(WRAM, WRAM_SIZE, 0, "WRAM");
>>>>>>> 4cb56bf0 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	if (info->battery) {
		info->SaveGame[0] = WRAM;
		info->SaveGameLen[0] = WRAM_SIZE;
	}
	GameStateRestore = VRC7StateRestore;
	VRC7_ESI();
	AddExState(&StateRegs, ~0, 0, 0);

	SoundStateAdd();
}
=======
	/* Sound states */
	AddExState(&chip->clk, sizeof(chip->clk), 0, "CLK7");
	AddExState(&chip->rate, sizeof(chip->rate), 0, "RATE");
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

<<<<<<< HEAD
void NSFVRC7_Init(void) {
	SetWriteHandler(0x9010, 0x901F, VRC7Write);
	SetWriteHandler(0x9030, 0x903F, VRC7Write);
	vrc7idx = 0;
	VRC7_ESI();
	GameStateRestore = SoundRestore;
	AddExState(&vrc7idx, 1, 0, "VRCI");
	SoundStateAdd();
=======
	AddExState(&chip->chip_type, sizeof(chip->chip_type), 0, "CHIP");

	AddExState(&chip->adr, sizeof(chip->adr), 0, "ADR7");

	AddExState(&chip->inp_step, sizeof(chip->inp_step), 0, "ISTP");
	AddExState(&chip->out_step, sizeof(chip->out_step), 0, "OSTP");
	AddExState(&chip->out_time, sizeof(chip->out_time), 0, "OTME");

	AddExState(chip->reg, sizeof(chip->reg), 0, "REG7");
	AddExState(&chip->test_flag, sizeof(chip->test_flag), 0, "TFLG");
	AddExState(&chip->slot_key_status, sizeof(chip->slot_key_status), 0, "SKST");
	AddExState(&chip->rhythm_mode, sizeof(chip->rhythm_mode), 0, "RMOD");

	AddExState(&chip->eg_counter, sizeof(chip->eg_counter), 0, "ECTR");

	AddExState(&chip->pm_phase, sizeof(chip->pm_phase), 0, "PMPH");
	AddExState(&chip->am_phase, sizeof(chip->am_phase), 0, "AMPH");

	AddExState(&chip->lfo_am, sizeof(chip->lfo_am), 0, "LFO7");

	AddExState(&chip->noise, sizeof(chip->noise), 0, "NOIS");
	AddExState(&chip->short_noise, sizeof(chip->short_noise), 0, "SNOS");

	AddExState(chip->patch_number, sizeof(chip->patch_number), 0, "PTNM");

	/* VRC7 only uses 12 slots */
	AddExState(&chip->slot[0], sizeof(chip->slot[0]), 0, "SL00");
    AddExState(&chip->slot[1], sizeof(chip->slot[1]), 0, "SL01");
    AddExState(&chip->slot[2], sizeof(chip->slot[2]), 0, "SL02");
    AddExState(&chip->slot[3], sizeof(chip->slot[3]), 0, "SL03");
    AddExState(&chip->slot[4], sizeof(chip->slot[4]), 0, "SL04");
    AddExState(&chip->slot[5], sizeof(chip->slot[5]), 0, "SL05");
    AddExState(&chip->slot[6], sizeof(chip->slot[6]), 0, "SL06");
    AddExState(&chip->slot[7], sizeof(chip->slot[7]), 0, "SL07");
    AddExState(&chip->slot[8], sizeof(chip->slot[8]), 0, "SL08");
    AddExState(&chip->slot[9], sizeof(chip->slot[9]), 0, "SL09");
    AddExState(&chip->slot[10], sizeof(chip->slot[10]), 0, "SL10");
    AddExState(&chip->slot[11], sizeof(chip->slot[11]), 0, "SL11");

	AddExState(&chip->mask, sizeof(chip->mask), 0, "MASK");

	AddExState(chip->ch_out, sizeof(chip->ch_out), 0, "CHOU");
	AddExState(chip->mix_out, sizeof(chip->mix_out), 0, "MIXO");

	/* custom patches */
	AddExState(&chip->patch[0], sizeof(chip->patch[0]), 0, "PAT0");
	AddExState(&chip->patch[1], sizeof(chip->patch[1]), 0, "PAT1");
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}
