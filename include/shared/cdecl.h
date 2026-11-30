#ifndef CDECL_HEADER_FILE
#define CDECL_HEADER_FILE

/*
 * Macros for the standard C calling convention.
 * Declare every NASM routine called from C like this:
 *
 *   int PRE_CDECL func_name(args) POST_CDECL;
 */

#if defined(__GNUC__)
#  define PRE_CDECL
#  define POST_CDECL __attribute__((cdecl))
#else
#  define PRE_CDECL __cdecl
#  define POST_CDECL
#endif

#endif