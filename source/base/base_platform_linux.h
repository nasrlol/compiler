#ifndef BASE_PLATFORM_LINUX_H
#define BASE_PLATFORM_LINUX_H

//- Types


typedef void(LibSym)(void *);


typedef struct LibrarySymbols LibrarySymbols;
struct LibrarySymbols {
	LibSym *current_sym;
	LibSym *next_sym;
	LibSym *previous_sym;
};

typedef struct SharedLibrary SharedLibrary;
struct SharedLibrary {
	void           *mem;
	cstring         name;
	LibrarySymbols *symbols;
};

typedef struct Directory Directory;
struct Directory {
	String8List *file_names;
};

#define library_load(arena, path) linux_load_shared_library(arena, path)
// #define PlatformGetCurrentTime(format) linux_get_current_time(format)
#define library_proc_load(library, name) linux_shared_library_get_proc_from_name(library, name)
#define library_close(library) linux_shared_library_close(library)

//- Shared libraries
internal void *linux_shared_library_get_proc_from_name(SharedLibrary *library, const char *name);
internal SharedLibrary linux_load_shared_library(Arena *arena, String8 path);
internal int   linux_shared_library_close(SharedLibrary *library);

internal String8 linux_get_env(const char *var);

//- File I/O
internal b32          linux_file_write(String8 data, String8 path);
internal String8      linux_file_load(Arena *arena, String8 path);
internal b32          linux_file_exists(Arena *arena, String8 path);
internal b32          linux_delete_file(Arena *arena, String8 path);
internal b32          linux_relative_path(Arena *arena, String8 *path);
internal String8      linux_read_self(Arena *arena);
internal String8List *linux_open_dir(Arena *arena,
									 String8  *path); // TODO: change the return value

internal s64  linux_read(int fd, const void *buf, u64 count);
internal void linux_os_exit() __attribute__((noreturn));

internal s64  linux_log(int fd, const void *buf, u64 count);
internal void linux_log_with_args(const char *format, ...);
internal void linux_log_with_args_nl(const char *format, ...);


#define file_load(arena, path) linux_file_load(arena, path)
#define file_write(data, path) linux_file_write(data, path)
#define file_exists(arena,  path) linux_file_exists(arena, path)
#define open_dir(arena, path) linux_open_dir(arena, path)
#define read_self(arena) linux_read_self(arena)
#define file_delete(arena, path) linux_delete_file(arena, path)

#define LogBacktrace   signal(SIGSEGV, linux_sig_handler); signal(SIGTRAP, linux_sig_handler)



#if DEBUG
#define os_exit(code) _exit(code)
#define log_info(...) linux_log_with_args(__VA_ARGS__)
#define log_str8(message) log_info(Str8Fmt, str8_arg(message))
#else
#define os_exit(code) unused(code)
#define log_info(...) ((void)0)
#define log_str8(message) ((void)0)
#endif

//- Entrypoint

// variadic so it replaced different params

#define ENTRYPOINT_1(unused) int main(void)
#define ENTRYPOINT_2(argc, args) int main(int argc, char **args)

#define ENTRYPOINT_PICK(_1, _2, NAME, ...) NAME
#define ENTRYPOINT(...) ENTRYPOINT_PICK(__VA_ARGS__, ENTRYPOINT_2, ENTRYPOINT_1, )(__VA_ARGS__)

#endif
