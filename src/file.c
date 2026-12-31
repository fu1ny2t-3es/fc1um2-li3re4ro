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

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include <string/stdstring.h>
#include <file/file_path.h>
#include <streams/file_stream.h>

#include "fceu-types.h"
#include "fceu.h"
#include "file.h"
#include "fceu-endian.h"
<<<<<<< HEAD
=======
#include "fceu-memory.h"
#include "driver.h"
#include "general.h"

<<<<<<< HEAD
static MEMWRAP *MakeMemWrap(RFILE *tz)
{
   MEMWRAP *tmp = NULL;
   int64_t fsize;

   filestream_seek(tz, 0, RETRO_VFS_SEEK_POSITION_END);
   fsize = filestream_tell(tz);
   filestream_seek(tz, 0, RETRO_VFS_SEEK_POSITION_START);
   /* filestream_tell may return -1 on failure; reject before passing the
    * value (cast to a huge unsigned size) to malloc. */
   if (fsize < 0)
      return NULL;

   if (!(tmp = (MEMWRAP*)FCEU_malloc(sizeof(MEMWRAP))))
      return NULL;
   tmp->location = 0;
   tmp->size     = (size_t)fsize;

   if (tmp->size && !(tmp->data_int = (uint8_t*)FCEU_malloc(tmp->size)))
   {
      free(tmp);
      tmp = NULL;
      return NULL;
   }

   if (tmp->size)
      filestream_read(tz, tmp->data_int, tmp->size);
   tmp->data = tmp->data_int;

   return tmp;
}

static MEMWRAP *MakeMemWrapBuffer(const uint8_t *buffer, size_t bufsize)
{
   MEMWRAP *tmp = (MEMWRAP*)FCEU_malloc(sizeof(MEMWRAP));

   if (!tmp)
      return NULL;

   tmp->location = 0;
   tmp->size     = bufsize;
   tmp->data_int = NULL;
   tmp->data     = buffer;

   return tmp;
}
>>>>>>> 55d09626 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)

FCEUFILE * FCEU_fopen(const char *path, const uint8_t *buffer, size_t bufsize)
{
   int64_t size     = (int64_t)bufsize;
   RFILE *stream    = NULL;
   FCEUFILE *fceufp = NULL;

   if (!buffer)
   {
      if (!string_is_empty(path) && path_is_valid(path))
         stream = filestream_open(path,
               RETRO_VFS_FILE_ACCESS_READ,
               RETRO_VFS_FILE_ACCESS_HINT_NONE);
      if (!stream)
         return NULL;
<<<<<<< HEAD
      size = filestream_get_size(stream);
   }

   if (size >= 0 && size <= 0x7FFFFFFF)
      fceufp = (FCEUFILE*)malloc(sizeof(FCEUFILE));
   if (!fceufp)
   {
      if (stream)
         filestream_close(stream);
      return NULL;
   }

   fceufp->stream   = stream;
   fceufp->data     = buffer;
   fceufp->size     = (uint32_t)size;
   fceufp->location = 0;
=======
      }

      fceufp->fp = MakeMemWrap(t);
      filestream_close(t);
      if (!fceufp->fp)
      {
         free(fceufp);
         return NULL;
      }
=======
static MEMWRAP *MakeMemWrap(RFILE *tz) {
	MEMWRAP *tmp = NULL;

	if (!(tmp = (MEMWRAP *)FCEU_malloc(sizeof(MEMWRAP)))) {
		goto doret;
   }
	tmp->location = 0;

	filestream_seek(tz, 0, RETRO_VFS_SEEK_POSITION_END);
	tmp->size = filestream_tell(tz);
	filestream_seek(tz, 0, RETRO_VFS_SEEK_POSITION_START);

	if (!(tmp->data_int = (uint8 *)FCEU_malloc(tmp->size))) {
		free(tmp);
		tmp = NULL;
		goto doret;
	}

	filestream_read(tz, tmp->data_int, tmp->size);
	tmp->data = tmp->data_int;

doret:
	return tmp;
}

static MEMWRAP *MakeMemWrapBuffer(const uint8 *buffer, size_t bufsize) {
	MEMWRAP *tmp = (MEMWRAP *)FCEU_malloc(sizeof(MEMWRAP));

	if (!tmp) {
		return NULL;
   }

	tmp->location = 0;
	tmp->size = bufsize;
	tmp->data_int = NULL;
	tmp->data = buffer;

	return tmp;
}

FCEUFILE *FCEU_fopen(const char *path, const uint8 *buffer, size_t bufsize) {
	FCEUFILE *fceufp = (FCEUFILE *)malloc(sizeof(FCEUFILE));
   RFILE *t = NULL;

   if (!fceufp) {
      return NULL;
   }

	if (buffer) {
		fceufp->fp = MakeMemWrapBuffer(buffer, bufsize);
      if (!fceufp->fp) {
         free(fceufp);
         return NULL;
      }
      return fceufp;
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
   }

   if (!string_is_empty(path) && path_is_valid(path)) {
	  t = filestream_open(path, RETRO_VFS_FILE_ACCESS_READ, RETRO_VFS_FILE_ACCESS_HINT_NONE);
   }

   if (!t) {
	  free(fceufp);
	  return NULL;
   }

   fceufp->fp = MakeMemWrap(t);
   filestream_close(t);

>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
   return fceufp;
}

<<<<<<< HEAD
int FCEU_fclose(FCEUFILE *fp)
{
   if (!fp)
      return 0;

   if (fp->stream)
      filestream_close(fp->stream);
   free(fp);

   return 1;
}

static uint32_t ReadBytes(void *ptr, uint32_t len, FCEUFILE *fp)
{
   if (len > fp->size - fp->location)
      len = fp->size - fp->location;

   if (fp->stream)
   {
      int64_t got = len ? filestream_read(fp->stream, ptr, len) : 0;
      len = got > 0 ? (uint32_t)got : 0;
   }
   else if (len)
      memcpy(ptr, fp->data + fp->location, len);

<<<<<<< HEAD
   fp->location += len;
   return len;
=======
   free(fp);
   fp = NULL;

   return 1;
>>>>>>> 55d09626 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

uint64_t FCEU_fread(void *ptr, size_t element_size, size_t nmemb, FCEUFILE *fp)
{
   return ReadBytes(ptr, (uint32_t)(nmemb * element_size), fp) / element_size;
}

uint8_t *FCEU_ReadChip(FCEUFILE *fp, uint32_t size, uint32_t chip, uint32_t *got)
{
   uint8_t *data = (uint8_t*)malloc(chip);

   if (!data)
   {
<<<<<<< HEAD
      FCEU_PrintError("Error allocating memory!");
      return NULL;
   }
   *got = ReadBytes(data, size, fp);
   memset(data + *got, 0xFF, chip - *got);
   return data;
=======
      int64_t ak = fp->fp->size - fp->fp->location;

      memcpy((uint8_t*)ptr, fp->fp->data + fp->fp->location, ak);

      fp->fp->location = fp->fp->size;

      return (ak / element_size);
=======
int FCEU_fclose(FCEUFILE *fp) {
	if (!fp) {
		return 0;
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
   }

	if (fp->fp) {
		if (fp->fp->data_int) {
			free(fp->fp->data_int);
      }
		fp->fp->data_int = NULL;

		free(fp->fp);
	}
	fp->fp = NULL;

	free(fp);
	fp = NULL;

	return 1;
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

<<<<<<< HEAD
int FCEU_fseek(FCEUFILE *fp, long offset, int whence)
{
   int64_t target = offset;

   if (whence == SEEK_CUR)
      target += fp->location;
   else if (target >= fp->size)
      return -1;

<<<<<<< HEAD
   if (target < 0 || target > fp->size)
      return -1;
   if (fp->stream && filestream_seek(fp->stream, target,
            RETRO_VFS_SEEK_POSITION_START) < 0)
      return -1;

   fp->location = (uint32_t)target;
   return 0;
=======
         fp->fp->location += offset;
         break;
=======
uint64 FCEU_fread(void *ptr, size_t element_size, size_t nmemb, FCEUFILE *fp) {
	uint32_t total = nmemb * element_size;

	if (fp->fp->location >= fp->fp->size) {
		return 0;
>>>>>>> b490c0c5 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
   }

	if ((fp->fp->location + total) > fp->fp->size) {
		int64_t ak = fp->fp->size - fp->fp->location;

		memcpy((uint8_t *)ptr, fp->fp->data + fp->fp->location, ak);
		fp->fp->location = fp->fp->size;
		return (ak / element_size);
	}

	memcpy((uint8_t *)ptr, fp->fp->data + fp->fp->location, total);
	fp->fp->location += total;
	return nmemb;
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

<<<<<<< HEAD
int FCEU_read32le(uint32_t *Bufo, FCEUFILE *fp)
{
   uint8_t bytes[4];

   if (ReadBytes(bytes, 4, fp) != 4)
      return 0;

   *Bufo = FCEU_de32lsb(bytes);
   return 1;
=======
int FCEU_fseek(FCEUFILE *fp, long offset, int whence) {
	switch (whence) {
	case SEEK_SET:
		if (offset >= fp->fp->size) {
			return -1;
      }
		fp->fp->location = offset;
		break;
	case SEEK_CUR:
		if ((offset + fp->fp->location) > fp->fp->size) {
			return -1;
      }
		fp->fp->location += offset;
		break;
	}
	return 0;
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

<<<<<<< HEAD
int FCEU_fgetc(FCEUFILE *fp)
{
   uint8_t byte;
   return ReadBytes(&byte, 1, fp) ? byte : EOF;
=======
int FCEU_read32le(uint32 *Bufo, FCEUFILE *fp) {
	if ((fp->fp->location + 4) > fp->fp->size) {
		return 0;
   }
	*Bufo = FCEU_de32lsb(fp->fp->data + fp->fp->location);
	fp->fp->location += 4;
	return 1;
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}

<<<<<<< HEAD
<<<<<<< HEAD
uint64_t FCEU_ftell(FCEUFILE *fp)
{
   return fp->location;
}

uint64_t FCEU_fgetsize(FCEUFILE *fp)
=======
uint64 FCEU_fgetsize(FCEUFILE *fp)
>>>>>>> 09aa6a76 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
{
<<<<<<< HEAD
   return fp->size;
=======
   return fp->fp->size;
=======
int FCEU_fgetc(FCEUFILE *fp) {
	if (fp->fp->location < fp->fp->size) {
		return fp->fp->data[fp->fp->location++];
   }
	return EOF;
}

uint64 FCEU_ftell(FCEUFILE *fp) {
	return fp->fp->location;
}

uint64 FCEU_fgetsize(FCEUFILE *fp) {
	return fp->fp->size;
>>>>>>> 8bf4e730 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
>>>>>>> 205e0222 (Change PLATFORM_SUPPORTS_ references to FRONTEND_SUPPORTS_)
}
