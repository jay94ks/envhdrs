#ifndef __INCLUDE_ENV_ARCH_H__
#define __INCLUDE_ENV_ARCH_H__

/**
 * Architecture detection.
 * - Checks common compiler predefined macros to identify the CPU architecture being targeted:
 *      - x86_64: __x86_64__, __amd64__, _M_X64
 *      - x86 (32-bit): __i386__, __i486__, __i586__, _M_IX86
 *      - ARM 64-bit: __aarch64__
 *      - ARM 32-bit: __arm__, __thumb__, __ARM_ARCH_7__
 *      - PowerPC: __powerpc__, __ppc__
 *      - MIPS: __mips__
 */
#if defined(__x86_64__) || defined(__amd64__) || defined(_M_X64)
#define __ARCH_X86_64__ 1
#elif defined(__i386__) || defined(__i486__) || defined(__i586__) || defined(_M_IX86)
#define __ARCH_X86_32__ 1
#elif defined(__aarch64__)
#define __ARCH_ARM_64__ 1
#elif defined(__arm__) || defined(__thumb__) || defined(__ARM_ARCH_7__)
#define __ARCH_ARM_32__ 1
#elif defined(__powerpc__) || defined(__ppc__)
#define __ARCH_PPC__ 1
#elif defined(__mips__)
#define __ARCH_MIPS__ 1
#endif

/**
 * Fallback zeroing for undefined architectures.
 * - For each supported architecture macro, if it was not defined by the detection step, it is
 *    explicitly defined to 0. This normalizes usage so code can safely test e.g. `#if __ARCH_X86_64__`
 *    without needing additional defined() checks.
 *    - __ARCH_X86_32__
 *    - __ARCH_X86_64__
 *    - __ARCH_ARM_64__
 *    - __ARCH_ARM_32__
 *    - __ARCH_PPC__
 *    - __ARCH_MIPS__
 */
#ifndef __ARCH_X86_32__
#define __ARCH_X86_32__ 0
#endif

#ifndef __ARCH_X86_64__
#define __ARCH_X86_64__ 0
#endif

#ifndef __ARCH_ARM_64__
#define __ARCH_ARM_64__ 0
#endif

#ifndef __ARCH_ARM_32__
#define __ARCH_ARM_32__ 0
#endif

#ifndef __ARCH_PPC__
#define __ARCH_PPC__ 0
#endif

#ifndef __ARCH_MIPS__
#define __ARCH_MIPS__ 0
#endif

/**
 * Endianness detection.
 * - Uses compiler-provided byte-order macros (when available) to determine target endianness.
 * - If the byte order indicates little-endian, sets:
 *       __ARCH_ENV_LE__ = 1 and __ARCH_ENV_BE__ = 0
 *   otherwise sets:
 *       __ARCH_ENV_LE__ = 0 and __ARCH_ENV_BE__ = 1
 */
#if defined(__ORDER_LITTLE_ENDIAN__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#define __ARCH_ENV_LE__     1
#define __ARCH_ENV_BE__     0
#else
#define __ARCH_ENV_LE__     0
#define __ARCH_ENV_BE__     1
#endif

/**
 * Bit-width determination.
 * - Infers 64-bit vs 32-bit target from the detected architecture:
 *    - If a 64-bit architecture macro is set (x86_64 or ARM64), defines:
 *          __ARCH_BITS__    = 64
 *          __ARCH_BITS_64__ = 1
 *          __ARCH_BITS_32__ = 0
 *    - Otherwise assumes 32-bit and defines:
 *          __ARCH_BITS__    = 32
 *          __ARCH_BITS_64__ = 0
 *          __ARCH_BITS_32__ = 1
 */
#if __ARCH_X86_64__ || __ARCH_ARM_64__
#define __ARCH_BITS__       64
#define __ARCH_BITS_64__    1
#define __ARCH_BITS_32__    0
#else
#define __ARCH_BITS__       32
#define __ARCH_BITS_64__    0
#define __ARCH_BITS_32__    1
#endif

#endif
