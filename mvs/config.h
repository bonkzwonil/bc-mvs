/* config.h: GNU bc 1.08.2 on MVS 3.8j, GCC 3.2.3 + PDPCLIB.
   Written by hand, there is no configure run on MVS.

   MVS port by: Mathias Menzel-Nielsen

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful, but
   WITHOUT ANY WARRANTY; see the file COPYING for details.  */

#ifndef BC_CONFIG_H
#define BC_CONFIG_H

#define PACKAGE "bc"
#define VERSION "1.08.2 (MVS 3.8j port)"
#define PACKAGE_VERSION VERSION
#define BC_COPYRIGHT \
 "Copyright 1991-1994, 1997, 1998, 2000, 2004, 2006, 2008, " \
 "2012-2018, 2024 Free Software Foundation, Inc."
#define DC_VERSION "dc is not part of this port"

#define STDC_HEADERS 1
#define HAVE_LIMITS_H 1
#define HAVE_STDARG_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRING_H 1
#define HAVE_VPRINTF 1
#define BC_OWN_GETOPT 1     /* the one in lib, also where libc has it */

#ifdef __MVS__
/* Linkage editor names: 8 characters, no upper/lower case. */
#include "mvsnames.h"

/* What PDPCLIB (plain C89) does not have: see member MVS. */
#include <stddef.h>
#include <limits.h>
#undef  USHRT_MAX           /* PDPCLIB has a cast in it, #if cannot */
#define USHRT_MAX 65535
#include <stdio.h>
#define YY_NO_UNISTD_H 1
#define snprintf mvssnprf
#define strdup   mvsstrdp
#define random   mvsrandm
#define srandom  srand
#define isatty(fd) 0        /* a batch job; PARM='-i' for a terminal */
#define fileno(f)  0
int mvssnprf (char *buf, size_t size, const char *format, ...);
char *mvsstrdp (const char *str);
long mvsrandm (void);
int mvsinput (FILE *file, char *buf, int max);
#else
#define HAVE_UNISTD_H 1
#endif

#endif
