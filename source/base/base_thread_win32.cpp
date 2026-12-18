internal DWORD WINAPI win32_thread_entry(LPVOID raw)
{
	ThreadStart start = *(ThreadStart *)raw;
	start.proc(start.param);
	return 0;
}

internal Thread thread_launch(Arena *arena, ThreadProc *proc, void *param)
{
	Thread thread = {};
	
	ThreadStart *start = push_struct(arena, ThreadStart);
	start->proc        = proc;
	start->param       = param;
	
	HANDLE handle = CreateThread(0, 0, win32_thread_entry, start, 0, 0);
	assert_log(handle != 0, "failed to launch thread");
	
	thread.data[0] = (u64)handle;
	return thread;
}

internal b32 thread_join(Thread thread)
{
	HANDLE handle = (HANDLE)thread.data[0];
	b32    result = WaitForSingleObject(handle, INFINITE) == WAIT_OBJECT_0;
	CloseHandle(handle);
	return result;
}

internal void thread_detach(Thread thread)
{
	CloseHandle((HANDLE)thread.data[0]);
}

internal void thread_set_name(String8 name)
{
	// TODO: SetThreadDescription needs windows 10, we target windows 7 (_WIN32_WINNT 0x0601)
	unused(name);
}

internal u64 thread_current_id(void)
{
	return (u64)GetCurrentThreadId();
}
