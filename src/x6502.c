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

#include <string.h>

#include "fceu-types.h"
#include "x6502.h"
#include "sound.h"
<<<<<<< HEAD
#include "cart.h"
=======
#include "ppu.h"
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

<<<<<<< HEAD
X6502 X;
<<<<<<< HEAD
=======
<<<<<<< HEAD
uint8_t encryptOpcodes = 0;
uint8_t encryptOpcodesConfig = 0;
=======
<<<<<<< HEAD
uint8_t encryptOpcodes =0;
=======
uint8 encryptOpcodes =0;
=======
X6502 cpu;
<<<<<<< HEAD
>>>>>>> 61719fd (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> fa17363b (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> daa616bc (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 12df34bf (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

<<<<<<< HEAD
<<<<<<< HEAD
uint32_t timestamp;
/* X.count == x6502_count_base - timestamp * 48 and
 * X.tcount == timestamp - run_op_ts hold at all times, and
 * sound_timestamp is timestamp less the cycles run overclocked, so a
 * cycle only advances timestamp. X.count and X.tcount are filled in for
 * savestates only. */
uint32_t x6502_sound_lag;
uint32_t x6502_sound_ts_state;
int32_t x6502_count_base;
void FP_FASTAPASS(1) (*MapIRQHook)(int a);
<<<<<<< HEAD
static void FP_FASTAPASS(1) (*ahead_hook)(int a);
static int32_t (*hook_ahead)(void);

void X6502_SetMapIRQAhead(void FP_FASTAPASS(1) (*hook)(int a), int32_t (*ahead)(void)) {
	ahead_hook = hook;
	hook_ahead = ahead;
}

int X6502_HookIsWatching(void) {
	return MapIRQHook && MapIRQHook != ahead_hook;
}

int32_t X6502_ScanlinesAhead(int32_t dots, int32_t steps) {
	/* Not what a counter can hold, unless it comes from a bad savestate. */
	if (steps < 1 || steps > 0x100 || dots < 1 || dots > 341)
		return 1;
	return (dots + (steps - 1) * 341 + 2) / 3;
}
=======
=======
=======
=======
>>>>>>> 760535c (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
uint32 timestamp;
uint32 sound_timestamp;

void (*MapIRQHook)(int a);
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

<<<<<<< HEAD
<<<<<<< HEAD
<<<<<<< HEAD
<<<<<<< HEAD
=======
=======
>>>>>>> 90e5b756 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
>>>>>>> 6d17be95 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
<<<<<<< HEAD
#define _PC        X.PC
#define _A         X.A
#define _X         X.X
#define _Y         X.Y
#define _S         X.S
#define _P         X.P
#define _PI        X.mooPI
#define _DB        X.DB
>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
#define _IRQlow    X.IRQlow
#define _jammed    X.jammed
=======
#define CPU_PC     X.PC
#define CPU_A      X.A
#define CPU_X      X.X
#define CPU_Y      X.Y
#define CPU_S      X.S
#define CPU_P      X.P
#define CPU_PI     X.mooPI
#define CPU_DB        X.DB
#define CPU_count     X.count
#define CPU_tcount    X.tcount
#define CPU_IRQlow    X.IRQlow
#define CPU_jammed    X.jammed
>>>>>>> 93bc78d0 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
#define CPU_PC     cpu.PC
#define CPU_A      cpu.A
#define CPU_X      cpu.X
#define CPU_Y      cpu.Y
#define CPU_S      cpu.S
#define CPU_P      cpu.P
#define CPU_PI     cpu.mooPI
#define CPU_DB        cpu.DB
#define CPU_count     cpu.count
#define CPU_tcount    cpu.tcount
#define CPU_IRQlow    cpu.IRQlow
#define CPU_jammed    cpu.jammed
>>>>>>> 12df34bf (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

<<<<<<< HEAD
=======
#define ADDCYC_OC(x, oc) {							\
	int __x = x;									\
<<<<<<< HEAD
	timestamp += __x;								\
	if (oc) x6502_sound_lag += __x;					\
}
#define ADDCYC(x) ADDCYC_OC(x, overclocked)

>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
uint8_t encryptOpcodes = 0;
uint8_t encryptOpcodesConfig = 0;

/* OneBus opcode scrambling (submappers 10-14). */
static uint8_t DecryptOpcode(uint8_t b1) {
	switch (encryptOpcodes) {
	case 10:
		return (b1 & ~0x36) | ((b1 >> 1) & 0x12) | ((b1 << 1) & 0x24);
	case 11:
		if (encryptOpcodesConfig & 0x02)
			b1 = (b1 & ~0x30) | ((b1 >> 1) & 0x10) | ((b1 << 1) & 0x20);
		if (encryptOpcodesConfig & 0x40)
			b1 = (b1 & ~0xC6) | ((b1 >> 1) & 0x42) | ((b1 << 1) & 0x84);
		return b1;
	case 12:
		return (b1 & ~0xC6) | ((b1 >> 1) & 0x42) | ((b1 << 1) & 0x84);
	case 13:
		return (b1 & ~0x12) | ((b1 >> 3) & 0x02) | ((b1 << 3) & 0x10);
	case 14:
		return (b1 & ~0xC0) | ((b1 >> 1) & 0x40) | ((b1 << 1) & 0x80);
	case 15:
		return (b1 & ~0x60) | ((b1 >> 1) & 0x20) | ((b1 << 1) & 0x40);
	default:
		return b1;
	}
=======
	CPU_tcount += __x;									\
	CPU_count -= __x * 48;								\
=======
#define ADDCYC(x) {									\
	int __x = x;									\
	cpu.tcount += __x;									\
	cpu.count -= __x * 48;								\
>>>>>>> 75810bff (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	timestamp += __x;  \
	if (!overclocked) sound_timestamp +=  __x; \
>>>>>>> 93bc78d0 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}
=======
static INLINE DECLFR(RdMem);
static INLINE DECLFW(WrMem);
static INLINE DECLFW(WrRAM);
static INLINE DECLFR(RdRAM);
>>>>>>> 06eb2c73 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

<<<<<<< HEAD
<<<<<<< HEAD
<<<<<<< HEAD
/* Memory a 2 KiB page is read from or written to without its handlers, less
 * the page's address; NULL if they have to be called. The table of handlers
 * is only looked at when a page is first used after a change to it. PC is
 * let run past $FFFF, into a page that is always left to ReadHandler. */
#define PAGE_HANDLERS 0
#define PAGE_RAM      1
#define PAGE_CART     2
#define PAGE_CART_OB  3
#define PAGE_UNKNOWN  4
static uint8_t *rpage[33], *wpage[32];
static uint8_t rkind[32], wkind[32];
static uint8_t pages_changed;

static void MapReadPage(int p) {
	rpage[p] = 0;
	if (rkind[p] == PAGE_RAM)
		rpage[p] = RAM - (p << 11);
	else if (rkind[p] == PAGE_CART || (rkind[p] == PAGE_CART_OB && !CartPageUnmapped(p)))
		rpage[p] = Page[p];
=======
=======
>>>>>>> 3fd6ab29 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
<<<<<<< HEAD
static INLINE uint8_t RdMemNorm(uint32_t A) {
	return(_DB = ARead[A](A));
=======
static INLINE uint8 RdMemNorm(uint32 A) {
<<<<<<< HEAD
	CPU_DB = ARead[A](A);
	return(CPU_DB);
>>>>>>> 7ed31f52 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
<<<<<<< HEAD
>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
=======
=======
static INLINE uint8 RdMem(uint32 A) {
>>>>>>> de84193d ((X6502) Further cleanups)
	return ((cpu.openbus = ARead[A](A)));
>>>>>>> 3b128606 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 6d17be95 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

<<<<<<< HEAD
static void MapWritePage(int p) {
	wpage[p] = 0;
	if (wkind[p] == PAGE_RAM)
		wpage[p] = RAM - (p << 11);
	else if (wkind[p] == PAGE_CART && CartPageIsRAM(p))
		wpage[p] = Page[p];
=======
<<<<<<< HEAD
static INLINE void WrMemNorm(uint32_t A, uint8_t V) {
	BWrite[A](A, V);
>>>>>>> 3fd6ab29 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

<<<<<<< HEAD
static void LookUpReadPage(int p) {
	const readfunc *f = &ARead[p << 11];
	int x = 0;

	while (x < 0x800 && f[x] == f[0])
		x++;
	rkind[p] = PAGE_HANDLERS;
	if (x == 0x800) {
		if (f[0] == CartBR)
			rkind[p] = PAGE_CART;
		else if (f[0] == CartBROB)
			rkind[p] = PAGE_CART_OB;
		else if (FCEU_IsRAMRead(f[0], p))
			rkind[p] = PAGE_RAM;
	}
	MapReadPage(p);
=======
<<<<<<< HEAD
static INLINE uint8_t RdRAMFast(uint32_t A) {
=======
static INLINE uint8 RdRAMFast(uint32 A) {
<<<<<<< HEAD
<<<<<<< HEAD
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	return(_DB = RAM[A]);
<<<<<<< HEAD
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

static void LookUpWritePage(int p) {
	const writefunc *f = &BWrite[p << 11];
	int x = 0;

	while (x < 0x800 && f[x] == f[0])
		x++;
	wkind[p] = PAGE_HANDLERS;
	if (x == 0x800) {
		if (f[0] == CartBW)
			wkind[p] = PAGE_CART;
		else if (FCEU_IsRAMWrite(f[0], p))
			wkind[p] = PAGE_RAM;
	}
	MapWritePage(p);
}

void X6502_HandlersChanged(int32_t start, int32_t end) {
	int p;

	pages_changed = 1;
	for (p = start >> 11; p <= end >> 11; p++) {
		rkind[p] = wkind[p] = PAGE_UNKNOWN;
		rpage[p] = wpage[p] = 0;
	}
}

void X6502_PageChanged(int p) {
	pages_changed = 1;
	MapReadPage(p);
	MapWritePage(p);
=======
=======
	CPU_DB = RAM[A];
	return(CPU_DB);
>>>>>>> 7ed31f52 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
=======
static INLINE void WrMem(uint32 A, uint8 V) {
	BWrite[A](A, V);
}

static INLINE uint8 RdRAM(uint32 A) {
>>>>>>> de84193d ((X6502) Further cleanups)
	return ((cpu.openbus = RAM[A]));
>>>>>>> 3b128606 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

<<<<<<< HEAD
static INLINE void WrRAMFast(uint32_t A, uint8_t V) {
	RAM[A] = V;
<<<<<<< HEAD
	CPU_DB = V;
>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
	cpu.openbus = V;
>>>>>>> 6d17be95 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}
=======
static INLINE void WrRAM(uint32 A, uint8 V) { RAM[A] = V; }
>>>>>>> de84193d ((X6502) Further cleanups)

<<<<<<< HEAD
uint8_t FASTAPASS(1) X6502_DMR(uint32_t A) {
<<<<<<< HEAD
	timestamp++;
	if (overclocked)
		x6502_sound_lag++;
	return(X.DB = ARead[A](A));
}

void X6502_Wait(int32_t cycles) {
	timestamp += cycles;
	if (overclocked)
		x6502_sound_lag += cycles;
}

void FASTAPASS(2) X6502_DMW(uint32_t A, uint8_t V) {
	timestamp++;
	if (overclocked)
		x6502_sound_lag++;
=======
=======
uint8 X6502_DMR(uint32 A) {
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	ADDCYC(1);
	return(cpu.openbus = ARead[A](A));
}

<<<<<<< HEAD
void FASTAPASS(2) X6502_DMW(uint32_t A, uint8_t V) {
=======
void X6502_DMW(uint32 A, uint8 V) {
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	ADDCYC(1);
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	BWrite[A](A, V);
}

/* The CPU keeps its registers and clock in locals while it runs. Handlers
 * and hooks get the clock, the data bus, and the sound's cycles; the run
 * then goes on from what they left. */
static int32_t run_end;     /* timestamp the run ends at, or its next step is due */
static int32_t run_far;     /* ... up to which that and later ones can wait */
static int32_t run_event;   /* ... it has something to do before the next opcode */
static int32_t run_hook;    /* ... or after its cycles are added */
static int32_t run_limit;   /* the first of these two */
static int32_t run_due;     /* ... or after that, for more than the mapper's hook */
/* These are not among the locals, to leave the host's registers to those. */
static uint32_t run_op_ts;  /* timestamp at the last opcode fetch */
static uint32_t run_vectored; /* timestamp BRK or an IRQ last ended at */
static uint8_t run_db;      /* the data bus between opcodes */
int32_t x6502_op_cycles;    /* for the sound's hook: those of the opcode it is run for */
int32_t x6502_dma_cycles;   /* ... and those the CPU was halted for before it */
static uint8_t run_old_i;   /* the I flag polled is that from before the last opcode */
static uint32_t loop_pc, loop_regs, loop_nz, loop_ts; /* for LOOPED */
static uint8_t loop_p;
static uint32_t run_map_ts; /* timestamp MapIRQHook has had all cycles to */
static uint32_t run_sound;  /* timestamp FCEU_SoundCycles counts from */
static unsigned run_overclocked;
static int32_t (*run_step)(void);
static int32_t (*run_ahead)(void);

#define NEVER  X6502_NEVER
#define ALWAYS (-NEVER - 1)

/* A run is counted in 48ths of a cycle, of which a dot is 16, or 15 with
 * PAL. END_AT is the first timestamp that is not before a count of them. */
#define DOT_UNITS (PAL ? 15 : 16)
#define END_AT(units) ((units) > 0 ? ((units) - 1) / 48 + 1 : 0)

static void ExtendRun(int32_t cycles) {
	x6502_count_base = (int32_t)((uint32_t)x6502_count_base + (uint32_t)(cycles * DOT_UNITS));
	run_end = END_AT(x6502_count_base);
	run_overclocked = overclocked;
}

/* start is when the opcode started: steps due by then are ones that waited. */
static void LeaveRun(uint32_t now, uint8_t db, uint32_t start) {
	if (run_overclocked)
		x6502_sound_lag += now - timestamp;
	else
		FCEU_SoundCycles = (int32_t)(run_op_ts - run_sound);
	timestamp = now;
	X.DB = db;
	if (run_map_ts != run_op_ts) {
		if (MapIRQHook)
			MapIRQHook((int32_t)(run_op_ts - run_map_ts));
		run_map_ts = run_op_ts;
	}
	if (run_far != run_end)
		while ((int32_t)start >= run_end)
			ExtendRun(run_step());
}

static void EnterRun(void) {
	run_far = run_end;
	if (run_ahead) {
		int32_t cycles = run_ahead();
		if (cycles)
			run_far = END_AT(x6502_count_base + cycles * DOT_UNITS);
	}
	run_event = _IRQlow ? ALWAYS : run_far;
	run_sound = run_op_ts - (uint32_t)FCEU_SoundCycles;
	run_map_ts = run_op_ts;
	run_due = run_overclocked ? NEVER : (int32_t)(run_sound + (uint32_t)FCEU_SoundNext);
	if (encryptOpcodes || (MapIRQHook && run_overclocked))
		run_due = ALWAYS;
	run_hook = run_due;
	if (MapIRQHook) {
		if (MapIRQHook != ahead_hook)
			run_hook = ALWAYS;
		else {
			int32_t cycles = hook_ahead();
			if (cycles < 0x100000 && (int32_t)(run_op_ts + cycles) < run_due)
				run_hook = run_due = run_op_ts + cycles;
		}
	}
	run_limit = run_event < run_hook ? run_event : run_hook;
}

static NOINLINE uint8_t ReadHandler(uint32_t A, uint32_t now, uint8_t db, uint32_t start) {
	int p;
	uint8_t ret;

	A &= 0xFFFF;
	p = A >> 11;
	LeaveRun(now, db, start);
	if (rkind[p] == PAGE_UNKNOWN) {
		LookUpReadPage(p);
		if (rpage[p]) {
			EnterRun();
			return rpage[p][A];
		}
	}
	ret = ARead[A](A);
	EnterRun();
	return ret;
}

/* An opcode from where there's no memory. The CPU reads the byte after it as well,
 * if it needs one or not, which the PPU's registers notice. */
static NOINLINE uint8_t FetchHandler(uint32_t A, uint32_t now, uint8_t db) {
	uint8_t const opcode = ReadHandler(A, now, db, now);

	if ((A & 0xE000) == 0x2000 && ((opcode & 0x0D) == 0x08 || (opcode & 0x9F) == 0x00) && opcode != 0x20)
		ReadHandler(A + 1, timestamp, opcode, timestamp);
	return opcode;
}

static NOINLINE uint8_t WriteHandler(uint32_t A, uint8_t V, uint32_t now, uint8_t db, uint32_t start) {
	int p = A >> 11;

	if (wkind[p] == PAGE_UNKNOWN)
		LookUpWritePage(p);
	LeaveRun(now, db, start);
	BWrite[A](A, V);
	EnterRun();
	return X.DB;
}

/* The mapper's and the sound's share of an opcode's cycles; before is when
 * the opcode before it was fetched. */
static NOINLINE uint8_t RunHooks(uint32_t now, uint32_t before, uint8_t db, uint32_t start) {
	run_op_ts = before;
	LeaveRun(now, db, start);
	run_op_ts = run_map_ts = now;
	if (MapIRQHook)
		MapIRQHook((int32_t)(now - before));
	if (!run_overclocked) {
		FCEU_SoundCycles += (int32_t)(now - before);
		if (FCEU_SoundCycles >= FCEU_SoundNext) {
			int32_t cycles = FCEU_SoundCycles;
			FCEU_SoundCycles = 0;
			x6502_op_cycles = (int32_t)(now - start);
			x6502_dma_cycles = (int32_t)(start - before);
			FCEU_SoundCPUHook(cycles);
		}
	}
	EnterRun();
	return X.DB;
}

#define RdMem(A) (_DB = RdPage(A))
/* This is only worked out for a handler. */
#define OP_START (run_op_ts - CycTable[b1])
#define WrMem(A, V) {									\
	uint32_t WA = A;									\
	uint8_t WV = V;										\
	uint8_t *wp = wpage[WA >> 11];						\
	loop_pc = NO_LOOP;									\
	if (wp)												\
		wp[WA] = WV;									\
	else {												\
		_DB = WriteHandler(WA, WV, now, _DB, OP_START);	\
		now = timestamp;								\
	}													\
}
#define RdRAM(A) (_DB = ram[(uint16_t)(A)])
#define WrRAM(A, V) (loop_pc = NO_LOOP, ram[(uint16_t)(A)] = V)

/* Follows every jump backwards. If the last one went to the same place, with
 * the same registers, and since then nothing was written and no handler or
 * hook called, then the CPU is waiting for an interrupt: each lap is like
 * the last until something happens, so all of them that end before that are
 * taken at once. */
#define NO_LOOP 0xFFFFFFFFu
#define LOOPED() {										\
	uint32_t regs = _A | (_X << 8) | (_Y << 16) | ((uint32_t)_S << 24);	\
	if (_PC == loop_pc && regs == loop_regs && _P == loop_p && _NZ == loop_nz) {	\
		int32_t left = run_limit - 1 - (int32_t)now;	\
		uint32_t lap = now - loop_ts;					\
		if (left > 0 && run_limit != ALWAYS && (uint32_t)left >= lap) {	\
			lap *= (uint32_t)left / lap;				\
			now += lap;									\
			run_op_ts += lap;							\
		}												\
	} else {											\
		loop_pc = _PC;									\
		loop_regs = regs;								\
		loop_p = _P;									\
		loop_nz = _NZ;									\
	}													\
	loop_ts = now;										\
}
#define ADDCYC(x) now += (x)

#define PUSH(V) {									\
<<<<<<< HEAD
	uint8_t VTMP = V;								\
=======
<<<<<<< HEAD
	uint8_t VTMP = V;									\
>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	WrRAM(0x100 + _S, VTMP);						\
	_S--;											\
=======
	uint8 VTMP = V;									\
<<<<<<< HEAD
	WrRAM(0x100 + CPU_S, VTMP);						\
	CPU_S--;											\
>>>>>>> 7ed31f52 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
	WrRAM(0x100 + cpu.S, VTMP);						\
	cpu.S--;											\
>>>>>>> 3b128606 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}
=======
#define ADDCYC(x)                                                              \
	{                                                                          \
		int __x = x;                                                           \
		cpu.tcount += __x;                                                     \
		cpu.count -= __x * 48;                                                 \
		timestamp += __x;                                                      \
		if (!ppu.overclock.overclocked_state) {                                \
			sound_timestamp += __x;                                            \
		}                                                                      \
	}
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

#if 0
#define POP() RdRAM(0x100 + (++cpu.S))
#define PUSH(V) { uint8 VTMP = V; WrRAM(0x100 + (cpu.S--), VTMP); }
#else
static INLINE uint8 POP(void) {
	cpu.S++;
	return RdRAM(0x100 + cpu.S);
}

<<<<<<< HEAD
/* The Z and N flags are kept as the last result: Z is whether its low byte
 * is 0, and N is its bit 7 or 15. They are not in _P. */
#define X_ZN(zort)  _NZ = (zort)
#define X_ZNT(zort) _NZ = (zort)
#define Z_SET (!(_NZ & 0xFF))
#define N_SET (_NZ & 0x8080)
#define FULL_P() (uint8_t)(_P | (N_SET ? N_FLAG : 0) | (Z_SET ? Z_FLAG : 0))
#define SET_P(v) {									\
	uint8_t PTMP = v;								\
	_P = PTMP & ~(Z_FLAG | N_FLAG);					\
	_NZ = ((PTMP & N_FLAG) << 8) | (~PTMP & Z_FLAG);	\
}
=======
static INLINE void PUSH(uint8 V) {
	WrRAM(0x100 + cpu.S, V);
	cpu.S--;
}
#endif

<<<<<<< HEAD
static uint8_t ZNTable[256];
=======
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
/* Some of these operations will only make sense if you know what the flag constants are. */
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

<<<<<<< HEAD
<<<<<<< HEAD
/* The next poll for interrupts sees the I flag from before a change. */
#define POLL_OLD_I run_event = run_limit = ALWAYS

/* The byte at PC. page is where the opcode came from, if its operands are
 * there as well and need no handler. */
#define OPERAND() (page ? (_DB = page[_PC]) : RdMem(_PC))

/* The CPU looks for interrupts a cycle before the end of an opcode, or before the
 * third cycle of a branch if that is its last. So what comes during a longer one has
 * to be known by its end. It has no write, whichever opcode the sound is told. */
#define LATE_CYCLES() {								\
	if ((int32_t)now >= run_due) {					\
		RunHooks(now, run_op_ts, 0x10, now);		\
		now = timestamp;							\
		loop_pc = NO_LOOP;							\
	}												\
}
=======
#define X_ZN(zort)  CPU_P &= ~(Z_FLAG | N_FLAG); CPU_P |= ZNTable[zort]
#define X_ZNT(zort) CPU_P |= ZNTable[zort]
>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
#define X_ZN(zort)  cpu.P &= ~(Z_FLAG | N_FLAG); cpu.P |= ZNTable[zort]
#define X_ZNT(zort) cpu.P |= ZNTable[zort]
>>>>>>> 6d17be95 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

<<<<<<< HEAD
#define JR(cond) {									\
	if (cond)										\
	{												\
<<<<<<< HEAD
		uint32_t tmp;									\
		int32_t disp;									\
		disp = (int8_t)OPERAND();					\
		_PC++;										\
=======
		uint32 tmp;									\
		int32 disp;									\
<<<<<<< HEAD
		disp = (int8)RdMem(CPU_PC);					\
		CPU_PC++;										\
>>>>>>> 7ed31f52 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
		disp = (int8)RdMem(cpu.PC);					\
		cpu.PC++;										\
>>>>>>> 3b128606 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
		ADDCYC(1);									\
<<<<<<< HEAD
<<<<<<< HEAD
		tmp = _PC;									\
		_PC = (_PC + disp) & 0xFFFF;				\
		if ((tmp ^ _PC) & 0x100) {					\
			ADDCYC(1);								\
			LATE_CYCLES();							\
		}											\
		if (disp < 0)								\
			LOOPED();								\
	} else _PC++;									\
=======
		tmp = CPU_PC;									\
		CPU_PC += disp;								\
		if ((tmp ^ CPU_PC) & 0x100)					\
			ADDCYC(1);								\
	} else CPU_PC++;									\
>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
		tmp = cpu.PC;									\
		cpu.PC += disp;								\
		if ((tmp ^ cpu.PC) & 0x100)					\
			ADDCYC(1);								\
	} else cpu.PC++;									\
>>>>>>> 6d17be95 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}
=======
#define JR(cond)                                                               \
	{                                                                          \
		if ((cond) != 0) {                                                     \
			uint16 tmp;                                                        \
			uint8 disp = RdMem(cpu.PC);                                        \
			cpu.PC++;                                                          \
			ADDCYC(1);                                                         \
			tmp = cpu.PC;                                                      \
			cpu.PC += (int8)disp;                                              \
			if ((tmp ^ cpu.PC) & 0x100) {                                      \
				ADDCYC(1);                                                     \
			}                                                                  \
		} else {                                                               \
			cpu.PC++;                                                          \
		}                                                                      \
	}
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

#define LDA     cpu.A = x; X_ZN(cpu.A)
#define LDX     cpu.X = x; X_ZN(cpu.X)
#define LDY     cpu.Y = x; X_ZN(cpu.Y)

/* All of the freaky arithmetic operations. */
<<<<<<< HEAD
<<<<<<< HEAD
#define AND     _A &= x; X_ZN(_A)
#define BIT     _P = (_P & ~V_FLAG) | (x & V_FLAG); _NZ = ((x & N_FLAG) << 8) | (x & _A)
#define EOR     _A ^= x; X_ZN(_A)
#define ORA     _A |= x; X_ZN(_A)
=======
#define AND     CPU_A &= x; X_ZN(CPU_A)
#define BIT     CPU_P &= ~(Z_FLAG | V_FLAG | N_FLAG); CPU_P |= ZNTable[x & CPU_A] & Z_FLAG; CPU_P |= x & (V_FLAG | N_FLAG)
#define EOR     CPU_A ^= x; X_ZN(CPU_A)
#define ORA     CPU_A |= x; X_ZN(CPU_A)
>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
#define AND     cpu.A &= x; X_ZN(cpu.A)
#define BIT     cpu.P &= ~(Z_FLAG | V_FLAG | N_FLAG); cpu.P |= ZNTable[x & cpu.A] & Z_FLAG; cpu.P |= x & (V_FLAG | N_FLAG)
#define EOR     cpu.A ^= x; X_ZN(cpu.A)
#define ORA     cpu.A |= x; X_ZN(cpu.A)
>>>>>>> 6d17be95 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

<<<<<<< HEAD
#define ADC {										\
<<<<<<< HEAD
<<<<<<< HEAD
	uint32_t l = _A + x + (_P & 1);					\
	_P &= ~(C_FLAG | V_FLAG);						\
	_P |= ((((_A ^ x) & 0x80) ^ 0x80) & ((_A ^ l) & 0x80)) >> 1;  \
	_P |= (l >> 8) & C_FLAG;						\
	_A = l;											\
	X_ZNT(_A);										\
}

#define SBC {										\
	uint32_t l = _A - x - ((_P & 1) ^ 1);				\
	_P &= ~(C_FLAG | V_FLAG);						\
	_P |= ((_A ^ l) & (_A ^ x) & 0x80) >> 1;		\
	_P |= ((l >> 8) & C_FLAG) ^ C_FLAG;				\
	_A = l;											\
	X_ZNT(_A);										\
=======
	uint32 l = CPU_A + x + (CPU_P & 1);					\
	CPU_P &= ~(Z_FLAG | C_FLAG | N_FLAG | V_FLAG);		\
	CPU_P |= ((((CPU_A ^ x) & 0x80) ^ 0x80) & ((CPU_A ^ l) & 0x80)) >> 1;  \
	CPU_P |= (l >> 8) & C_FLAG;						\
	CPU_A = l;											\
	X_ZNT(CPU_A);										\
}

#define SBC {										\
	uint32 l = CPU_A - x - ((CPU_P & 1) ^ 1);				\
	CPU_P &= ~(Z_FLAG | C_FLAG | N_FLAG | V_FLAG);		\
	CPU_P |= ((CPU_A ^ l) & (CPU_A ^ x) & 0x80) >> 1;		\
	CPU_P |= ((l >> 8) & C_FLAG) ^ C_FLAG;				\
	CPU_A = l;											\
	X_ZNT(CPU_A);										\
>>>>>>> 7ed31f52 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
	uint32 l = cpu.A + x + (cpu.P & 1);					\
	cpu.P &= ~(Z_FLAG | C_FLAG | N_FLAG | V_FLAG);		\
	cpu.P |= ((((cpu.A ^ x) & 0x80) ^ 0x80) & ((cpu.A ^ l) & 0x80)) >> 1;  \
	cpu.P |= (l >> 8) & C_FLAG;						\
	cpu.A = l;											\
	X_ZNT(cpu.A);										\
}

#define SBC {										\
	uint32 l = cpu.A - x - ((cpu.P & 1) ^ 1);				\
	cpu.P &= ~(Z_FLAG | C_FLAG | N_FLAG | V_FLAG);		\
	cpu.P |= ((cpu.A ^ l) & (cpu.A ^ x) & 0x80) >> 1;		\
	cpu.P |= ((l >> 8) & C_FLAG) ^ C_FLAG;				\
	cpu.A = l;											\
	X_ZNT(cpu.A);										\
>>>>>>> 3b128606 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

#define CMPL(a1, a2) {								\
	uint32_t t = a1 - a2;								\
	X_ZN(t & 0xFF);									\
	cpu.P &= ~C_FLAG;									\
	cpu.P |= ((t >> 8) & C_FLAG) ^ C_FLAG;				\
}

/* Special undocumented operation.  Very similar to CMP. */
#define AXS {										\
<<<<<<< HEAD
<<<<<<< HEAD
	uint32_t t = (_A & _X) - x;						\
=======
	uint32 t = (CPU_A & CPU_X) - x;						\
>>>>>>> 7ed31f52 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
	uint32 t = (cpu.A & cpu.X) - x;						\
>>>>>>> 3b128606 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	X_ZN(t & 0xFF);									\
	cpu.P &= ~C_FLAG;									\
	cpu.P |= ((t >> 8) & C_FLAG) ^ C_FLAG;				\
	cpu.X = t;											\
}
=======
#define ADC                                                                    \
	{                                                                          \
		uint16 l = cpu.A + x + (cpu.P & 1);                                    \
		cpu.P &= ~(Z_FLAG | C_FLAG | N_FLAG | V_FLAG);                         \
		cpu.P |= ((((cpu.A ^ x) & 0x80) ^ 0x80) & ((cpu.A ^ l) & 0x80)) >> 1;  \
		cpu.P |= (l >> 8) & C_FLAG;                                            \
		cpu.A = (uint8)l;                                                             \
		X_ZNT(cpu.A);                                                          \
	}

#define SBC                                                                    \
	{                                                                          \
		uint16 l = cpu.A - x - ((cpu.P & 1) ^ 1);                              \
		cpu.P &= ~(Z_FLAG | C_FLAG | N_FLAG | V_FLAG);                         \
		cpu.P |= ((cpu.A ^ l) & (cpu.A ^ x) & 0x80) >> 1;                      \
		cpu.P |= ((l >> 8) & C_FLAG) ^ C_FLAG;                                 \
		cpu.A = (uint8)l;                                                      \
		X_ZNT(cpu.A);                                                          \
	}

#define CMPL(a1, a2)                                                           \
	{                                                                          \
		uint16 t = a1 - a2;                                                    \
		X_ZN(t & 0xFF);                                                        \
		cpu.P &= ~C_FLAG;                                                      \
		cpu.P |= ((t >> 8) & C_FLAG) ^ C_FLAG;                                 \
	}

/* Special undocumented operation.  Very similar to CMP. */
#define AXS                                                                    \
	{                                                                          \
		uint16 t = (cpu.A & cpu.X) - x;                                        \
		X_ZN(t & 0xFF);                                                        \
		cpu.P &= ~C_FLAG;                                                      \
		cpu.P |= ((t >> 8) & C_FLAG) ^ C_FLAG;                                 \
		cpu.X = (uint8)t;                                                      \
	}
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

#define CMP     CMPL(cpu.A, x)
#define CPX     CMPL(cpu.X, x)
#define CPY     CMPL(cpu.Y, x)

/* The following operations modify the byte being worked on. */
#define DEC     x--; X_ZN(x)
#define INC     x++; X_ZN(x)

<<<<<<< HEAD
<<<<<<< HEAD
#define ASL     _P &= ~C_FLAG; _P |= x >> 7; x <<= 1; X_ZN(x)
#define LSR     _P &= ~C_FLAG; _P |= x & 1; x >>= 1; X_ZNT(x)

/* For undocumented instructions, maybe for other things later... */
#define LSRA    _P &= ~C_FLAG; _P |= _A & 1; _A >>= 1; X_ZNT(_A)
=======
#define ASL     CPU_P &= ~C_FLAG; CPU_P |= x >> 7; x <<= 1; X_ZN(x)
#define LSR     CPU_P &= ~(C_FLAG | N_FLAG | Z_FLAG); CPU_P |= x & 1; x >>= 1; X_ZNT(x)

/* For undocumented instructions, maybe for other things later... */
#define LSRA    CPU_P &= ~(C_FLAG | N_FLAG | Z_FLAG); CPU_P |= CPU_A & 1; CPU_A >>= 1; X_ZNT(CPU_A)
>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
#define ASL     cpu.P &= ~C_FLAG; cpu.P |= x >> 7; x <<= 1; X_ZN(x)
#define LSR     cpu.P &= ~(C_FLAG | N_FLAG | Z_FLAG); cpu.P |= x & 1; x >>= 1; X_ZNT(x)

/* For undocumented instructions, maybe for other things later... */
#define LSRA    cpu.P &= ~(C_FLAG | N_FLAG | Z_FLAG); cpu.P |= cpu.A & 1; cpu.A >>= 1; X_ZNT(cpu.A)
>>>>>>> 6d17be95 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

<<<<<<< HEAD
#define ROL {										\
	uint8_t l = x >> 7;								\
	x <<= 1;										\
<<<<<<< HEAD
<<<<<<< HEAD
	x |= _P & C_FLAG;								\
	_P &= ~C_FLAG;				\
	_P |= l;										\
=======
	x |= CPU_P & C_FLAG;								\
	CPU_P &= ~(Z_FLAG | N_FLAG | C_FLAG);				\
	CPU_P |= l;										\
>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
	x |= cpu.P & C_FLAG;								\
	cpu.P &= ~(Z_FLAG | N_FLAG | C_FLAG);				\
	cpu.P |= l;										\
>>>>>>> 6d17be95 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	X_ZNT(x);										\
}

#define ROR {										\
	uint8_t l = x & 1;								\
	x >>= 1;										\
<<<<<<< HEAD
<<<<<<< HEAD
	x |= (_P & C_FLAG) << 7;						\
	_P &= ~C_FLAG;				\
	_P |= l;										\
=======
	x |= (CPU_P & C_FLAG) << 7;						\
	CPU_P &= ~(Z_FLAG | N_FLAG | C_FLAG);				\
	CPU_P |= l;										\
>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
	x |= (cpu.P & C_FLAG) << 7;						\
	cpu.P &= ~(Z_FLAG | N_FLAG | C_FLAG);				\
	cpu.P |= l;										\
>>>>>>> 6d17be95 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	X_ZNT(x);										\
}
=======
#define ROL                                                                    \
	{                                                                          \
		uint8 l = x >> 7;                                                      \
		x <<= 1;                                                               \
		x |= cpu.P & C_FLAG;                                                   \
		cpu.P &= ~(Z_FLAG | N_FLAG | C_FLAG);                                  \
		cpu.P |= l;                                                            \
		X_ZNT(x);                                                              \
	}

#define ROR                                                                    \
	{                                                                          \
		uint8 l = x & 1;                                                       \
		x >>= 1;                                                               \
		x |= (cpu.P & C_FLAG) << 7;                                            \
		cpu.P &= ~(Z_FLAG | N_FLAG | C_FLAG);                                  \
		cpu.P |= l;                                                            \
		X_ZNT(x);                                                              \
	}
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

/* Icky icky thing for some undocumented instructions.  Can easily be
 * broken if names of local variables are changed.
 */

#ifdef MSB_FIRST
#define READ_LE16(p) (uint32_t)((p)[0] | ((p)[1] << 8))
#else
static INLINE uint32_t READ_LE16(const uint8_t *p) {
	uint16_t v;
	memcpy(&v, p, 2);
	return v;
}
#endif

/* Absolute */
<<<<<<< HEAD
#define GetAB(target) {								\
<<<<<<< HEAD
<<<<<<< HEAD
	if (page) {										\
		target = READ_LE16(page + _PC);				\
		_DB = target >> 8;							\
	} else {										\
		target = RdMem(_PC);						\
		target |= RdMem(_PC + 1) << 8;				\
	}												\
	_PC += 2;										\
=======
	target = RdMem(CPU_PC);							\
	CPU_PC++;											\
	target |= RdMem(CPU_PC) << 8;						\
	CPU_PC++;											\
>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
	target = RdMem(cpu.PC);							\
	cpu.PC++;											\
	target |= RdMem(cpu.PC) << 8;						\
	cpu.PC++;											\
>>>>>>> 6d17be95 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}
=======
#define GetAB(target)                                                          \
	{                                                                          \
		target = RdMem(cpu.PC);                                                \
		cpu.PC++;                                                              \
		target |= RdMem(cpu.PC) << 8;                                          \
		cpu.PC++;                                                              \
	}
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

/* Absolute Indexed(for reads) */
<<<<<<< HEAD
#define GetABIRD(target, i) {						\
	uint32_t tmp;										\
	GetAB(tmp);										\
	target = tmp;									\
	target += i;									\
	if ((target ^ tmp) & 0x100) {					\
		target &= 0xFFFF;							\
		RdMem((target - 0x100) & 0xFFFF);			\
		ADDCYC(1);									\
	}												\
}

/* Absolute Indexed(for writes and rmws) */
#define GetABIWR(target, i) {						\
	uint32_t rt;										\
	GetAB(rt);										\
	target = rt;									\
	target += i;									\
	target &= 0xFFFF;								\
	RdMem((target & 0x00FF) | (rt & 0xFF00));		\
}
=======
#define GetABIRD(target, i)                                                    \
	{                                                                          \
		uint16 tmp;                                                            \
		GetAB(tmp);                                                            \
		target = tmp;                                                          \
		target += i;                                                           \
		if ((target ^ tmp) & 0x100) {                                          \
			RdMem(target ^ 0x100);                                             \
			ADDCYC(1);                                                         \
		}                                                                      \
	}

/* Absolute Indexed(for writes and rmws) */
#define GetABIWR(target, i)                                                    \
	{                                                                          \
		uint16 rt;                                                             \
		GetAB(rt);                                                             \
		target = rt;                                                           \
		target += i;                                                           \
		RdMem((target & 0x00FF) | (rt & 0xFF00));                              \
	}
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

/* Zero Page */
<<<<<<< HEAD
#define GetZP(target) {								\
<<<<<<< HEAD
<<<<<<< HEAD
	target = OPERAND();							\
	_PC++;											\
=======
	target = RdMem(CPU_PC);							\
	CPU_PC++;											\
>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
	target = RdMem(cpu.PC);							\
	cpu.PC++;											\
>>>>>>> 6d17be95 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

/* Zero Page Indexed */
#define GetZPI(target, i) {							\
<<<<<<< HEAD
<<<<<<< HEAD
	target = i + OPERAND();						\
	_PC++;											\
=======
	target = i + RdMem(CPU_PC);						\
	CPU_PC++;											\
>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
	target = i + RdMem(cpu.PC);						\
	cpu.PC++;											\
>>>>>>> 6d17be95 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}
=======
#define GetZP(target)                                                          \
	{                                                                          \
		target = RdMem(cpu.PC);                                                \
		cpu.PC++;                                                              \
	}

/* Zero Page Indexed */
#define GetZPI(target, i)                                                      \
	{                                                                          \
		target = i + RdMem(cpu.PC);                                            \
		cpu.PC++;                                                              \
	}
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

/* Indexed Indirect */
<<<<<<< HEAD
#define GetIX(target) {								\
<<<<<<< HEAD
	uint8_t tmp;										\
	tmp = OPERAND();								\
	_PC++;											\
	tmp += _X;										\
=======
	uint8 tmp;										\
<<<<<<< HEAD
	tmp = RdMem(CPU_PC);								\
	CPU_PC++;											\
	tmp += CPU_X;										\
>>>>>>> 7ed31f52 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
	tmp = RdMem(cpu.PC);								\
	cpu.PC++;											\
	tmp += cpu.X;										\
>>>>>>> 3b128606 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	target = RdRAM(tmp);							\
	tmp++;											\
	target |= RdRAM(tmp) << 8;						\
}

/* Indirect Indexed(for reads) */
#define GetIYRD(target) {							\
<<<<<<< HEAD
	uint32_t rt;										\
	uint8_t tmp;										\
	tmp = OPERAND();								\
	_PC++;											\
=======
	uint32 rt;										\
	uint8 tmp;										\
<<<<<<< HEAD
	tmp = RdMem(CPU_PC);								\
	CPU_PC++;											\
>>>>>>> 7ed31f52 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
	tmp = RdMem(cpu.PC);								\
	cpu.PC++;											\
>>>>>>> 3b128606 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	rt = RdRAM(tmp);								\
	tmp++;											\
	rt |= RdRAM(tmp) << 8;							\
	target = rt;									\
	target += cpu.Y;									\
	if ((target ^ rt) & 0x100) {					\
		target &= 0xFFFF;							\
		RdMem((target - 0x100) & 0xFFFF);			\
		ADDCYC(1);									\
	}												\
}

/* Indirect Indexed(for writes and rmws) */
#define GetIYWR(target) {							\
<<<<<<< HEAD
	uint32_t rt;										\
	uint8_t tmp;										\
	tmp = OPERAND();								\
	_PC++;											\
=======
	uint32 rt;										\
	uint8 tmp;										\
<<<<<<< HEAD
	tmp = RdMem(CPU_PC);								\
	CPU_PC++;											\
>>>>>>> 7ed31f52 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
	tmp = RdMem(cpu.PC);								\
	cpu.PC++;											\
>>>>>>> 3b128606 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	rt = RdRAM(tmp);								\
	tmp++;											\
	rt |= RdRAM(tmp) << 8;							\
	target = rt;									\
	target += cpu.Y;									\
	target &= 0xFFFF;								\
	RdMem((target & 0x00FF) | (rt & 0xFF00));		\
}
=======
#define GetIX(target)                                                          \
	{                                                                          \
		uint8 tmp = RdMem(cpu.PC);                                             \
		cpu.PC++;                                                              \
		tmp += cpu.X;                                                          \
		target = RdRAM(tmp);                                                   \
		tmp++;                                                                 \
		target |= RdRAM(tmp) << 8;                                             \
	}

/* Indirect Indexed(for reads) */
#define GetIYRD(target)                                                        \
	{                                                                          \
		uint16 rt;                                                             \
		uint8 tmp = RdMem(cpu.PC);                                             \
		cpu.PC++;                                                              \
		rt = RdRAM(tmp);                                                       \
		tmp++;                                                                 \
		rt |= RdRAM(tmp) << 8;                                                 \
		target = rt;                                                           \
		target += cpu.Y;                                                       \
		if ((target ^ rt) & 0x100) {                                           \
			RdMem(target ^ 0x100);                                             \
			ADDCYC(1);                                                         \
		}                                                                      \
	}

/* Indirect Indexed(for writes and rmws) */
#define GetIYWR(target)                                                        \
	{                                                                          \
		uint16 rt;                                                             \
		uint8 tmp = RdMem(cpu.PC);                                             \
		cpu.PC++;                                                              \
		rt = RdRAM(tmp);                                                       \
		tmp++;                                                                 \
		rt |= RdRAM(tmp) << 8;                                                 \
		target = rt;                                                           \
		target += cpu.Y;                                                       \
		RdMem((target & 0x00FF) | (rt & 0xFF00));                              \
	}
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

/* Now come the macros to wrap up all of the above stuff addressing mode functions
and operation macros.  Note that operation macros will always operate(redundant
redundant) on the variable "x".
*/

<<<<<<< HEAD
<<<<<<< HEAD
<<<<<<< HEAD
#define RMW_A(op)       { uint8_t x = _A; op; _A = x; break; }	/* Meh... */
#define RMW_AB(op)      { uint32_t A; uint8_t x; GetAB(A); x = RdMem(A); WrMem(A, x); op; WrMem(A, x); break; }
#define RMW_ABI(reg, op) { uint32_t A; uint8_t x; GetABIWR(A, reg); x = RdMem(A); WrMem(A, x); op; WrMem(A, x); break; }
#define RMW_ABX(op)     RMW_ABI(_X, op)
#define RMW_ABY(op)     RMW_ABI(_Y, op)
#define RMW_IX(op)      { uint32_t A; uint8_t x; GetIX(A); x = RdMem(A); WrMem(A, x); op; WrMem(A, x); break; }
#define RMW_IY(op)      { uint32_t A; uint8_t x; GetIYWR(A); x = RdMem(A); WrMem(A, x); op; WrMem(A, x); break; }
#define RMW_ZP(op)      { uint8_t A; uint8_t x; GetZP(A); x = RdRAM(A); op; WrRAM(A, x); break; }
#define RMW_ZPX(op)     { uint8_t A; uint8_t x; GetZPI(A, _X); x = RdRAM(A); op; WrRAM(A, x); break; }

#define LD_IM(op)       { uint8_t x; x = OPERAND(); _PC++; op; break; }
#define LD_ZP(op)       { uint8_t A; uint8_t x; GetZP(A); x = RdRAM(A); op; break; }
#define LD_ZPX(op)      { uint8_t A; uint8_t x; GetZPI(A, _X); x = RdRAM(A); op; break; }
#define LD_ZPY(op)      { uint8_t A; uint8_t x; GetZPI(A, _Y); x = RdRAM(A); op; break; }
#define LD_AB(op)       { uint32_t A; uint8_t x; GetAB(A); x = RdMem(A); op; break; }
#define LD_ABI(reg, op) { uint32_t A; uint8_t x; GetABIRD(A, reg); x = RdMem(A); op; break; }
#define LD_ABX(op)      LD_ABI(_X, op)
#define LD_ABY(op)      LD_ABI(_Y, op)
#define LD_IX(op)       { uint32_t A; uint8_t x; GetIX(A); x = RdMem(A); op; break; }
#define LD_IY(op)       { uint32_t A; uint8_t x; GetIYRD(A); x = RdMem(A); op; break; }

#define ST_ZP(r)        { uint8_t A; GetZP(A); WrRAM(A, r); break; }
#define ST_ZPX(r)       { uint8_t A; GetZPI(A, _X); WrRAM(A, r); break; }
#define ST_ZPY(r)       { uint8_t A; GetZPI(A, _Y); WrRAM(A, r); break; }
#define ST_AB(r)        { uint32_t A; GetAB(A); WrMem(A, r); break; }
#define ST_ABI(reg, r)  { uint32_t A; GetABIWR(A, reg); WrMem(A, r); break; }
#define ST_ABX(r)       ST_ABI(_X, r)
#define ST_ABY(r)       ST_ABI(_Y, r)
/* Only the bits are stored that one more than the high byte of the address before
 * the index has. If the index carries into that byte, it becomes what is stored. */
#define ST_HIGH(reg, r) {							\
	uint32_t A, base;								\
	uint8_t x;										\
	GetABIWR(A, reg);								\
	base = (A - (reg)) & 0xFFFF;					\
	x = (r) & ((base >> 8) + 1);					\
	if ((A ^ base) & 0x100)							\
		A = (uint32_t)x << 8 | (A & 0xFF);			\
	WrMem(A, x);									\
	break;											\
}
#define ST_IX(r)        { uint32_t A; GetIX(A); WrMem(A, r); break; }
#define ST_IY(r)        { uint32_t A; GetIYWR(A); WrMem(A, r); break; }
=======
#define RMWCPU_A(op)       { uint8 x = CPU_A; op; CPU_A = x; break; }	/* Meh... */
=======
#define RMWCPU_A(op)       { uint8 x = cpu.A; op; cpu.A = x; break; }	/* Meh... */
>>>>>>> 3b128606 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
#define RMWCPU_AB(op)      { uint32 A; uint8 x; GetAB(A); x = RdMem(A); WrMem(A, x); op; WrMem(A, x); break; }
#define RMWCPU_ABI(reg, op) { uint32 A; uint8 x; GetABIWR(A, reg); x = RdMem(A); WrMem(A, x); op; WrMem(A, x); break; }
#define RMWCPU_ABX(op)     RMWCPU_ABI(cpu.X, op)
#define RMWCPU_ABY(op)     RMWCPU_ABI(cpu.Y, op)
#define RMW_IX(op)      { uint32 A; uint8 x; GetIX(A); x = RdMem(A); WrMem(A, x); op; WrMem(A, x); break; }
#define RMW_IY(op)      { uint32 A; uint8 x; GetIYWR(A); x = RdMem(A); WrMem(A, x); op; WrMem(A, x); break; }
=======
#define RMW_A(op)       { uint8 x = cpu.A; op; cpu.A = x; break; }	/* Meh... */
#define RMW_AB(op)      { uint16 A; uint8 x; GetAB(A); x = RdMem(A); WrMem(A, x); op; WrMem(A, x); break; }
#define RMW_ABI(reg, op) { uint16 A; uint8 x; GetABIWR(A, reg); x = RdMem(A); WrMem(A, x); op; WrMem(A, x); break; }
#define RMW_ABX(op)     RMW_ABI(cpu.X, op)
#define RMW_ABY(op)     RMW_ABI(cpu.Y, op)
#define RMW_IX(op)      { uint16 A; uint8 x; GetIX(A); x = RdMem(A); WrMem(A, x); op; WrMem(A, x); break; }
#define RMW_IY(op)      { uint16 A; uint8 x; GetIYWR(A); x = RdMem(A); WrMem(A, x); op; WrMem(A, x); break; }
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
#define RMW_ZP(op)      { uint8 A; uint8 x; GetZP(A); x = RdRAM(A); op; WrRAM(A, x); break; }
#define RMW_ZPX(op)     { uint8 A; uint8 x; GetZPI(A, cpu.X); x = RdRAM(A); op; WrRAM(A, x); break; }

#define LD_IM(op)       { uint8 x; x = RdMem(cpu.PC); cpu.PC++; op; break; }
#define LD_ZP(op)       { uint8 A; uint8 x; GetZP(A); x = RdRAM(A); op; break; }
#define LD_ZPX(op)      { uint8 A; uint8 x; GetZPI(A, cpu.X); x = RdRAM(A); op; break; }
#define LD_ZPY(op)      { uint8 A; uint8 x; GetZPI(A, cpu.Y); x = RdRAM(A); op; break; }
#define LD_AB(op)       { uint16 A; uint8 x; FCEU_UNUSED(x); GetAB(A); x = RdMem(A); op; break; }
#define LD_ABI(reg, op) { uint16 A; uint8 x; FCEU_UNUSED(x); GetABIRD(A, reg); x = RdMem(A); op; break; }
#define LD_ABX(op)      LD_ABI(cpu.X, op)
#define LD_ABY(op)      LD_ABI(cpu.Y, op)
#define LD_IX(op)       { uint16 A; uint8 x; GetIX(A); x = RdMem(A); op; break; }
#define LD_IY(op)       { uint16 A; uint8 x; GetIYRD(A); x = RdMem(A); op; break; }

#define ST_ZP(r)        { uint8 A; GetZP(A); WrRAM(A, r); break; }
#define ST_ZPX(r)       { uint8 A; GetZPI(A, cpu.X); WrRAM(A, r); break; }
#define ST_ZPY(r)       { uint8 A; GetZPI(A, cpu.Y); WrRAM(A, r); break; }
<<<<<<< HEAD
#define STCPU_AB(r)        { uint32 A; GetAB(A); WrMem(A, r); break; }
#define STCPU_ABI(reg, r)  { uint32 A; GetABIWR(A, reg); WrMem(A, r); break; }
#define STCPU_ABX(r)       STCPU_ABI(cpu.X, r)
#define STCPU_ABY(r)       STCPU_ABI(cpu.Y, r)
#define ST_IX(r)        { uint32 A; GetIX(A); WrMem(A, r); break; }
#define ST_IY(r)        { uint32 A; GetIYWR(A); WrMem(A, r); break; }
>>>>>>> 7ed31f52 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

static const uint8_t CycTable[256] =
{
=======
#define ST_AB(r)        { uint16 A; GetAB(A); WrMem(A, r); break; }
#define ST_ABI(reg, r)  { uint16 A; GetABIWR(A, reg); WrMem(A, r); break; }
#define ST_ABX(r)       ST_ABI(cpu.X, r)
#define ST_ABY(r)       ST_ABI(cpu.Y, r)
#define ST_IX(r)        { uint16 A; GetIX(A); WrMem(A, r); break; }
#define ST_IY(r)        { uint16 A; GetIYWR(A); WrMem(A, r); break; }

static const uint8 ZNTable[256] = {
/*0x00*/ Z_FLAG,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,
/*0x10*/      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,
/*0x20*/      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,
/*0x30*/      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,
/*0x40*/      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,
/*0x50*/      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,
/*0x60*/      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,
/*0x70*/      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,      0,
/*0x80*/ N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG,
/*0x90*/ N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG,
/*0xA0*/ N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG,
/*0xB0*/ N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG,
/*0xC0*/ N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG,
/*0xD0*/ N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG,
/*0xE0*/ N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG,
/*0xF0*/ N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG, N_FLAG
};

static const uint8 CycTable[256] = {
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
/*0x00*/ 7, 6, 2, 8, 3, 3, 5, 5, 3, 2, 2, 2, 4, 4, 6, 6,
/*0x10*/ 2, 5, 2, 8, 4, 4, 6, 6, 2, 4, 2, 7, 4, 4, 7, 7,
/*0x20*/ 6, 6, 2, 8, 3, 3, 5, 5, 4, 2, 2, 2, 4, 4, 6, 6,
/*0x30*/ 2, 5, 2, 8, 4, 4, 6, 6, 2, 4, 2, 7, 4, 4, 7, 7,
/*0x40*/ 6, 6, 2, 8, 3, 3, 5, 5, 3, 2, 2, 2, 3, 4, 6, 6,
/*0x50*/ 2, 5, 2, 8, 4, 4, 6, 6, 2, 4, 2, 7, 4, 4, 7, 7,
/*0x60*/ 6, 6, 2, 8, 3, 3, 5, 5, 4, 2, 2, 2, 5, 4, 6, 6,
/*0x70*/ 2, 5, 2, 8, 4, 4, 6, 6, 2, 4, 2, 7, 4, 4, 7, 7,
/*0x80*/ 2, 6, 2, 6, 3, 3, 3, 3, 2, 2, 2, 2, 4, 4, 4, 4,
/*0x90*/ 2, 6, 2, 6, 4, 4, 4, 4, 2, 5, 2, 5, 5, 5, 5, 5,
/*0xA0*/ 2, 6, 2, 6, 3, 3, 3, 3, 2, 2, 2, 2, 4, 4, 4, 4,
/*0xB0*/ 2, 5, 2, 5, 4, 4, 4, 4, 2, 4, 2, 4, 4, 4, 4, 4,
/*0xC0*/ 2, 6, 2, 8, 3, 3, 5, 5, 2, 2, 2, 2, 4, 4, 6, 6,
/*0xD0*/ 2, 5, 2, 8, 4, 4, 6, 6, 2, 4, 2, 7, 4, 4, 7, 7,
/*0xE0*/ 2, 6, 2, 8, 3, 3, 5, 5, 2, 2, 2, 2, 4, 4, 6, 6,
/*0xF0*/ 2, 5, 2, 8, 4, 4, 6, 6, 2, 4, 2, 7, 4, 4, 7, 7
};

static INLINE DECLFR(RdMem) {
	cpu.openbus = ARead[A](A);
	return (cpu.openbus);
}

static INLINE DECLFW(WrMem) {
	BWrite[A](A, V);
	cpu.openbus = V;
}

static INLINE DECLFR(RdRAM) {
	cpu.openbus = RAM[A];
	return (cpu.openbus);
}

static INLINE DECLFW(WrRAM) {
	RAM[A] = V;
	cpu.openbus = V;
}

DECLFR(X6502_DMR) {
	ADDCYC(1);
	return(cpu.openbus = ARead[A](A));
}

DECLFW(X6502_DMW) {
	ADDCYC(1);
	BWrite[A](A, V);
}

void X6502_IRQBegin(int w) {
	cpu.IRQlow |= w;
}

void X6502_IRQEnd(int w) {
	cpu.IRQlow &= ~w;
}

/* The NMI comes when the run ends. If BRK or an IRQ took the last seven cycles of
 * it, one that came in the first five has its vector read in place of the other.
 * One that came later waits for an opcode, as those cycles don't end with a look
 * for interrupts. */
void TriggerNMI(void) {
<<<<<<< HEAD
<<<<<<< HEAD
	if (run_vectored != timestamp)
		_IRQlow |= FCEU_IQNMI;
	else if ((int32_t)timestamp - run_end < 2)
		_IRQlow |= FCEU_IQNMI2;
	else {
		X.PC  = ARead[0xFFFA](0xFFFA);
		X.PC |= ARead[0xFFFB](0xFFFB) << 8;
	}
=======
	CPU_IRQlow |= FCEU_IQNMI;
>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
	cpu.IRQlow |= FCEU_IQNMI;
>>>>>>> 6d17be95 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

void TriggerNMI2(void) {
	cpu.IRQlow |= FCEU_IQNMI2;
}

void X6502_Reset(void) {
	cpu.IRQlow = FCEU_IQRESET;
}

void X6502_Init(void) {
<<<<<<< HEAD
<<<<<<< HEAD
	memset((void*)&X, 0, sizeof(X));
	X6502_HandlersChanged(0, 0xFFFF);
=======
	int x;

	memset((void*)&cpu, 0, sizeof(cpu));
	for (x = 0; x < 256; x++)
		if (!x)
			ZNTable[x] = Z_FLAG;
		else if (x & 0x80)
			ZNTable[x] = N_FLAG;
		else
			ZNTable[x] = 0;
>>>>>>> 90e5b756 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
	memset((void*)&cpu, 0, sizeof(cpu));
	#ifdef FCEUDEF_DEBUGGER
	X6502_Debug(0, 0, 0);
	#endif
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

void X6502_Power(void) {
<<<<<<< HEAD
<<<<<<< HEAD
	X.count = X.tcount = _IRQlow = X.PC = X.A = X.X = X.Y = X.P = X.mooPI = X.DB = _jammed = 0;
	X.S = 0;	/* the reset takes 3 off */
	timestamp = 0;
	x6502_sound_lag = 0;
	x6502_count_base = 0;
	run_op_ts = 0;
=======
=======
>>>>>>> 6d17be95 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
<<<<<<< HEAD
	X.count = X.tcount = _IRQlow = _PC = _A = _X = _Y = _P = _PI = _DB = _jammed = 0;
	_S = 0xFD;
	timestamp = 0;
	x6502_sound_lag = 0;
	x6502_count_base = 0;
	x6502_hook_ts = 0;
=======
	CPU_count = CPU_tcount = CPU_IRQlow = CPU_PC = CPU_A = CPU_X = CPU_Y = CPU_P = CPU_PI = CPU_DB = CPU_jammed = 0;
	CPU_S = 0xFD;
=======
	cpu.count = cpu.tcount = cpu.IRQlow = cpu.PC = cpu.A = cpu.X = cpu.Y = cpu.P = cpu.mooPI = cpu.openbus = cpu.jammed = 0;
<<<<<<< HEAD
	cpu.S     = 0xFD;
>>>>>>> 75810bff (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
	cpu.P = 0x34;
>>>>>>> 06eb2c73 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	timestamp = sound_timestamp = 0;
>>>>>>> 93bc78d0 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	X6502_Reset();
}

<<<<<<< HEAD
<<<<<<< HEAD
int32_t X6502_OpCycles(void) {
	return (int32_t)(timestamp - run_op_ts);
}

=======
<<<<<<< HEAD
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
<<<<<<< HEAD
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
void X6502_Rebase(void) {
	x6502_count_base = (int32_t)((uint32_t)x6502_count_base - timestamp * 48);
	run_op_ts -= timestamp;
	run_vectored -= timestamp;
	timestamp = 0;
	x6502_sound_lag = 0;
}

void X6502_SaveState(void) {
	X.count = (int32_t)((uint32_t)x6502_count_base - timestamp * 48);
	X.tcount = (int32_t)(timestamp - run_op_ts);
	x6502_sound_ts_state = sound_timestamp;
}

void X6502_LoadState(void) {
	/* A frame ends at most a few long instructions late. Further off, the
	 * next one would run past what the sound buffers hold. */
	if (X.count < -48 * 2048 || X.count > 48 * 2048)
		X.count = 0;
	if (X.tcount < 0 || X.tcount > 2048)
		X.tcount = 0;
	x6502_count_base = (int32_t)(timestamp * 48 + (uint32_t)X.count);
	run_op_ts = timestamp - (uint32_t)X.tcount;
	run_vectored = timestamp - 1;
	x6502_sound_lag = timestamp - x6502_sound_ts_state;
}

<<<<<<< HEAD
#define _PC pc
#define _A  a
#define _X  x_
#define _Y  y
#define _S  sp
#define _P  p
#define _PI run_old_i
#define _NZ nz
#define _DB db

/* now is reloaded either way: a handler can take cycles for DMA. */
#define RdPage(A) (rpage[(uint32_t)(A) >> 11] ? rpage[(uint32_t)(A) >> 11][A] : \
		(slow = ReadHandler(A, now, _DB, OP_START), now = timestamp, loop_pc = NO_LOOP, slow))
/* Between opcodes. No step waits when an interrupt is taken. */
#define RdMemAt(start, A) (_DB = rpage[(uint32_t)(A) >> 11] ? rpage[(uint32_t)(A) >> 11][A] : \
		(slow = ReadHandler(A, now, _DB, start), now = timestamp, loop_pc = NO_LOOP, slow))

void X6502_Run(int32_t cycles) {
	X6502_RunSteps(cycles, 0, 0);
}

void X6502_RunSteps(int32_t cycles, int32_t (*step)(void), int32_t (*ahead)(void))
=======
=======
<<<<<<< HEAD
>>>>>>> dd98b422 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
<<<<<<< HEAD
>>>>>>> 06eb2c73 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
void X6502_Run(int32_t cycles)
=======
=======
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
<<<<<<< HEAD
#ifdef FCEUDEF_DEBUGGER
static void X6502_RunDebug(int32 cycles) {
	#define RdRAM RdMemHook
	#define WrRAM WrMemHook
	#define RdMem RdMemHook
	#define WrMem WrMemHook

	if (PAL)
		cycles *= 15;	/* 15*4=60 */
	else
		cycles *= 16;	/* 16*4=64 */

	_count += cycles;

	while (_count > 0) {
		int32 temp;
		uint8 b1;

		if (_IRQlow) {
			if (_IRQlow & FCEU_IQRESET) {
				_PC = RdMem(0xFFFC);
				_PC |= RdMem(0xFFFD) << 8;
				_jammed = 0;
				_PI = _P = I_FLAG;
				_IRQlow &= ~FCEU_IQRESET;
			} else if (_IRQlow & FCEU_IQNMI2) {
				_IRQlow &= ~FCEU_IQNMI2;
				_IRQlow |= FCEU_IQNMI;
			} else if (_IRQlow & FCEU_IQNMI) {
				if (!_jammed) {
					ADDCYC(7);
					PUSH(_PC >> 8);
					PUSH(_PC);
					PUSH((_P & ~B_FLAG) | (U_FLAG));
					_P |= I_FLAG;
					_PC = RdMem(0xFFFA);
					_PC |= RdMem(0xFFFB) << 8;
					_IRQlow &= ~FCEU_IQNMI;
				}
			} else {
				if (!(_PI & I_FLAG) && !_jammed) {
					ADDCYC(7);
					PUSH(_PC >> 8);
					PUSH(_PC);
					PUSH((_P & ~B_FLAG) | (U_FLAG));
					_P |= I_FLAG;
					_PC = RdMem(0xFFFE);
					_PC |= RdMem(0xFFFF) << 8;
				}
			}
			_IRQlow &= ~(FCEU_IQTEMP);
			if (_count <= 0) {
				_PI = _P;
				return;
			}	/* Should increase accuracy without a
				 * major speed hit.
				 */
		}

		if (X.CPUHook) X.CPUHook(&X);
		/* Ok, now the real fun starts.
		 * Do the pre-exec voodoo.
		 */
		if (X.ReadHook || X.WriteHook) {
			uint32 tsave = timestamp;
			XSave = X;

			fceuindbg = 1;
			X.preexec = 1;
			b1 = RdMem(_PC);
			_PC++;
			if (encryptOpcodes ==12) b1 =b1 &0x39 | b1 >>1 &0x42 | b1 <<1 &0x84;
			if (encryptOpcodes ==14) b1 =b1 &0x3F | b1 >>1 &0x40 | b1 <<1 &0x80;
			switch (b1) {
				#include "ops.h"
			}

			timestamp = tsave;

			/* In case an NMI/IRQ/RESET was triggered by the debugger.
			 * Should we also copy over the other hook variables?
			 */
			XSave.IRQlow = X.IRQlow;
			XSave.ReadHook = X.ReadHook;
			XSave.WriteHook = X.WriteHook;
			XSave.CPUHook = X.CPUHook;
			X = XSave;
			fceuindbg = 0;
		}

		_PI = _P;
		b1 = RdMem(_PC);
		ADDCYC(CycTable[b1]);

		temp = _tcount;
		_tcount = 0;
		if (MapIRQHook) MapIRQHook(temp);

      if (!overclocked)
         FCEU_SoundCPUHook(temp);

		_PC++;
		if (encryptOpcodes ==12) b1 =b1 &0x39 | b1 >>1 &0x42 | b1 <<1 &0x84;
		if (encryptOpcodes ==14) b1 =b1 &0x3F | b1 >>1 &0x40 | b1 <<1 &0x80;
		switch (b1) {
			#include "ops.h"
		}
	}
	#undef RdRAM
	#undef WrRAM
	#undef RdMem
	#undef WrMem
}

static void X6502_RunNormal(int32 cycles)
#else
=======
>>>>>>> c714a41 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
void X6502_Run(int32 cycles)
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
{
<<<<<<< HEAD
<<<<<<< HEAD
<<<<<<< HEAD
	uint8_t *const ram = RAM;
	uint32_t now = timestamp;
	uint32_t nz;
	uint32_t pc = X.PC;
	uint8_t a = X.A, x_ = X.X, y = X.Y, sp = X.S;
	uint8_t p, slow;

<<<<<<< HEAD
	SET_P(X.P);
	run_old_i = X.mooPI;
	run_db    = X.DB;
	loop_pc   = NO_LOOP;
=======
=======
=======
>>>>>>> 3fd6ab29 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
>>>>>>> 6a05dc8b (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	#define RdRAM RdMemNorm
	#define WrRAM WrMemNorm
	#define RdMem RdMemNorm
	#define WrMem WrMemNorm

<<<<<<< HEAD
>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
<<<<<<< HEAD
<<<<<<< HEAD
	#if (defined(C80x86) && defined(__GNUC__))
	/* Gives a nice little speed boost. */
	register uint16_t pbackus asm ("edi");
	#else
	uint16_t pbackus;
	#endif
	/* overclocked only changes between runs; a local stays in a register
	 * across the handler calls the global has to be reloaded after. */
	const unsigned run_overclocked = overclocked;
	/* timestamp at the last opcode fetch, and where the run ends:
	 * X.count > 0 while timestamp < end_ts. */
	uint32_t hook_ts = x6502_hook_ts;
	int32_t end_ts;
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

	run_step  = step;
	run_ahead = ahead;
	ExtendRun(cycles);
	EnterRun();
	/* The I flag polled is that from before the last opcode. */
	if ((_PI ^ _P) & I_FLAG)
		POLL_OLD_I;

<<<<<<< HEAD
	for (;;) {
		const uint8_t *page = rpage[_PC >> 11];
		uint32_t before;
		uint8_t b1, db;
=======
	pbackus = _PC;
=======
	uint16 pbackus = _PC;
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
<<<<<<< HEAD
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

		if (page && (_PC & 0x7FF) < 0x7FE) {
			b1     = page[_PC];
			before = now + CycTable[b1];
			if ((int32_t)before < run_limit) {
				_DB       = b1;
				now       = before;
				run_op_ts = before;
				goto execute;
			}
			if ((int32_t)now < run_event)
				goto fetched;
		}

		_DB = run_db;
=======
=======
	uint16 pbackus = CPU_PC;
>>>>>>> 7ed31f52 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

	#undef CPU_PC
	#define CPU_PC pbackus

=======
>>>>>>> 3b128606 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
>>>>>>> de84193d ((X6502) Further cleanups)
	if (PAL)
=======
	if (isPAL)
<<<<<<< HEAD
>>>>>>> 29d840dc (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
=======
void X6502_Run(int32 cycles) {
	if (isPAL) {
>>>>>>> 760535c (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
		cycles *= 15;	/* 15*4=60 */
	} else {
		cycles *= 16;	/* 16*4=64 */
	}

<<<<<<< HEAD
<<<<<<< HEAD
	x6502_count_base = (int32_t)((uint32_t)x6502_count_base + (uint32_t)cycles);
	end_ts = x6502_count_base > 0 ? (x6502_count_base - 1) / 48 + 1 : 0;

	while ((int32_t)timestamp < end_ts) {
=======
	CPU_count += cycles;
=======
	cpu.count += cycles;
>>>>>>> 75810bff (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

<<<<<<< HEAD
<<<<<<< HEAD
	while (_count > 0) {
>>>>>>> 93bc78d0 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
		int32_t temp;
		uint8_t b1;
=======
	while (CPU_count > 0) {
=======
	while (cpu.count > 0) {
>>>>>>> 3b128606 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
		int32 temp;
<<<<<<< HEAD
		uint8 b1;
>>>>>>> 7ed31f52 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

		if (cpu.IRQlow) {
			if (cpu.IRQlow & FCEU_IQRESET) {
				cpu.PC = RdMem(0xFFFC);
				cpu.PC |= RdMem(0xFFFD) << 8;
				cpu.S -= 3;
				cpu.jammed = 0;
				cpu.P |= I_FLAG;
				cpu.mooPI = cpu.P;
				cpu.IRQlow &= ~FCEU_IQRESET;
			} else if (cpu.IRQlow & FCEU_IQNMI2) {
				cpu.IRQlow &= ~FCEU_IQNMI2;
				cpu.IRQlow |= FCEU_IQNMI;
			} else if (cpu.IRQlow & FCEU_IQNMI) {
				if (!cpu.jammed) {
					ADDCYC(7);
					PUSH(cpu.PC >> 8);
					PUSH(cpu.PC);
					PUSH((cpu.P & ~B_FLAG) | (U_FLAG));
					cpu.P |= I_FLAG;
					cpu.PC = RdMem(0xFFFA);
					cpu.PC |= RdMem(0xFFFB) << 8;
					cpu.IRQlow &= ~FCEU_IQNMI;
				}
			} else {
				if (!(cpu.mooPI & I_FLAG) && !cpu.jammed) {
					ADDCYC(7);
					PUSH(cpu.PC >> 8);
					PUSH(cpu.PC);
					PUSH((cpu.P & ~B_FLAG) | (U_FLAG));
					cpu.P |= I_FLAG;
					cpu.PC = RdMem(0xFFFE);
					cpu.PC |= RdMem(0xFFFF) << 8;
				}
			}
<<<<<<< HEAD
<<<<<<< HEAD
			_IRQlow &= ~(FCEU_IQTEMP);
			if ((int32_t)timestamp >= end_ts) {
				_PI = _P;
=======
			CPU_IRQlow &= ~(FCEU_IQTEMP);
			if (CPU_count <= 0) {
				CPU_PI = CPU_P;
<<<<<<< HEAD
>>>>>>> 93bc78d0 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
				X.PC = pbackus;
				x6502_hook_ts = hook_ts;
=======
				cpu.PC = pbackus;
>>>>>>> 12df34bf (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
			cpu.IRQlow &= ~(FCEU_IQTEMP);
			/* Should increase accuracy without a
			 * major speed hit.
			 */
			if (cpu.count <= 0) {
				cpu.mooPI = cpu.P;
>>>>>>> 75810bff (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
				return;
			}
		}

<<<<<<< HEAD
		CPU_PI = CPU_P;
		b1 = RdMem(CPU_PC);
>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
		cpu.mooPI = cpu.P;
<<<<<<< HEAD
		b1 = RdMem(cpu.PC);
>>>>>>> 6d17be95 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

		if ((int32_t)now >= run_event) {
			if ((int32_t)now >= run_end) {
 ended:
				if (!run_step) {
					run_db = _DB;
					break;
				}
				run_far = run_end;
				LeaveRun(now, _DB, 0);
				pages_changed = 0;
				do {
					cycles = run_step();
					if (!cycles)
						goto left;
					ExtendRun(cycles);
				} while ((int32_t)now >= run_end);
				EnterRun();
				if (pages_changed)
					loop_pc = NO_LOOP;
				_DB = X.DB;
			}
			run_event = run_far;
			if (_IRQlow) {
				loop_pc = NO_LOOP;
				if (_IRQlow & FCEU_IQRESET) {
					_PC = RdMemAt(0, 0xFFFC);
					_PC |= RdMemAt(0, 0xFFFD) << 8;
					_jammed = 0;
					_S -= 3;	/* as an interrupt, without writes */
					SET_P(FULL_P() | I_FLAG);
					_IRQlow &= ~FCEU_IQRESET;
				} else if (_IRQlow & FCEU_IQNMI2) {
					_IRQlow &= ~FCEU_IQNMI2;
					_IRQlow |= FCEU_IQNMI;
				} else if (_IRQlow & FCEU_IQNMI) {
					if (!_jammed) {
						ADDCYC(7);
						PUSH(_PC >> 8);
						PUSH(_PC);
						PUSH((FULL_P() & ~B_FLAG) | (U_FLAG));
						_P |= I_FLAG;
						_PC = RdMemAt(0, 0xFFFA);
						_PC |= RdMemAt(0, 0xFFFB) << 8;
						_IRQlow &= ~FCEU_IQNMI;
					}
				} else {
					if (!(_PI & I_FLAG) && !_jammed) {
						ADDCYC(7);
						PUSH(_PC >> 8);
						PUSH(_PC);
						PUSH((FULL_P() & ~B_FLAG) | (U_FLAG));
						_P |= I_FLAG;
						_PC = RdMemAt(0, 0xFFFE);
						_PC |= RdMemAt(0, 0xFFFF) << 8;
						run_vectored = now;
					}
				}
				_IRQlow &= ~(FCEU_IQTEMP);
				/* One that is masked can wait for the I flag to change. */
				if (_IRQlow && (_jammed || !(_P & I_FLAG) || (_IRQlow & (FCEU_IQRESET | FCEU_IQNMI | FCEU_IQNMI2))))
					run_event = ALWAYS;
				if ((int32_t)now >= run_end) {
					_PI = _P;
					goto ended;
				}	/* Should increase accuracy without a
					 * major speed hit.
					 */
			}
			run_limit = run_event < run_hook ? run_event : run_hook;
			_PI = _P;
		}

		_PC &= 0xFFFF;
		b1 = _DB = rpage[_PC >> 11] ? rpage[_PC >> 11][_PC] :
			(slow = FetchHandler(_PC, now, _DB), now = timestamp, loop_pc = NO_LOOP, slow);
 fetched:
		_DB = b1;
		ADDCYC(CycTable[b1]);

<<<<<<< HEAD
<<<<<<< HEAD
		before = run_op_ts;
		run_op_ts = now;
		if ((int32_t)now < run_due) {
			if (run_hook == ALWAYS && MapIRQHook) {
				timestamp = now;
				MapIRQHook((int32_t)(now - before));
				run_map_ts = now;
				if (_IRQlow)
					run_event = run_limit = ALWAYS;
				loop_pc = NO_LOOP;
=======
=======
>>>>>>> 6d17be95 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
<<<<<<< HEAD
		temp = (int32_t)(timestamp - hook_ts);
		hook_ts = timestamp;
		if (MapIRQHook) MapIRQHook(temp);
		if (!run_overclocked) {
			FCEU_SoundCycles += temp;
			if (FCEU_SoundCycles >= FCEU_SoundNext) {
				temp = FCEU_SoundCycles;
				FCEU_SoundCycles = 0;
				FCEU_SoundCPUHook(temp);
>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
			}
		} else {
			_DB = RunHooks(now, before, _DB, OP_START);
			loop_pc = NO_LOOP;
			now = timestamp;
			if (encryptOpcodes)
				b1 = DecryptOpcode(b1);
		}
		page = (_PC & 0x7FF) < 0x7FE ? rpage[_PC >> 11] : 0;
 execute:
		_PC++;
<<<<<<< HEAD
=======
		if (encryptOpcodes)
			b1 = DecryptOpcode(b1);
=======
		temp = CPU_tcount;
		CPU_tcount = 0;
=======
		temp = cpu.tcount;
		cpu.tcount = 0;
>>>>>>> 75810bff (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
		cpu.opcode_PC = cpu.PC;
		cpu.opcode = RdMem(cpu.opcode_PC);
		cpu.opcode_cycles = CycTable[cpu.opcode];
		ADDCYC(cpu.opcode_cycles);
		temp = cpu.tcount;
		cpu.tcount = 0;
<<<<<<< HEAD
>>>>>>> 06eb2c73 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
		if (MapIRQHook) MapIRQHook(temp);
		if (!overclocked)
			FCEU_SoundCPUHook(temp);
<<<<<<< HEAD
<<<<<<< HEAD
		X.PC = pbackus;
<<<<<<< HEAD
		_PC++;
<<<<<<< HEAD
		if (encryptOpcodes == 10) b1 = b1 &~0x36 | b1 >>1 &0x12 | b1 <<1 &0x24;
		if (encryptOpcodes == 11) {
			if (encryptOpcodesConfig &0x02) b1 = b1 &~0x30 | b1 >>1 &0x10 | b1 <<1 &0x20;
			if (encryptOpcodesConfig &0x40) b1 = b1 &~0xC6 | b1 >>1 &0x42 | b1 <<1 &0x84;
		}
		if (encryptOpcodes == 12) b1 = b1 &~0xC6 | b1 >>1 &0x42 | b1 <<1 &0x84;
		if (encryptOpcodes == 14) b1 = b1 &~0xC0 | b1 >>1 &0x40 | b1 <<1 &0x80;
=======
<<<<<<< HEAD
		if (encryptOpcodes ==12) b1 =b1 &0x39 | b1 >>1 &0x42 | b1 <<1 &0x84;
		if (encryptOpcodes ==14) b1 =b1 &0x3F | b1 >>1 &0x40 | b1 <<1 &0x80;
=======
		if (encryptOpcodes ==67) b1 =b1 &0x3F | b1 >>1 &0x40 | b1 <<1 &0x80;
=======
=======
		cpu.PC = pbackus;
>>>>>>> 61719fd (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
		CPU_PC++;
>>>>>>> de87b81 (Backport macro changes to X6502.c)
<<<<<<< HEAD
>>>>>>> 2ce68c4 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
<<<<<<< HEAD
>>>>>>> 4019af41 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
<<<<<<< HEAD
>>>>>>> 93bc78d0 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
<<<<<<< HEAD
>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
=======
=======
=======
=======
		cpu.PC++;
>>>>>>> 29f16cd (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> fc32a58 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 32449b36 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 75810bff (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 6d17be95 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
		switch (b1) {
			#include "x6502ops.inc"
=======
		cpu.PC++;

		if (MapIRQHook) MapIRQHook(temp);
		if (!ppu.overclock.overclocked_state) FCEU_SoundCPUHook(temp);

		switch (cpu.opcode) {
		/* BRK */
		case 0x00:
			cpu.PC++;
			PUSH(cpu.PC >> 8);
			PUSH(cpu.PC);
			PUSH(cpu.P | U_FLAG | B_FLAG);
			cpu.P |= I_FLAG;
			cpu.mooPI |= I_FLAG;
			cpu.PC = RdMem(0xFFFE);
			cpu.PC |= RdMem(0xFFFF) << 8;
			break;

		/* RTI */
		case 0x40:
			cpu.P = POP();
			/* cpu.mooPI=cpu.P; NOTE: This is probably incorrect, so it's
			 * commented out. */
			cpu.mooPI = cpu.P;
			cpu.PC = POP();
			cpu.PC |= POP() << 8;
			break;

		/* RTS */
		case 0x60:
			cpu.PC = POP();
			cpu.PC |= POP() << 8;
			cpu.PC++;
			break;

		/* PHA, PHP, PLA, PLP */
		case 0x48: PUSH(cpu.A); break;
		case 0x08: PUSH(cpu.P | U_FLAG | B_FLAG); break;
		case 0x68: cpu.A = POP(); X_ZN(cpu.A); break;
		case 0x28: cpu.P = POP(); break;

		/* JUMP ABSOLUTE */
		case 0x4C: {
			uint16 ptmp = cpu.PC;
			uint16 npc = RdMem(ptmp);
			ptmp++;
			npc |= RdMem(ptmp) << 8;
			cpu.PC = npc;
			break;
		}

		case 0x6C: {
			uint16 tmp;
			GetAB(tmp);
			cpu.PC = RdMem(tmp);
			cpu.PC |= RdMem(((tmp + 1) & 0x00FF) | (tmp & 0xFF00)) << 8;
			break;
		}
		/* JSR */
		case 0x20: {
			uint8 npc = RdMem(cpu.PC);
			cpu.PC++;
			PUSH(cpu.PC >> 8);
			PUSH(cpu.PC);
			cpu.PC = RdMem(cpu.PC) << 8;
			cpu.PC |= npc;
			break;
		}

		/* TAX */
		case 0xAA:
			cpu.X = cpu.A;
			X_ZN(cpu.A);
			break;

		/* TXA */
		case 0x8A:
			cpu.A = cpu.X;
			X_ZN(cpu.A);
			break;

		/* TAY */
		case 0xA8:
			cpu.Y = cpu.A;
			X_ZN(cpu.A);
			break;

		/* TYA */
		case 0x98:
			cpu.A = cpu.Y;
			X_ZN(cpu.A);
			break;

		/* TSX */
		case 0xBA:
			cpu.X = cpu.S;
			X_ZN(cpu.X);
			break;

		/* TXS */
		case 0x9A: cpu.S = cpu.X; break;

		/* DEX */
		case 0xCA:
			cpu.X--;
			X_ZN(cpu.X);
			break;

		/* DEY */
		case 0x88:
			cpu.Y--;
			X_ZN(cpu.Y);
			break;

		/* INX */
		case 0xE8:
			cpu.X++;
			X_ZN(cpu.X);
			break;

		/* INY */
		case 0xC8:
			cpu.Y++;
			X_ZN(cpu.Y);
			break;

		/* CLC */
		case 0x18: cpu.P &= ~C_FLAG; break;

		/* CLD */
		case 0xD8: cpu.P &= ~D_FLAG; break;

		/* CLI */
		case 0x58: cpu.P &= ~I_FLAG; break;

		/* CLV */
		case 0xB8: cpu.P &= ~V_FLAG; break;

		/* SEC */
		case 0x38: cpu.P |= C_FLAG; break;

		/* SED */
		case 0xF8: cpu.P |= D_FLAG; break;

		/* SEI */
		case 0x78: cpu.P |= I_FLAG; break;

		/* NOP */
		case 0xEA: break;

		case 0x0A: RMW_A(ASL);
		case 0x06: RMW_ZP(ASL);
		case 0x16: RMW_ZPX(ASL);
		case 0x0E: RMW_AB(ASL);
		case 0x1E: RMW_ABX(ASL);

		case 0xC6: RMW_ZP(DEC);
		case 0xD6: RMW_ZPX(DEC);
		case 0xCE: RMW_AB(DEC);
		case 0xDE: RMW_ABX(DEC);

		case 0xE6: RMW_ZP(INC);
		case 0xF6: RMW_ZPX(INC);
		case 0xEE: RMW_AB(INC);
		case 0xFE: RMW_ABX(INC);

		case 0x4A: RMW_A(LSR);
		case 0x46: RMW_ZP(LSR);
		case 0x56: RMW_ZPX(LSR);
		case 0x4E: RMW_AB(LSR);
		case 0x5E: RMW_ABX(LSR);

		case 0x2A: RMW_A(ROL);
		case 0x26: RMW_ZP(ROL);
		case 0x36: RMW_ZPX(ROL);
		case 0x2E: RMW_AB(ROL);
		case 0x3E: RMW_ABX(ROL);

		case 0x6A: RMW_A(ROR);
		case 0x66: RMW_ZP(ROR);
		case 0x76: RMW_ZPX(ROR);
		case 0x6E: RMW_AB(ROR);
		case 0x7E: RMW_ABX(ROR);

		case 0x69: LD_IM(ADC);
		case 0x65: LD_ZP(ADC);
		case 0x75: LD_ZPX(ADC);
		case 0x6D: LD_AB(ADC);
		case 0x7D: LD_ABX(ADC);
		case 0x79: LD_ABY(ADC);
		case 0x61: LD_IX(ADC);
		case 0x71: LD_IY(ADC);

		case 0x29: LD_IM(AND);
		case 0x25: LD_ZP(AND);
		case 0x35: LD_ZPX(AND);
		case 0x2D: LD_AB(AND);
		case 0x3D: LD_ABX(AND);
		case 0x39: LD_ABY(AND);
		case 0x21: LD_IX(AND);
		case 0x31: LD_IY(AND);

		case 0x24: LD_ZP(BIT);
		case 0x2C: LD_AB(BIT);

		case 0xC9: LD_IM(CMP);
		case 0xC5: LD_ZP(CMP);
		case 0xD5: LD_ZPX(CMP);
		case 0xCD: LD_AB(CMP);
		case 0xDD: LD_ABX(CMP);
		case 0xD9: LD_ABY(CMP);
		case 0xC1: LD_IX(CMP);
		case 0xD1: LD_IY(CMP);

		case 0xE0: LD_IM(CPX);
		case 0xE4: LD_ZP(CPX);
		case 0xEC: LD_AB(CPX);

		case 0xC0: LD_IM(CPY);
		case 0xC4: LD_ZP(CPY);
		case 0xCC: LD_AB(CPY);

		case 0x49: LD_IM(EOR);
		case 0x45: LD_ZP(EOR);
		case 0x55: LD_ZPX(EOR);
		case 0x4D: LD_AB(EOR);
		case 0x5D: LD_ABX(EOR);
		case 0x59: LD_ABY(EOR);
		case 0x41: LD_IX(EOR);
		case 0x51: LD_IY(EOR);

		case 0xA9: LD_IM(LDA);
		case 0xA5: LD_ZP(LDA);
		case 0xB5: LD_ZPX(LDA);
		case 0xAD: LD_AB(LDA);
		case 0xBD: LD_ABX(LDA);
		case 0xB9: LD_ABY(LDA);
		case 0xA1: LD_IX(LDA);
		case 0xB1: LD_IY(LDA);

		case 0xA2: LD_IM(LDX);
		case 0xA6: LD_ZP(LDX);
		case 0xB6: LD_ZPY(LDX);
		case 0xAE: LD_AB(LDX);
		case 0xBE: LD_ABY(LDX);

		case 0xA0: LD_IM(LDY);
		case 0xA4: LD_ZP(LDY);
		case 0xB4: LD_ZPX(LDY);
		case 0xAC: LD_AB(LDY);
		case 0xBC: LD_ABX(LDY);

		case 0x09: LD_IM(ORA);
		case 0x05: LD_ZP(ORA);
		case 0x15: LD_ZPX(ORA);
		case 0x0D: LD_AB(ORA);
		case 0x1D: LD_ABX(ORA);
		case 0x19: LD_ABY(ORA);
		case 0x01: LD_IX(ORA);
		case 0x11: LD_IY(ORA);

		case 0xEB: LD_IM(SBC); /* (undocumented) */
		case 0xE9: LD_IM(SBC);
		case 0xE5: LD_ZP(SBC);
		case 0xF5: LD_ZPX(SBC);
		case 0xED: LD_AB(SBC);
		case 0xFD: LD_ABX(SBC);
		case 0xF9: LD_ABY(SBC);
		case 0xE1: LD_IX(SBC);
		case 0xF1: LD_IY(SBC);

		case 0x85: ST_ZP(cpu.A);
		case 0x95: ST_ZPX(cpu.A);
		case 0x8D: ST_AB(cpu.A);
		case 0x9D: ST_ABX(cpu.A);
		case 0x99: ST_ABY(cpu.A);
		case 0x81: ST_IX(cpu.A);
		case 0x91: ST_IY(cpu.A);

		case 0x86: ST_ZP(cpu.X);
		case 0x96: ST_ZPY(cpu.X);
		case 0x8E: ST_AB(cpu.X);

		case 0x84: ST_ZP(cpu.Y);
		case 0x94: ST_ZPX(cpu.Y);
		case 0x8C: ST_AB(cpu.Y);

		/* BCC */
		case 0x90: JR(!(cpu.P & C_FLAG)); break;

		/* BCS */
		case 0xB0: JR(cpu.P & C_FLAG); break;

		/* BEQ */
		case 0xF0: JR(cpu.P & Z_FLAG); break;

		/* BNE */
		case 0xD0: JR(!(cpu.P & Z_FLAG)); break;

		/* BMI */
		case 0x30: JR(cpu.P & N_FLAG); break;

		/* BPL */
		case 0x10: JR(!(cpu.P & N_FLAG)); break;

		/* BVC */
		case 0x50: JR(!(cpu.P & V_FLAG)); break;

		/* BVS */
		case 0x70: JR(cpu.P & V_FLAG); break;

		/* AAC */
		case 0x2B:
		case 0x0B: LD_IM(AND; cpu.P &= ~C_FLAG; cpu.P |= cpu.A >> 7);

		/* AAX */
		case 0x87: ST_ZP(cpu.A & cpu.X);
		case 0x97: ST_ZPY(cpu.A & cpu.X);
		case 0x8F: ST_AB(cpu.A & cpu.X);
		case 0x83: ST_IX(cpu.A & cpu.X);

		/* ARR - ARGH, MATEY! */
		case 0x6B: {
			uint8 arrtmp;
			LD_IM(AND; cpu.P &= ~V_FLAG; cpu.P |= (cpu.A ^ (cpu.A >> 1)) & 0x40;
			      arrtmp = cpu.A >> 7; cpu.A >>= 1;
			      cpu.A |= (cpu.P & C_FLAG) << 7; cpu.P &= ~C_FLAG;
			      cpu.P |= arrtmp; X_ZN(cpu.A));
		}

		/* ASR */
		case 0x4B: LD_IM(AND; LSRA);

		/* ATX(OAL) Is this(OR with $EE) correct? Blargg did some test
		   and found the constant to be OR with is $FF for NES */
		case 0xAB: LD_IM(cpu.A |= 0xFF; AND; cpu.X = cpu.A);

		/* AXS */
		case 0xCB: LD_IM(AXS);

		/* DCP */
		case 0xC7: RMW_ZP(DEC; CMP);
		case 0xD7: RMW_ZPX(DEC; CMP);
		case 0xCF: RMW_AB(DEC; CMP);
		case 0xDF: RMW_ABX(DEC; CMP);
		case 0xDB: RMW_ABY(DEC; CMP);
		case 0xC3: RMW_IX(DEC; CMP);
		case 0xD3: RMW_IY(DEC; CMP);

		/* ISB */
		case 0xE7: RMW_ZP(INC; SBC);
		case 0xF7: RMW_ZPX(INC; SBC);
		case 0xEF: RMW_AB(INC; SBC);
		case 0xFF: RMW_ABX(INC; SBC);
		case 0xFB: RMW_ABY(INC; SBC);
		case 0xE3: RMW_IX(INC; SBC);
		case 0xF3: RMW_IY(INC; SBC);

			/* DOP */

		case 0x04:
		case 0x44:
		case 0x64:
		case 0x14:
		case 0x34:
		case 0x54:
		case 0x74:
		case 0xD4:
		case 0xF4:
		case 0x80:
		case 0x82:
		case 0x89:
		case 0xC2:
		case 0xE2:
			cpu.PC++;
			break;

			/* KIL */

		case 0x02:
		case 0x12:
		case 0x22:
		case 0x32:
		case 0x42:
		case 0x52:
		case 0x62:
		case 0x72:
		case 0x92:
		case 0xB2:
		case 0xD2:
		case 0xF2:
			ADDCYC(0xFF);
			cpu.jammed = 1;
			cpu.PC--;
			break;

		/* LAR */
		case 0xBB: RMW_ABY(cpu.S &= x; cpu.A = cpu.X = cpu.S; X_ZN(cpu.X));

		/* LAX */
		case 0xA7: LD_ZP(LDA; LDX);
		case 0xB7: LD_ZPY(LDA; LDX);
		case 0xAF: LD_AB(LDA; LDX);
		case 0xBF: LD_ABY(LDA; LDX);
		case 0xA3: LD_IX(LDA; LDX);
		case 0xB3: LD_IY(LDA; LDX);

		/* NOP */
		case 0x1A:
		case 0x3A:
		case 0x5A:
		case 0x7A:
		case 0xDA:
		case 0xFA: break;

		/* RLA */
		case 0x27: RMW_ZP(ROL; AND);
		case 0x37: RMW_ZPX(ROL; AND);
		case 0x2F: RMW_AB(ROL; AND);
		case 0x3F: RMW_ABX(ROL; AND);
		case 0x3B: RMW_ABY(ROL; AND);
		case 0x23: RMW_IX(ROL; AND);
		case 0x33: RMW_IY(ROL; AND);

		/* RRA */
		case 0x67: RMW_ZP(ROR; ADC);
		case 0x77: RMW_ZPX(ROR; ADC);
		case 0x6F: RMW_AB(ROR; ADC);
		case 0x7F: RMW_ABX(ROR; ADC);
		case 0x7B: RMW_ABY(ROR; ADC);
		case 0x63: RMW_IX(ROR; ADC);
		case 0x73: RMW_IY(ROR; ADC);

		/* SLO */
		case 0x07: RMW_ZP(ASL; ORA);
		case 0x17: RMW_ZPX(ASL; ORA);
		case 0x0F: RMW_AB(ASL; ORA);
		case 0x1F: RMW_ABX(ASL; ORA);
		case 0x1B: RMW_ABY(ASL; ORA);
		case 0x03: RMW_IX(ASL; ORA);
		case 0x13: RMW_IY(ASL; ORA);

		/* SRE */
		case 0x47: RMW_ZP(LSR; EOR);
		case 0x57: RMW_ZPX(LSR; EOR);
		case 0x4F: RMW_AB(LSR; EOR);
		case 0x5F: RMW_ABX(LSR; EOR);
		case 0x5B: RMW_ABY(LSR; EOR);
		case 0x43: RMW_IX(LSR; EOR);
		case 0x53: RMW_IY(LSR; EOR);

		/* AXA - SHA */
		case 0x93: ST_IY(cpu.A & cpu.X & (((A - cpu.Y) >> 8) + 1));
		case 0x9F: ST_ABY(cpu.A & cpu.X & (((A - cpu.Y) >> 8) + 1));

		/* SYA */
		case 0x9C: {
			/* Can't reuse existing ST_ABI macro here, due to addressing
			 * weirdness. */
			uint16 A;
			GetABIWR(A, cpu.X);
			A = ((cpu.Y & ((A >> 8) + 1)) << 8) | (A & 0xff);
			WrMem(A, A >> 8);
			break;
		}

		/* SXA */
		case 0x9E: {
			/* Can't reuse existing ST_ABI macro here, due to addressing
			 * weirdness. */
			uint16 A;
			GetABIWR(A, cpu.Y);
			A = ((cpu.X & ((A >> 8) + 1)) << 8) | (A & 0xff);
			WrMem(A, A >> 8);
			break;
		}

		/* XAS */
		case 0x9B:
			cpu.S = cpu.A & cpu.X;
			ST_ABY(cpu.S & (((A - cpu.Y) >> 8) + 1));

		/* TOP */
		case 0x0C: LD_AB(;);
		case 0x1C:
		case 0x3C:
		case 0x5C:
		case 0x7C:
		case 0xDC:
		case 0xFC: LD_ABX(;);

		/* XAA - BIG QUESTION MARK HERE */
		case 0x8B:
			cpu.A |= 0xEE;
			cpu.A &= cpu.X;
			LD_IM(AND);
>>>>>>> 760535c (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
		}
		run_db = _DB;
	}
<<<<<<< HEAD

<<<<<<< HEAD
<<<<<<< HEAD
	LeaveRun(now, run_db, 0);
 left:
	X.PC = _PC;
	X.A = _A;
	X.X = _X;
	X.Y = _Y;
	X.S = _S;
	X.P = FULL_P();
	X.mooPI = (X.P & ~I_FLAG) | (_PI & I_FLAG);
=======
=======
>>>>>>> 6d17be95 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
<<<<<<< HEAD
	#undef _PC
	#define _PC X.PC
	_PC = pbackus;
	x6502_hook_ts = hook_ts;
=======
	#undef CPU_PC
	#define CPU_PC cpu.PC
	CPU_PC = pbackus;
>>>>>>> 93bc78d0 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
>>>>>>> 75810bff (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
	#undef RdRAM
	#undef WrRAM
	#undef ADDCYC
	#define ADDCYC(x) ADDCYC_OC(x, overclocked)
<<<<<<< HEAD
>>>>>>> 85abf263 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
=======
>>>>>>> 459e72f7 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 3fd6ab29 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

#ifdef FCEUDEF_DEBUGGER
X6502 XSave;	/* This is getting ugly. */

static INLINE uint8 RdMemHook(uint16 A) {
	if (cpu.ReadHook)
		return(cpu.openbus = cpu.ReadHook(&X, A));
	else
		return(cpu.openbus = ARead[A](A));
}

static INLINE void WrMemHook(uint16 A, uint8 V) {
	if (cpu.WriteHook)
		cpu.WriteHook(&X, A, V);
	else
		BWrite[A](A, V);
	cpu.openbus = V;
}
/* Called from debugger. */
void FCEUI_NMI(void) {
	cpu.IRQlow |= FCEU_IQNMI;
}

void FCEUI_IRQ(void) {
	cpu.IRQlow |= FCEU_IQTEMP;
}

void FCEUI_GetIVectors(uint16 *reset, uint16 *irq, uint16 *nmi) {
	fceuindbg = 1;

	*reset = RdMemNorm(0xFFFC);
	*reset |= RdMemNorm(0xFFFD) << 8;
	*nmi = RdMemNorm(0xFFFA);
	*nmi |= RdMemNorm(0xFFFB) << 8;
	*irq = RdMemNorm(0xFFFE);
	*irq |= RdMemNorm(0xFFFF) << 8;
	fceuindbg = 0;
}
static int debugmode;

void X6502_Debug(void (*CPUHook)(X6502 *), uint8 (*ReadHook)(X6502 *, uint32), void (*WriteHook)(X6502 *, uint32, uint8)) {
	debugmode = (ReadHook || WriteHook || CPUHook) ? 1 : 0;
	cpu.ReadHook = ReadHook;
	cpu.WriteHook = WriteHook;
	cpu.CPUHook = CPUHook;

	if (!debugmode)
		X6502_Run = X6502_RunNormal;
	else
		X6502_Run = X6502_RunDebug;
}

#endif
