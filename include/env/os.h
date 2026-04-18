#ifndef __INCLUDE_ENV_OS_H__
#define __INCLUDE_ENV_OS_H__

/**
 * @file os.h
 * @brief Operating system detection.
 */

#ifdef __OS_WIN__
#undef __OS_WIN__
#endif

#ifdef __OS_LINUX__
#undef __OS_LINUX__
#endif

#ifdef __OS_APPLE__
#undef __OS_APPLE__
#endif

#ifdef __OS_ANDROID__
#undef __OS_ANDROID__
#endif

#ifdef __OS_BSD__
#undef __OS_BSD__
#endif

#ifdef __OS_CYGWIN__
#undef __OS_CYGWIN__
#endif

#ifdef __OS_UNIX__
#undef __OS_UNIX__
#endif

#ifdef __OS_POSIX__
#undef __OS_POSIX__
#endif

#ifdef __OS_UNKNOWN__
#undef __OS_UNKNOWN__
#endif

/**
 * Windows (32-bit and 64-bit)
 * - Detects Windows operating system using compiler predefined macros.
 * - Defines normalized macros for Windows OS types.
 */
#if defined(_WIN32) || defined(_WIN64) || defined(__WIN32__) || defined(__WINDOWS__)
#define __OS_WIN__ 1

/**
 * Android (report Linux as well)
 * - Detects Android operating system using compiler predefined macros.
 * - Defines normalized macros for Android OS types.
 */
#elif defined(__ANDROID__)
#define __OS_ANDROID__ 1
#define __OS_LINUX__ 1
#define __OS_UNIX__ 1

/**
 * Linux
 * - Detects Linux operating system using compiler predefined macros.
 * - Defines normalized macros for Linux OS types.
 */
#elif defined(__linux__) || defined(__linux)
#define __OS_LINUX__ 1
#define __OS_UNIX__ 1

/**
 * macOS / Apple
 * - Detects macOS operating system using compiler predefined macros.
 * - Defines normalized macros for macOS / Apple OS types.
 */
#elif defined(__APPLE__) && defined(__MACH__)
#define __OS_APPLE__ 1
#define __OS_UNIX__ 1

/**
 * Cygwin (POSIX on Windows)
 * - Detects Cygwin operating system using compiler predefined macros.
 * - Defines normalized macros for Cygwin OS types.
 */
#elif defined(__CYGWIN__)
#define __OS_CYGWIN__ 1
#define __OS_WIN__ 1

/**
 * BSDs
 * - Detects BSD operating systems using compiler predefined macros.
 * - Defines normalized macros for BSD OS types.
 */
#elif defined(__FreeBSD__) || defined(__NetBSD__) || defined(__OpenBSD__) || defined(__bsdi__)
#define __OS_BSD__ 1
#define __OS_UNIX__ 1

/**
 * Generic Unix fallback
 * - Detects generic Unix operating systems using compiler predefined macros.
 */
#elif defined(__unix__) || defined(__unix)
#define __OS_UNIX__ 1

/* Unknown */
#else
#define __OS_UNKNOWN__ 1
#endif

/* POSIX-like indicator for Linux, macOS, BSD, Android, Cygwin, generic Unix */
#if defined(__OS_LINUX__) || defined(__OS_APPLE__) || defined(__OS_BSD__) || defined(__OS_ANDROID__) || defined(__OS_CYGWIN__) || defined(__OS_UNIX__)
#define __OS_POSIX__ 1
#endif

// --
#if !defined(__OS_WIN__)
#define __OS_WIN__ 0
#endif

#if !defined(__OS_LINUX__)
#define __OS_LINUX__ 0
#endif

#if !defined(__OS_APPLE__)
#define __OS_APPLE__ 0
#endif

#if !defined(__OS_ANDROID__)
#define __OS_ANDROID__ 0
#endif

#if !defined(__OS_BSD__)
#define __OS_BSD__ 0
#endif

#if !defined(__OS_CYGWIN__)
#define __OS_CYGWIN__ 0
#endif

#if !defined(__OS_UNIX__)
#define __OS_UNIX__ 0
#endif

#if !defined(__OS_POSIX__)
#define __OS_POSIX__ 0
#endif

#if !defined(__OS_UNKNOWN__)
#define __OS_UNKNOWN__ 0
#endif
#endif