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

#ifndef _X6502H
#define _X6502H

<<<<<<< HEAD
#include "x6502struct.h"

<<<<<<< HEAD
void X6502_Run(int32_t cycles);
/* The same as X6502_Run, step, and X6502_Run for as many as it returned, and
 * so on until that is 0. Steps that nothing but a handler could tell the
 * absence of can wait for the next one: ahead returns how many cycles past
 * the next step the first is that can't. */
void X6502_RunSteps(int32_t cycles, int32_t (*step)(void), int32_t (*ahead)(void));

extern uint32_t timestamp;
<<<<<<< HEAD
extern uint32_t x6502_sound_lag;
/* The APU's clock: CPU cycles not run overclocked. */
#define sound_timestamp ((uint32_t)(timestamp - x6502_sound_lag))
extern uint32_t x6502_sound_ts_state;
/* timestamp * 48 + X.count; constant while the CPU runs. */
extern int32_t x6502_count_base;
=======
extern uint32_t sound_timestamp;
=======
void X6502_Run(int32 cycles);

extern uint32 timestamp;
extern uint32 sound_timestamp;
<<<<<<< HEAD
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> dd98b422 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
extern X6502 X;
extern uint8_t encryptOpcodes;
<<<<<<< HEAD
extern uint8_t encryptOpcodesConfig;
=======
=======
<<<<<<< HEAD
extern X6502 X;
extern uint8 encryptOpcodes;
=======
extern X6502 cpu;
>>>>>>> 61719fd (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> fa17363b (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> daa616bc (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

#define N_FLAG  0x80
#define V_FLAG  0x40
#define U_FLAG  0x20
#define B_FLAG  0x10
#define D_FLAG  0x08
#define I_FLAG  0x04
#define Z_FLAG  0x02
#define C_FLAG  0x01

<<<<<<< HEAD
/* Gets every instruction's cycles as it is fetched. */
extern void FP_FASTAPASS(1) (*MapIRQHook)(int a);
/* For a hook that only counts cycles until an interrupt: ahead returns how
 * many it takes at least from now to the next, or X6502_NEVER. The hook then
 * only runs for that instruction and before handlers, with all the cycles
 * since the last time. */
#define X6502_NEVER 0x7FFFFFFF
void X6502_SetMapIRQAhead(void FP_FASTAPASS(1) (*hook)(int a), int32_t (*ahead)(void));
/* Whether there is a hook that has to run for each */
int X6502_HookIsWatching(void);
/* ahead, for a counter of scanlines of 341 dots with 'dots' to the next step,
 * the 'steps'th of which interrupts */
int32_t X6502_ScanlinesAhead(int32_t dots, int32_t steps);
=======
extern void (*MapIRQHook)(int a);
<<<<<<< HEAD
>>>>>>> 2d565540 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
=======
#include "fceu.h"
>>>>>>> 760535c (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 46dcb610 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

/* 21.47~ MHz ÷ 12 = 1.789773 MHz */
#define NTSC_CLOCK_SPEED  1789772.7272727272727272

/* 26.60~ MHz ÷ 16 = 1.662607 MHz */
#define PAL_CLOCK_SPEED   1662607.125

/* 26.60~ MHz ÷ 15 = 1.773448 MHz */
#define DENDY_CLOCK_SPEED 1773447.467

#define NTSC_CPU (isDendy ? DENDY_CLOCK_SPEED : NTSC_CLOCK_SPEED)
#define PAL_CPU  PAL_CLOCK_SPEED

#define FCEU_IQEXT    0x001
#define FCEU_IQEXT2   0x002
/* ... */
#define FCEU_IQRESET  0x020
#define FCEU_IQNMI2   0x040 /* Delayed NMI, gets converted to *_IQNMI */
#define FCEU_IQNMI    0x080
#define FCEU_IQDPCM   0x100
#define FCEU_IQFCOUNT 0x200
#define FCEU_IQTEMP   0x800

#define N_FLAG  0x80
#define V_FLAG  0x40
#define U_FLAG  0x20
#define B_FLAG  0x10
#define D_FLAG  0x08
#define I_FLAG  0x04
#define Z_FLAG  0x02
#define C_FLAG  0x01

typedef struct __X6502 {
	int32 tcount;		/* Temporary cycle counter */
	uint16 PC;			/* I'll change this to uint32 later... */
						/* I'll need to AND PC after increments to 0xFFFF */
						/* when I do, though.  Perhaps an IPC() macro? */
	uint8 A, X, Y, S, P, mooPI;
	uint8 jammed;

	int32 count;
	uint32 IRQlow;		/* Simulated IRQ pin held low(or is it high?).
						And other junk hooked on for speed reasons.*/
	uint8 openbus;			/* Data bus "cache" for reads from certain areas */

	uint16 opcode_PC;
	int32 opcode_cycles;
	uint8 opcode;

	#ifdef FCEUDEF_DEBUGGER
	int preexec;		/* Pre-exec'ing for debug breakpoints. */
	void (*CPUHook)(struct __X6502 *);
	uint8 (*ReadHook)(struct __X6502 *, uint32);
	void (*WriteHook)(struct __X6502 *, uint32, uint8);
	#endif
} X6502;

#ifdef FCEUDEF_DEBUGGER
void X6502_Debug(void (*CPUHook)(X6502 *),
				 uint8 (*ReadHook)(X6502 *, uint32),
				 void (*WriteHook)(X6502 *, uint32, uint8));

#endif

extern uint32 timestamp;
extern uint32 sound_timestamp;
extern X6502 cpu;

extern void (*MapIRQHook)(int a);

void X6502_Run(int32 cycles);

void X6502_Init(void);
/* To be called when these entries of the handler tables change, and when
 * the cart maps a 2 KiB page elsewhere. */
void X6502_HandlersChanged(int32_t start, int32_t end);
void X6502_PageChanged(int p);
void X6502_Reset(void);
void X6502_Power(void);
/* Moves the frame's cycles out of timestamp and sound_timestamp,
 * keeping the CPU's counters. */
void X6502_Rebase(void);

/* Cycles since the opcode that runs was fetched, for handlers. */
int32_t X6502_OpCycles(void);
extern int32_t x6502_op_cycles, x6502_dma_cycles;

/* The CPU does nothing for some cycles, for handlers. */
void X6502_Wait(int32_t cycles);
/* Fill in and take back X.count, X.tcount and x6502_sound_ts_state, the
 * counters as savestates store them. */
void X6502_SaveState(void);
void X6502_LoadState(void);

void TriggerNMI(void);
void TriggerNMI2(void);

<<<<<<< HEAD
<<<<<<< HEAD
uint8_t FASTAPASS(1) X6502_DMR(uint32_t A);
void FASTAPASS(2) X6502_DMW(uint32_t A, uint8_t V);
=======
uint8 X6502_DMR(uint32 A);
void X6502_DMW(uint32 A, uint8 V);
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
=======
DECLFR(X6502_DMR);
DECLFW(X6502_DMW);
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

void X6502_IRQBegin(int w);
void X6502_IRQEnd(int w);

#endif
