#ifndef BASE_PROFILE_ARM_H
#define BASE_PROFILE_ARM_H

#define get_current_cpu_time(val) __asm__ volatile("isb; mrs %0, cntvct_el0" : "=r"(val) ::"memory");
#define get_current_cpu_freq(val) __asm__ volatile("mrs %0, cntfrq_el0" : "=r"(val));

internal inline u64 read_cpu_timer();
internal inline u64 read_cpu_timer_freq();

#endif
