// What the build of libtiff finds out about a computer.
#pragma once

#include "tiffconf.h"
#include <inttypes.h>

#define DEFER_STRILE_LOAD 1
#define HAVE_ASSERT_H 1
#define HAVE_FCNTL_H 1
#define HAVE_SYS_TYPES_H 1
#define SIZEOF_SIZE_T __SIZEOF_SIZE_T__
#define STRIP_SIZE_DEFAULT 8192
#define TIFF_MAX_DIR_COUNT 1048576
#define WORDS_BIGENDIAN 0

#ifdef _WIN32
#define HAVE_IO_H 1
#else
#define HAVE_FSEEKO 1
#define HAVE_STRINGS_H 1
#define HAVE_UNISTD_H 1
#endif

#define TIFF_SIZE_FORMAT "zu"
#if __SIZEOF_SIZE_T__ == 8
#define TIFF_SSIZE_FORMAT PRId64
#else
#define TIFF_SSIZE_FORMAT "td"
#endif
