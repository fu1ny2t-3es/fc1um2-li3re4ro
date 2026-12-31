#ifndef _FCEU_PALETTE_H
#define _FCEU_PALETTE_H

typedef struct {
	uint8_t r, g, b;
} pal;

extern pal *palo;
<<<<<<< HEAD
extern uint8_t palette_game_available;
=======
<<<<<<< HEAD
extern uint8 palette_game_available;
>>>>>>> 0f4fda22 (Update libretro.c)
void FCEU_ResetPalette(void);
<<<<<<< HEAD
/* 64 colours as 0xRRGGBB to use instead of the game's own, or NULL. */
void FCEU_SetUserPalette(const unsigned *colors);
=======
=======
extern int ipalette;
>>>>>>> d2cd9a3 (Updates)

void FCEU_ResetPalette(void);
>>>>>>> 7ae1c016 (Update libretro.c)
void FCEU_LoadGamePalette(void);

#endif
