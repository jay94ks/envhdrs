# envhdrs — environment detection headers

Small header-only helpers to detect target operating system and CPU architecture at compile time.

## Header Files
- `include/env/os.h` — Normalized OS detection macros (Windows, Linux, macOS, Android, BSD, Cygwin, generic Unix, POSIX flag, unknown).
- `include/env/arch.h` — CPU architecture, endianness and bit-width detection (x86, ARM, PPC, MIPS, 32/64-bit, LE/BE).

## Purpose
These headers provide simple compile-time macros that normalize common predefined compiler macros into a small, consistent set you can test with `#if` without needing `defined(...)` checks. Unset macros are defined to `0` so checks like `#if __OS_LINUX__` are safe.

## Key macros

### os.h
- __OS_WIN__        — Windows (0/1)
- __OS_LINUX__      — Linux (0/1)
- __OS_APPLE__      — macOS / Apple (0/1)
- __OS_ANDROID__    — Android (0/1)
- __OS_BSD__        — BSD family (0/1)
- __OS_CYGWIN__     — Cygwin on Windows (0/1)
- __OS_UNIX__       — Generic Unix-like (0/1)
- __OS_POSIX__      — POSIX-like (0/1)
- __OS_UNKNOWN__    — Unknown/other (0/1)

### arch.h
- __ARCH_X86_32__   — 32-bit x86 (0/1)
- __ARCH_X86_64__   — 64-bit x86 (0/1)
- __ARCH_ARM_32__   — 32-bit ARM (0/1)
- __ARCH_ARM_64__   — 64-bit ARM (0/1)
- __ARCH_PPC__      — PowerPC (0/1)
- __ARCH_MIPS__     — MIPS (0/1)
- __ARCH_ENV_LE__   — Little-endian (0/1)
- __ARCH_ENV_BE__   — Big-endian (0/1)
- __ARCH_BITS__     — 32 or 64
- __ARCH_BITS_32__  — 32-bit indicator (0/1)
- __ARCH_BITS_64__  — 64-bit indicator (0/1)

## Usage examples

Include and check OS:
```cpp
#include <env/os.h>

#if __OS_LINUX__
    /* Linux-specific code */
#elif __OS_WIN__
    /* Windows-specific code */
#endif
```

Include and check architecture:
```cpp
#include <env/arch.h>

#if __ARCH_X86_64__
    /* x86_64 optimized code */
#endif

#if __ARCH_ENV_LE__
    /* Little-endian handling */
#endif
```

Combined example:
```cpp
#include <env/os.h>
#include <env/arch.h>

#if __OS_ANDROID__ && __ARCH_ARM_64__
    /* Android on AArch64 */
#endif
```

## Notes
- All macros are normalized to either `1` when detected or `0` as a fallback to simplify conditionals.
- Headers are compile-time only; no runtime dependencies.
- Ensure `include/` is on your compiler include path (e.g., `-I envhdrs/include`).

### Simple-way to use my library
Instead of installing my library as a system library, 
I recommend using a static library with `CMakeLists`.

```
add_subdirectory(path/to/envhdrs)
target_link_libraries(your_project PRIVATE envhdrs)
```

## License
MIT — see [LICENSE](LICENSE).