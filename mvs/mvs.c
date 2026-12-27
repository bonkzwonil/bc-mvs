/* mvs.c: the library functions GNU bc needs and PDPCLIB lacks, and
   the input routine of the scanner.  Used on MVS only.

   MVS port by: Mathias Menzel-Nielsen

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful, but
   WITHOUT ANY WARRANTY; see the file COPYING for details.  */


#include "config.h"

#ifdef __MVS__
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

/* snprintf for the formats bc uses: %d %ld %1d %c %s %% */
int
mvssnprf (char *buf, size_t size, const char *format, ...)
{
  va_list args;
  const char *f, *s;
  char num[24];
  size_t len = 0;
  int is_long;

  va_start (args, format);
  for (f = format; *f; f++)
    {
      num[1] = 0;
      s = num;
      if (*f != '%')
        num[0] = *f;
      else
        {
          is_long = 0;
          for (f++; *f == '1' || *f == 'l'; f++)
            if (*f == 'l') is_long = 1;
          switch (*f)
            {
            case 'd':
              sprintf (num, "%ld", is_long ? va_arg (args, long)
                                           : (long) va_arg (args, int));
              break;
            case 'c': num[0] = (char) va_arg (args, int); break;
            case 's': s = va_arg (args, const char *); break;
            case '%': num[0] = '%'; break;
            default:
              fprintf (stderr, "mvssnprf: format %s\n", format);
              exit (EXIT_FAILURE);
            }
        }
      for (; *s; s++, len++)
        if (len + 1 < size) buf[len] = *s;
    }
  va_end (args);
  if (size > 0) buf[len < size ? len : size - 1] = 0;
  return (int) len;
}

char *
mvsstrdp (const char *str)
{
  char *copy = malloc (strlen (str) + 1);
  if (copy != NULL) strcpy (copy, str);
  return copy;
}

/* rand() has only 15 bits. */
long
mvsrandm (void)
{
  long high = rand ();
  return (high << 15) | rand ();
}

/* One line at a time, so that read() and a terminal work.  The square
   brackets, bar and caret arrive with different codes, depending on the
   code page of the terminal or card reader: accept both. */
int
mvsinput (FILE *file, char *buf, int max)
{
  int c = 0, n = 0;

  while (n < max && c != '\n' && (c = getc (file)) != EOF)
    {
      switch (c)
        {
        case 0x6A: c = '|'; break;
        case 0xB0: c = '^'; break;
        case 0xBA: c = '['; break;
        case 0xBB: c = ']'; break;
        }
      buf[n++] = (char) c;
    }
  return n;
}
#endif
