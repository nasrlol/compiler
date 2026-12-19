internal String8 get_current_directory(Arena *arena)
{
	DWORD size = GetCurrentDirectoryA(0, NULL);
	if(!size)
	{
		return {};
	}
	
	String8 result = push_string8(arena, size);
	DWORD length = GetCurrentDirectoryA(size, (char *)result.data);
    if(!length || length >= size)
	{
		return {};
	}
	
    result.size = length;
    return result;
}

internal b32 win32_os_exit()
{
	ExitProcess(0);
	return true;
}

// TODO: remove FORMAT_MESSAGE_ALLOCATE_BUFFER flag
internal void win32_handle_error(Arena *arena, DWORD error)
{
	ScratchArena scratch      = scratch_start(arena);
	String8      error_buffer = push_string8(arena, 255);
	DWORD        error_result = GetLastError();
	
	DWORD p_buffer = FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
								   NULL, error_result, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
								   (LPTSTR)&error_buffer.data, 255, NULL);
	
	print("Error code: {}\n", error_result);
	print("Error formatted message: {}\n", error_buffer);
	scratch_end(&scratch);
}

internal u64 safe_truncate_64(u64 value)
{
	d_assert(value <= (u64)~0);
	return (u64)value;
}

internal b32 win32_file_exists(Arena *arena, String8 path)
{
	ScratchArena scratch    = scratch_start(arena);
	cstring      cpath      = null_terminate(scratch.arena, &path);
	DWORD        attributes = GetFileAttributesA(cpath);
	scratch_end(&scratch);
	
	return ((attributes != INVALID_FILE_ATTRIBUTES) && !(attributes & FILE_ATTRIBUTE_DIRECTORY));
}

internal b32 win32_file_write(String8 data, String8 path)
{
	b32 result = false;
	
	HANDLE file_handle = CreateFileA((LPCSTR)path.data, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, 0, 0);
	
	if(file_handle != INVALID_HANDLE_VALUE) {
		DWORD bytes_written;
		if(WriteFile(file_handle, data.data, (DWORD)data.size, &bytes_written, 0)) {
			result = (bytes_written == data.size);
		} else {
			print("Writing the file was unsuccessful");
		}
		CloseHandle(file_handle);
	} else {
		print("File handle has the INVALID_HANDLE_VALUE flag.");
	}
	
	return result;
}

internal String8 win32_file_load(Arena *arena, String8 file)
{
	String8 result = {0};
	HANDLE  file_handle =
		CreateFileA((LPCSTR)file.data, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
	
	if(file_handle == INVALID_HANDLE_VALUE) {
		print("Failed to open file {}\n", file);
		return result;
	}
	
	LARGE_INTEGER size;
	
	DWORD get_file_size_result = GetFileSizeEx(file_handle, &size);
	if(!get_file_size_result) {
		print("Failed to get file size");
		win32_handle_error(arena, get_file_size_result);
		CloseHandle(file_handle);
		return result;
	}
	
	ScratchArena file_load_scratch = scratch_start(arena);
	u32          file_size32       = (u32)safe_truncate_64(size.QuadPart);
	result                         = push_string8(arena, file_size32);
	
	// return value in case of success should be true
	
	DWORD bytes_read = 0;
	;
	DWORD read_file_result = ReadFile(file_handle, (LPSTR)result.data, file_size32, &bytes_read, 0);
	
	if(!read_file_result || (file_size32 != bytes_read)) {
		print("Failed to read file\n");
		win32_handle_error(arena, read_file_result);
		CloseHandle(file_handle);
		return result;
	}
	
	result.size = file_size32;
	// TODO: find out if we want to free this or not.
	CloseHandle(file_handle);
	return result;
}

internal void *win32_load_library()
{
	// TODO: ...
}

internal void win32_library_get_proc()
{
	// TODO: ...
}

internal String8List win32_open_dir(Arena *arena, String8 *original_path)
{
	// TODO: ...
}
