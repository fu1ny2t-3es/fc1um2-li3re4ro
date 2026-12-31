/* FCEUmm - NES/Famicom Emulator
 *
 * Copyright notice for this file:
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

/* NES 2.0 Mapper 210 - simplified version of Mapper 19 
 * Namco 175 - submapper 1 - optional wram, hard-wired mirroring
 * Namco 340 - submapper 2 - selectable H/V/0 mirroring
 */

#include "mapinc.h"

<<<<<<< HEAD
static uint16_t IRQCount;
static uint8_t IRQa;

/* A battery keeps both, so the chip's own RAM follows the work RAM. */
#define WRAM_SIZE 8192
#define IRAM_SIZE 128
static uint8_t WRAM[WRAM_SIZE + IRAM_SIZE];
#define IRAM (WRAM + WRAM_SIZE)

static uint8 AWRAM(uint32 A) { return(WRAM[A - 0x6000]); }
static void BWRAM(uint32 A, uint8 V) { WRAM[A - 0x6000] = V; }

void Mapper19_ESI(void);

static uint8_t NTAPage[4];

static uint8_t dopol;
static uint8_t gorfus;
static uint8_t gorko;

static void NamcoFillOn(void);
static void NamcoRun(void);
static void NewTurns(void);

static int is210;	/* Lesser mapper. */

/* Of the sound chip on its board. Next to a square of the APU, one channel alone was
 * measured as 11 to 13 dB louder, 16 to 17 or 18 to 19.5. Submappers 3 to 5 say which it
 * is, and the one in the middle is taken if nothing does. */
static int32_t level;
#define LEVEL_USUAL 74

static uint8_t PRG[3];
static uint8_t CHR[8];
static uint8_t CHRMap[8];	/* the CHR bank each slot has mapped */

static SFORMAT N106_StateRegs[] = {
	{ PRG, 3, "PRG" },
	{ CHR, 8, "CHR" },
	{ CHRMap, 8, "CHRM" },
	{ NTAPage, 4, "NTA" },
	{ &IRQCount, 2 | FCEUSTATE_RLSB, "IRQC" },
	{ &IRQa, 1, "IRQA" },
	{ &dopol, 1, "GORF" },
	{ &gorfus, 1, "DOPO" },
	{ &gorko, 1, "GORK" },
=======
static uint8 prg[4];
static uint8 chr[8];
static uint8 wram_enable;

static SFORMAT StateRegs[] = {
	{ prg, 3, "PRG" },
	{ chr, 8, "CHR" },
    { &wram_enable, 1, "WREN" },
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	{ 0 }
};

static void Sync(void) {
	setprg8(0x8000, prg[0] & 0x3F);
	setprg8(0xA000, prg[1] & 0x3F);
	setprg8(0xC000, prg[2] & 0x3F);
	setprg8(0xE000, prg[3] & 0x3F);

	setchr1(0x0000, chr[0]);
	setchr1(0x0400, chr[1]);
	setchr1(0x0800, chr[2]);
	setchr1(0x0C00, chr[3]);
	setchr1(0x1000, chr[4]);
	setchr1(0x1400, chr[5]);
	setchr1(0x1800, chr[6]);
	setchr1(0x1C00, chr[7]);

	if (iNESCart.submapper != 1) {
		switch((prg[0] >> 6) & 0x03) {
		case 0: setmirror(MI_0); break;
		case 1: setmirror(MI_V); break;
		case 2: setmirror(MI_H); break;
		case 3: setmirror(MI_0); break;
		}
	}
}

<<<<<<< HEAD
<<<<<<< HEAD
/* It doesn't go on from the last one. */
static void NextAddress(void) {
	if ((dopol & 0x80) && dopol != 0xFF)
		dopol++;
}

static DECLFR(Namco_Read4800) {
	uint8_t ret;

	/* Where channels are in their waves is in there too. */
	if ((dopol & 0x40) && GameExpSound.Fill)
		NamcoRun();
	ret = IRAM[dopol & 0x7f];
	NextAddress();
=======
=======
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
<<<<<<< HEAD
static DECLFR(Namco_Read4800) {
	uint8_t ret = IRAM[dopol & 0x7f];
=======
static uint8 Namco_Read4800(uint32 A) {
	uint8 ret = IRAM[dopol & 0x7f];
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	/* Maybe I should call NamcoSoundHack() here? */
	if (dopol & 0x80)
		dopol = (dopol & 0x80) | ((dopol + 1) & 0x7f);
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	return ret;
}

static uint8 Namco_Read5000(uint32 A) { return(IRQCount); }
static uint8 Namco_Read5800(uint32 A) { return(IRQCount >> 8); }

<<<<<<< HEAD
static DECLFR(Namco_Read5800) {
	return(IRQCount >> 8);
}

static void FASTAPASS(2) DoNTARAMROM(int w, uint8_t V) {
=======
static void DoNTARAMROM(int w, uint8 V) {
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	NTAPage[w] = V;
	if (V >= 0xE0)
		setntamem(NTARAM + ((V & 1) << 10), 1, w);
	else {
		V &= CHRmask1[0];
		setntamem(CHRptr[0] + (V << 10), 0, w);
	}
}

static void FixNTAR(void) {
	int x;
	for (x = 0; x < 4; x++)
		DoNTARAMROM(x, NTAPage[x]);
}

<<<<<<< HEAD
static void FASTAPASS(2) DoCHRRAMROM(int x, uint8_t V) {
=======
static void DoCHRRAMROM(int x, uint8 V) {
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	CHR[x] = V;
	if (!is210 && !((gorfus >> ((x >> 2) + 6)) & 1) && (V >= 0xE0)) {
	} else
		CHRMap[x] = V;
	setchr1(x << 10, CHRMap[x]);
}

static void FixCRR(void) {
	int x;
	for (x = 0; x < 8; x++)
		DoCHRRAMROM(x, CHR[x]);
}

static void Mapper19C0D8_write(uint32 A, uint8 V) {
	DoNTARAMROM((A - 0xC000) >> 11, V);
}

<<<<<<< HEAD
static DECLFW(Mapper19_write) {
=======
static uint32_t FreqCache[8];
static uint32_t EnvCache[8];
static uint32_t LengthCache[8];

static void FixCache(int a, int V) {
	int w = (a >> 3) & 0x7;
	switch (a & 0x07) {
	case 0x00: FreqCache[w] &= ~0x000000FF; FreqCache[w] |= V; break;
	case 0x02: FreqCache[w] &= ~0x0000FF00; FreqCache[w] |= V << 8; break;
	case 0x04:
		FreqCache[w] &= ~0x00030000; FreqCache[w] |= (V & 3) << 16;
		/* something wrong here http://www.romhacking.net/forum/index.php?topic=21907.msg306903#msg306903 */
		/* LengthCache[w] = (8 - ((V >> 2) & 7)) << 2; */
		/* fix be like in https://github.com/SourMesen/Mesen/blob/cda0a0bdcb5525480784f4b8c71de6fc7273b570/Core/Namco163Audio.h#L61 */
		LengthCache[w] = 256 - (V & 0xFC);
=======
static DECLFR(AWRAM) {
    A = ((A - 0x6000) & (WRAMSIZE -1));
	return WRAM[A];
}

static DECLFW(BWRAM) {
    if (wram_enable) {
        A = ((A - 0x6000) & (WRAMSIZE -1));
	    WRAM[A] = V;
    }
}

static DECLFW(M210Write) {
	switch (A & 0xF800) {
	case 0x8000:
	case 0x8800:
	case 0x9000:
	case 0x9800:
	case 0xA000:
	case 0xA800:
	case 0xB000:
	case 0xB800:
		chr[(A - 0x8000) >> 11] = V;
		Sync();
		break;
	case 0xC000:
		wram_enable = V & 0x01;
		break;
	case 0xE000:
	case 0xE800:
	case 0xF000:
		prg[(A - 0xE000) >> 11] = V;
		Sync();
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
		break;
<<<<<<< HEAD
	/* (V & 0xF) is 0..15; 15 * 576716 = 8650740 fits an int32 exactly, so
	 * the old (double) multiply produced an integer result anyway - compute
	 * it directly to keep this audio TU free of floating point. */
	case 0x07: EnvCache[w] = (uint32_t)(V & 0xF) * 576716; break;
=======
>>>>>>> f4f72e36 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	}
}

<<<<<<< HEAD
static void Mapper19_write(uint32 A, uint8 V) {
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	A &= 0xF800;
	if (A >= 0x8000 && A <= 0xb800)
		DoCHRRAMROM((A - 0x8000) >> 11, V);
	else
		switch (A) {
		case 0x4800:
			if (FSettings.SndRate) {
				if (dopol & 0x40)
					NamcoFillOn();
				if (GameExpSound.Fill)
					NamcoRun();
			}
			if ((dopol & 0x7f) == 0x7f && ((IRAM[0x7f] ^ V) & 0x70)) {
				IRAM[0x7f] = V;
				NewTurns();
			}
			IRAM[dopol & 0x7f] = V;
			NextAddress();
			break;
		case 0xf800:
			dopol = V; break;
		case 0x5000:
			IRQCount &= 0xFF00; IRQCount |= V; X6502_IRQEnd(FCEU_IQEXT); break;
		case 0x5800:
			IRQCount &= 0x00ff; IRQCount |= (V & 0x7F) << 8;
			IRQa = V & 0x80;
			X6502_IRQEnd(FCEU_IQEXT);
			break;
		case 0xE000:
			if (((gorko ^ V) & 0x40) && FSettings.SndRate && GameExpSound.Fill)
				NamcoRun();
			gorko = V & 0xC0;
			PRG[0] = V & 0x3F;
			SyncPRG();
			if (is210) {
				gorko = V >> 6;
				SyncMirror();
			}
			break;
		case 0xE800:
			gorfus = V & 0xC0;
			FixCRR();
			PRG[1] = V & 0x3F;
			SyncPRG();
			break;
		case 0xF000:
			PRG[2] = V & 0x3F;
			SyncPRG();
			break;
		}
}
=======
static void M210Power(void) {
	int i;
	for (i = 0; i < 4; i++) prg[i] = 0xFC | i;
	for (i = 0; i < 4; i++) chr[0 | i] = 0 | i;
	for (i = 0; i < 4; i++) chr[4 | i] = 4 | i;
	wram_enable = 0;
	Sync();
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

<<<<<<< HEAD
/* States once had where a channel was in its wave in these, and now have this. */
#define IN_IRAM 0xFFFFFFFF
static uint32_t oldindex[8];
=======
<<<<<<< HEAD
static int dwave = 0;
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

static int32_t vcount[8];	/* cycles until a channel's next turn */

/* Where the sound has got to, in cycles and in what is written: cycles too, or
 * sixteenths of samples in low quality */
static int32_t nmtime;
static int32_t CVBC;

static SFORMAT N106_SStateRegs[] =
{
	{ &oldindex[0], 4 | FCEUSTATE_RLSB, "IDX0" },
	{ &oldindex[1], 4 | FCEUSTATE_RLSB, "IDX1" },
	{ &oldindex[2], 4 | FCEUSTATE_RLSB, "IDX2" },
	{ &oldindex[3], 4 | FCEUSTATE_RLSB, "IDX3" },
	{ &oldindex[4], 4 | FCEUSTATE_RLSB, "IDX4" },
	{ &oldindex[5], 4 | FCEUSTATE_RLSB, "IDX5" },
	{ &oldindex[6], 4 | FCEUSTATE_RLSB, "IDX6" },
	{ &oldindex[7], 4 | FCEUSTATE_RLSB, "IDX7" },
	{ &vcount[0], 4 | FCEUSTATE_RLSB, "VCT0" },
	{ &vcount[1], 4 | FCEUSTATE_RLSB, "VCT1" },
	{ &vcount[2], 4 | FCEUSTATE_RLSB, "VCT2" },
	{ &vcount[3], 4 | FCEUSTATE_RLSB, "VCT3" },
	{ &vcount[4], 4 | FCEUSTATE_RLSB, "VCT4" },
	{ &vcount[5], 4 | FCEUSTATE_RLSB, "VCT5" },
	{ &vcount[6], 4 | FCEUSTATE_RLSB, "VCT6" },
	{ &vcount[7], 4 | FCEUSTATE_RLSB, "VCT7" },
	{ &CVBC, 4 | FCEUSTATE_RLSB, "BC00" },
	{ 0 }
};

<<<<<<< HEAD
#define TURN 15
#define CHANNELS (((IRAM[0x7F] >> 4) & 7) + 1)

/* Channels get their turns one after another, the last one first. */
static void NewTurns(void) {
	int x;
	for (x = 0; x < 8; x++)
		vcount[x] = (8 - x) * TURN;
}

/* From cycles to where they are written */
static int32_t NamcoPos(int32_t time) {
	if (FSettings.soundq >= 1)
		return time;
	return ((uint32_t)time << 16) / soundtsinc;
=======
/* 16:15 */
<<<<<<< HEAD
static void SyncHQ(int32_t ts) {
	CVBC = ts;
}

=======
static void SyncHQ(int32 ts) { CVBC = ts; }
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

/* Things to do:
	1        Read freq low
	2        Read freq mid
	3        Read freq high
	4        Read envelope
	...?
*/

<<<<<<< HEAD
static INLINE uint32_t FetchDuff(uint32_t P, uint32_t envelope) {
	uint32_t duff;
	duff = IRAM[((IRAM[0x46 + (P << 3)] + (PlayIndex[P] >> TOINDEX)) & 0xFF) >> 1];
=======
static INLINE uint32 FetchDuff(uint32 P, uint32 envelope) {
	uint32 duff = IRAM[((IRAM[0x46 + (P << 3)] + (PlayIndex[P] >> TOINDEX)) & 0xFF) >> 1];
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	if ((IRAM[0x46 + (P << 3)] + (PlayIndex[P] >> TOINDEX)) & 1)
		duff >>= 4;
	duff &= 0xF;
	duff = (duff * envelope) >> 16;
	return(duff);
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

static void NamcoAdd(int32_t pos, int32_t end, int32_t amp) {
	if (!amp || pos >= end)
		return;
	if (FSettings.soundq >= 1) {
		amp = GetExpOutput(SND_N163, amp);
		for (; pos < end; pos++)
			WaveHi[pos] += amp;
	} else {
		int32_t last = end >> 4;
		int32_t i = pos >> 4;

<<<<<<< HEAD
		amp = GetExpOutput(SND_N163, amp) / 16;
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
=======
	for (P = 7; P >= (7 - ((IRAM[0x7F] >> 4) & 7)); P--) {
		if ((IRAM[0x44 + (P << 3)] & 0xE0) && (IRAM[0x47 + (P << 3)] & 0xF)) {
<<<<<<< HEAD
			uint32_t freq;
			int32_t vco;
			uint32_t duff2, lengo, envelope;
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

static void SetPhase(uint8_t *reg, uint32_t phase) {
	reg[1] = phase;
	reg[3] = phase >> 8;
	reg[5] = phase >> 16;
}

<<<<<<< HEAD
static void NamcoChannel(int P, int32_t end) {
	uint8_t *reg = &IRAM[0x40 + (P << 3)];
	int32_t channels = CHANNELS;
	int32_t turn = channels * TURN;
	int32_t time = nmtime + vcount[P];
	int32_t pos = CVBC;
	int32_t volume = (reg[7] & 15) * level;
	uint32_t freq = reg[0] | (reg[2] << 8) | ((uint32_t)(reg[4] & 3) << 16);
	uint32_t size = (uint32_t)(256 - (reg[4] & 0xFC)) << 16;
	/* where it is in its wave, in 1/65536 of a sample */
	uint32_t phase = reg[1] | (reg[3] << 8) | ((uint32_t)reg[5] << 16);

	if (phase >= size)
		phase %= size;

	if (volume) {
		uint32_t steps = freq ? (0x10000 / freq) : 0;
		uint32_t rest = 0x10000 - steps * freq;

		for (;;) {
			uint32_t at = ((phase >> 16) + reg[6]) & 0xFF;
			uint32_t part = phase & 0xFFFF;
			uint32_t count;
			int32_t amp, now, to;

			if (at >= 0x80)		/* may be in these */
				SetPhase(reg, phase);
			/* Channels take turns at the output, which has only one of them at a
			 * time, so each is as loud as its share. Samples are to both sides
			 * of 8. In the units of the high quality. */
			amp = (((IRAM[at >> 1] >> ((at & 1) << 2)) & 15) - 8) * volume / channels;

			/* turns until the next sample */
			now = end;
			count = 0;
			if (freq) {
				count = (part < freq) ? (steps + (part < rest)) : ((0xFFFF - part) / freq + 1);
				if ((at >> 4) == (uint32_t)(8 + P) && (at & 2) && (at & 15) < 12)
					count = 1;	/* it's one of the phase, and changes with it */
				now = time + (int32_t)(count - 1) * turn;
=======
<<<<<<< HEAD
			duff2 = GetExpOutput(SND_N163, FetchDuff(P, envelope));
=======
			duff2 = FetchDuff(P, envelope);
=======
			int32 vco   = vcount[P];
			uint32 freq = FreqCache[P];
			uint32 envelope = EnvCache[P];
			uint32 lengo = LengthCache[P];
			uint32 duff2 = FetchDuff(P, envelope);
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 1837df34 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
			for (V = CVBC << 1; V < (int)SOUNDTS << 1; V++) {
				WaveHi[V >> 1] += duff2;
				if (!vco) {
					PlayIndex[P] += freq;
					while ((PlayIndex[P] >> TOINDEX) >= lengo) PlayIndex[P] -= lengo << TOINDEX;
					duff2 = GetExpOutput(SND_N163, FetchDuff(P, envelope));
					vco = cyclesuck;
				}
				vco--;
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
			}
			if (now >= end) {
				NamcoAdd(pos, NamcoPos(end), amp);
				break;
			}
			to = NamcoPos(now);
			NamcoAdd(pos, to, amp);
			pos = to;
			time = now + turn;
			phase += count * freq;
			if (phase >= size)
				phase -= size;
		}
	}

	if (time < end) {
		int32_t count = (end - time + turn - 1) / turn;

		phase = (phase + count * freq) % size;
		time += count * turn;
	}
	SetPhase(reg, phase);
	vcount[P] = time - end;
}

static void NamcoRun(void) {
	int32_t end = SOUNDTS;
	int P;

<<<<<<< HEAD
	if (!FSettings.SndRate || end <= nmtime)
		return;
	if (is210 || !(gorko & 0x40))
		for (P = 7; P >= 8 - CHANNELS; P--)
			NamcoChannel(P, end);
	nmtime = end;
	CVBC = NamcoPos(end);
}

/* Also when states are loaded, in low quality as well */
static void SyncHQ(int32_t pos) {
	CVBC = pos;
	nmtime = (FSettings.soundq >= 1) ? pos : (int32_t)((soundtsinc * (uint32_t)pos) >> 16);
}
=======
static void DoNamcoSound(int32_t *WaveBuf, int Count) {
	int P, V;
	for (P = 7; P >= 7 - ((IRAM[0x7F] >> 4) & 7); P--) {
		if ((IRAM[0x44 + (P << 3)] & 0xE0) && (IRAM[0x47 + (P << 3)] & 0xF)) {
<<<<<<< HEAD
			int32_t inc;
			uint32_t freq;
			int32_t vco;
			uint32_t duff, duff2, lengo, envelope;

			vco = vcount[P];
			freq = FreqCache[P];
			envelope = EnvCache[P];
			lengo = LengthCache[P];
=======
			int32 inc;
			uint32 duff, duff2;
			int32 vco = vcount[P];
			uint32 freq = FreqCache[P];
			uint32 envelope = EnvCache[P];
			uint32 lengo = LengthCache[P];
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

static void NamcoSound(int Count) {
	NamcoRun();
	SyncHQ(Count);
}

static void NamcoFillOn(void) {
	GameExpSound.Fill = NamcoSound;
	GameExpSound.HiFill = NamcoRun;
}

static void SoundRestore(int version) {
	int turns = 0, sound = 0;
	int x;

	for (x = 0; x < 8; x++) {
		uint8_t *reg = &IRAM[0x40 + (x << 3)];

		if (oldindex[x] != IN_IRAM) {
			/* Low quality counted samples and high quality 1/131072 of them. */
			SetPhase(reg, ((oldindex[x] < 256) ? oldindex[x] : ((oldindex[x] >> 17) & 0xFF)) << 16);
			oldindex[x] = IN_IRAM;
			turns = 1;
		}
		if (vcount[x] < 0 || vcount[x] > 8 * TURN)
			turns = 1;
		sound |= reg[7] & 15;
	}
	if (turns)
		NewTurns();
	x = CVBC;
	if (x < 0 || x > (FSettings.soundq >= 1 ? 0xFFFF : 15))
		x = 0;
	SyncHQ(x);
	if (sound && FSettings.SndRate)
		NamcoFillOn();
}

static void Mapper19_StateRestore(int version) {
	SyncPRG();
	SyncMirror();
	FixNTAR();
	FixCRR();
	SoundRestore(version);
}

static void M19SC(void) {
	if (FSettings.SndRate)
		Mapper19_ESI();
}

void Mapper19_ESI(void) {
	GameExpSound.RChange = M19SC;
	GameExpSound.HiSync = SyncHQ;
	memset(oldindex, 0xFF, sizeof(oldindex));
	NewTurns();
	nmtime = CVBC = 0;
}

void NSFN106_Init(void) {
	level = LEVEL_USUAL;
	gorko = 0;
	SetWriteHandler(0xf800, 0xffff, Mapper19_write);
	SetWriteHandler(0x4800, 0x4fff, Mapper19_write);
	SetReadHandler(0x4800, 0x4fff, Namco_Read4800);
	dopol = 0;
	memset(IRAM, 0, IRAM_SIZE);
	Mapper19_ESI();
	SoundRestore(0);
	GameStateRestore = SoundRestore;
	AddExState(IRAM, IRAM_SIZE, 0, "IRAM");
	AddExState(&dopol, 1, 0, "GORF");
	AddExState(N106_SStateRegs, ~0, 0, 0);
}

static int battery = 0;

static void N106_Power(void) {
<<<<<<< HEAD
=======
	int x;
=======
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	SetReadHandler(0x8000, 0xFFFF, CartBR);
	SetWriteHandler(0x8000, 0xffff, M210Write);

	if (WRAM) {
        SetReadHandler(0x6000, 0x7FFF, AWRAM);
	    SetWriteHandler(0x6000, 0x7FFF, BWRAM);
	    FCEU_CheatAddRAM(8, 0x6000, WRAM);
    }

<<<<<<< HEAD
	gorfus = 0xFF;
	gorko = dopol = IRQa = 0;
	IRQCount = 0;
	memset(PRG, 0, sizeof(PRG));
	memset(CHR, 0, sizeof(CHR));
	memset(CHRMap, 0, sizeof(CHRMap));
	SyncPRG();
	FixCRR();

	if (!battery) {
		FCEU_dwmemset(WRAM, 0, 8192);
		FCEU_dwmemset(IRAM, 0, 128);
	}
}

static int32_t NamcoIRQAhead(void) {
	return IRQa ? 0x7FFF - IRQCount : X6502_NEVER;
}

void Mapper19_Init(CartInfo *info) {
	/* These outlive a game, and may be its save. */
	memset(WRAM, 0, sizeof(WRAM));
	is210 = 0;
	level = (info->submapper == 2) ? 0 : (info->submapper == 3) ? 46 : (info->submapper == 5) ? 92 : LEVEL_USUAL;
	battery = info->battery;
	info->Power = N106_Power;

	MapIRQHook = NamcoIRQHook;
	X6502_SetMapIRQAhead(NamcoIRQHook, NamcoIRQAhead);
	GameStateRestore = Mapper19_StateRestore;
	GameExpSound.RChange = M19SC;

	if (FSettings.SndRate)
		Mapper19_ESI();

	AddExState(WRAM, 8192, 0, "WRAM");
	AddExState(IRAM, 128, 0, "IRAM");
	AddExState(N106_StateRegs, ~0, 0, 0);
	AddExState(N106_SStateRegs, ~0, 0, 0);

	if (info->battery) {
		info->SaveGame[0] = WRAM;
		info->SaveGameLen[0] = sizeof(WRAM);
	}
}

static void Mapper210_StateRestore(int version) {
	SyncPRG();
	SyncMirror();
	FixCRR();
	SoundRestore(version);
}

void Mapper210_Init(CartInfo *info) {
	memset(WRAM, 0, sizeof(WRAM));
	battery = info->battery;
	if (battery) {
		info->SaveGame[0] = WRAM;
		info->SaveGameLen[0] = WRAM_SIZE;
	}
	is210 = 1;
	level = LEVEL_USUAL;
	GameStateRestore = Mapper210_StateRestore;
	info->Power = N106_Power;
	GameExpSound.RChange = M19SC;
	if (FSettings.SndRate)
		Mapper19_ESI();
	AddExState(WRAM, 8192, 0, "WRAM");
	AddExState(N106_StateRegs, ~0, 0, 0);
	AddExState(IRAM, 128, 0, "IRAM");
	AddExState(N106_SStateRegs, ~0, 0, 0);
=======
	if (WRAM && !iNESCart.battery) {
		FCEU_MemoryRand(WRAM, sizeof(WRAM));
	}
}

static void StateRestore(int version) {
	Sync();
}

void Mapper210_Init(CartInfo *info) {
	GameStateRestore = StateRestore;
	info->Power = M210Power;
    AddExState(StateRegs, ~0, 0, NULL);

    WRAMSIZE = 8192;
    if (info->iNES2) {
        WRAMSIZE = info->PRGRamSize + info->PRGRamSaveSize;
    }

    if (WRAMSIZE) {
        WRAM = (uint8 *)FCEU_gmalloc(WRAMSIZE);
	    AddExState(WRAM, WRAMSIZE, 0, "WRAM");
        if (info->battery) {
            info->SaveGame[0] = WRAM;
            info->SaveGameLen[0] = WRAMSIZE;
        }
    }
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}
