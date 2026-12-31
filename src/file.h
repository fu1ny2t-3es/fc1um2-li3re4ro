#ifndef _FCEU_FILE_H
#define _FCEU_FILE_H

<<<<<<< HEAD
#include <streams/file_stream.h>

#include "fceu-types.h"

/* A file as it is read, or one the frontend has in memory, which is only
 * borrowed. */
typedef struct {
   RFILE *stream;
   const uint8_t *data;
   uint32_t size;
   uint32_t location;
} FCEUFILE;

/* Room for 'chip' bytes, of which 'size' come from the file, or as many as
 * it has. The rest reads as open bus. */
uint8_t *FCEU_ReadChip(FCEUFILE *fp, uint32_t size, uint32_t chip, uint32_t *got);

=======
#include <stdlib.h>

typedef struct {
<<<<<<< HEAD
   uint8_t *data_int;
   const uint8_t *data;
   uint32_t size;
   uint32_t location;
=======
	uint8 *data_int;
	const uint8 *data;
	uint32 size;
	uint32 location;
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
} MEMWRAP;

typedef struct {
	MEMWRAP *fp;
} FCEUFILE;

<<<<<<< HEAD
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
FCEUFILE *FCEU_fopen(const char *path, const uint8_t *buffer, size_t bufsize);
int FCEU_fclose(FCEUFILE*);
uint64_t FCEU_fread(void *ptr, size_t size, size_t nmemb, FCEUFILE*);
int FCEU_fseek(FCEUFILE*, long offset, int whence);
<<<<<<< HEAD
uint64_t FCEU_ftell(FCEUFILE*);
int FCEU_read32le(uint32_t *Bufo, FCEUFILE*);
=======
int FCEU_read32le(uint32 *Bufo, FCEUFILE*);
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
int FCEU_fgetc(FCEUFILE*);
uint64_t FCEU_fgetsize(FCEUFILE*);
=======
FCEUFILE *FCEU_fopen(const char *path, const uint8 *buffer, size_t bufsize);
int FCEU_fclose(FCEUFILE *);
uint64 FCEU_fread(void *ptr, size_t size, size_t nmemb, FCEUFILE *);
int FCEU_fseek(FCEUFILE *, long offset, int whence);
uint64 FCEU_ftell(FCEUFILE *);
int FCEU_read32le(uint32 *Bufo, FCEUFILE *);
int FCEU_fgetc(FCEUFILE *);
uint64 FCEU_fgetsize(FCEUFILE *);
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

#endif
