#ifndef _FCEU_PALETTE_H
#define _FCEU_PALETTE_H


typedef struct {
	uint8_t r, g, b;
} pal;

extern pal *palo;
<<<<<<< HEAD
<<<<<<< HEAD
extern uint8_t palette_game_available;
=======
=======
>>>>>>> f6dccad9 (Update libretro_core_options.h)
<<<<<<< HEAD
extern uint8 palette_game_available;
>>>>>>> c7dde5ce (Update libretro_core_options.h)
void FCEU_ResetPalette(void);
<<<<<<< HEAD
/* 64 colours as 0xRRGGBB to use instead of the game's own, or NULL. */
void FCEU_SetUserPalette(const unsigned *colors);
=======
=======
extern int ipalette;
>>>>>>> a2f6bdc (Updates)
=======
extern int palette_nes_selected;
>>>>>>> 0cb039a (Update libretro_core_options.h)

void FCEU_ResetPalette(void);
>>>>>>> 675c0aee (Update libretro_core_options.h)
void FCEU_LoadGamePalette(void);

#define PALETTE_ARRAY_SIZE 512 /* rgb palette size */

#define PAL_NES_DEFAULT    0
#define PAL_RP2C04_0001    1
#define PAL_RP2C04_0002    2
#define PAL_RP2C04_0003    3
#define PAL_RP2C04_0004    4
#define PAL_RP2C03         5

#endif
