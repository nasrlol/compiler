#ifndef BASE_PLATFORM_WIN32_H
#define BASE_PLATFORM_WIN32_H

#define STDIN 0
#define STDOUT 1
#define STDERR 2


#if COMPILER_MSVC
#define PRINTF_FMT  _Printf_format_string_
#define PRINTF_FUNC(fmt_idx, arg_idx)
#else
#define PRINTF_FMT
#define PRINTF_FUNC(fmt_idx, arg_idx) __attribute__((format(printf, fmt_idx, arg_idx)))
#endif

internal void                 *win32_load_library();
internal void                 win32_library_get_proc();
internal b32                  win32_file_exists(u8 *path);
internal b32                  win32_file_write(String8 data, String8 path);
internal String8              win32_file_load(Arena *arena, String8 file);
internal String8List          win32_open_dir(Arena *arena, String8 *original_path); // TODO: ...
internal b32                  win32_os_exit();
internal void                 win32_handle_error(Arena *arena, DWORD error);
internal u64                  safe_truncate_64(u64 value);
internal void                 win32_log(String8List messages);
internal void                 win32_logf(PRINTF_FMT const char *fmt,...) PRINTF_FUNC(1, 2);
internal void                 print(__VA_ARGS__);
internal void                 print(Str8Fmt, str8_arg(message));

#define file_load(arena, path)  win32_file_load(arena, path)
#define file_write(data, path)  win32_file_write(data, path)
#define file_exists(path)       win32_file_exists(Aren, apath)
#define dir_load(arena, path)   win32_open_dir(arena, original_path)
#define os_exit(code)           win32_os_exit()
#define backtrace // TODO: i don't know if we have a windows implementation for this


#if COMPILER_MSVC
#pragma warning(disable : 28251) // disabled the annotations warning that are defined in winbase.h
#define ENTRYPOINT() int WINAPI WinMain(hinstance, prev_instance, cmd_line, show_cmd)
#endif

#endif
