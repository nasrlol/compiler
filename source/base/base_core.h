#ifndef BASE_CORE_H
#define BASE_CORE_H

//- compiler definitions
#if defined(_MSC_VER)
#define COMPILER_MSVC 1
#elif defined(__clang__)
#define COMPILER_CLANG 1
#elif defined(__GNUC__)
#define COMPILER_GCC 1
#else
#error Unsupported compiler
#endif

//- architecture definitions

#if defined(__arm__) || defined(__aarch64__) || defined(_M_ARM64)
#define ARCH_ARM 1
#elif defined(__x86_64__) || defined(_M_X64)
#define ARCH_x86_64 1
#elif defined(__i386__) || defined(_M_IX86)
#define ARCH_X86 1
#endif

#ifndef COMPILER_MSVC
#define COMPILER_MSVC 0
#endif
#ifndef COMPILER_CLANG
#define COMPILER_CLANG 0
#endif
#ifndef COMPILER_GCC
#define COMPILER_GCC 0
#endif
#ifndef ARCH_ARM
#define ARCH_ARM 0
#endif
#ifndef ARCH_x86_64
#define ARCH_x86_64 0
#endif
#ifndef ARCH_X86
#define ARCH_X86 0
#endif

//- compiler definitions

//- core stuff

/* assert an expression and output the file and the line */
#define internal static
#define global_variable static
#define local_persist static

#define arena_align (2 * sizeof(void *))

#define roundup_4(n) (((n) + 3) & -4)

#define min(a, b) (((a) < (b)) ? (a) : (b))
#define max(a, b) (((a) > (b)) ? (a) : (b))
#define clamp(value, low, high) min(max((value), (low)), (high))
#define array_count(array) (sizeof(array) / sizeof((array)[0]))

#define unused(x) (void)(x)
#define Nil 0

#define Deprecated [[deprecated]]

//- breakpoints
#if COMPILER_MSVC
#include <intrin.h>
#define breakpoint() __debugbreak()
#define trap() __fastfail(0)
#elif COMPILER_CLANG
#define breakpoint() __builtin_debugtrap()
#define trap() __builtin_trap()
#elif ARCH_ARM
#define breakpoint() __asm__ volatile("brk #0")
#define trap() __builtin_trap()
#else
#define breakpoint() __asm__ volatile("int3")
#define trap() __builtin_trap()
#endif

#define mem_cpy(dest, src, len) memcpy((dest), (src), (len))
#define mem_set(dest, val, len) memset((dest), (val), (len))
#define mem_set_zero(dest, len) memset((dest), (0), (len))
#define mem_move(dest, src, len) memmove((dest), (src), (len))

#if COMPILER_MSVC
#pragma section("read_only", read)
#define ReadOnly __declspec(allocate("read_only"))
#elif COMPILER_GCC || COMPILER_CLANG

#if PLATFORM_APPLE
#define ReadOnly __attribute__((section("__TEXT,__const")))
#else
#define ReadOnly __attribute__((section(".const")))
#endif

#endif

//- stdlib

#define fmt(buffer, size, fmt, ...) snprintf(buffer, size, fmt, __VA_ARGS__)


//- types

typedef uint64_t u64;
typedef uint32_t u32;
typedef uint16_t u16;
typedef uint8_t  u8;

typedef int8_t  s8;
typedef int16_t s16;

typedef int32_t s32;
typedef int64_t s64;

typedef float  f32;
typedef double f64;

typedef s32 b32;
typedef s16 b16;
typedef s8  b8;

typedef uintptr_t umm;
typedef intptr_t  smm;

//- disable certain msvc errors
#if COMPILER_MSVC
#pragma warning(disable : 6246) // disable the same name within a certain scope
#endif


#if 0
// TODO: to_str8 using format specifiers

typedef struct LogList LogList;
struct LogList {
	cstring *root;
	cstring *current;
};

#define log_push(list, log)
#define log_pop(list)
#define log_remove(list, log)

#define log_log_list(list)

#endif

#if COMPILER_GCC
#define BASE_FORCE_TAIL [[gnu::musttail]]
#endif

#define assert_true(expression)   \
do {                     \
if(!(expression)) { \
breakpoint();    \
trap();          \
}                    \
} while (0)

// NOTE: apparantly in macros this strinifys whataever you put after the #
#define assert_log(expression, ...)                                                \
do {                                                                          \
if(!(expression)) {                                                      \
log_info("%s | %s:%d: %s", __FUNCTION__, __FILE__, __LINE__, #expression); \
log_info(__VA_ARGS__);                                                     \
assert_true(false);                                                        \
}                                                                         \
} while (0)


#define to_int(value) (value - '0')

#endif
