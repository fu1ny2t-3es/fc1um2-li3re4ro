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
>>>>>>> 29d840dc (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
void FCEU_ResetPalette(void);
<<<<<<< HEAD
/* 64 colours as 0xRRGGBB to use instead of the game's own, or NULL. */
void FCEU_SetUserPalette(const unsigned *colors);
=======
=======
extern int ipalette;
>>>>>>> 81ca407 (Updates)

void FCEU_ResetPalette(void);
>>>>>>> 271f2d30 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
void FCEU_LoadGamePalette(void);

#endif
