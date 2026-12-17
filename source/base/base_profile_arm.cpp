internal inline u64 read_cpu_timer()
{
	u64 val;
	get_current_cpu_time(val);
	return val;
}

internal inline u64 read_cpu_timer_freq()
{
	u64 val;
	__asm__ volatile("mrs %0, cntfrq_el0" : "=r"(val));
	return val;
}
