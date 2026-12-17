#ifndef BASE_ARENA_WIN32_H
#define BASE_ARENA_WIN32_H

internal void      win32_arena_destroy(Arena *arena);
internal Arena *win32_arena_create(u64 capacity);

#define arena_create(capacity) win32_arena_create(capacity)
#define arena_destroy(arena) win32_arena_destroy(arena)

#endif
