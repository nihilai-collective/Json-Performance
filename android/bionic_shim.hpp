#pragma once
#include <pthread.h>
#include <sched.h>
#include <unistd.h>

inline int pthread_getaffinity_np(pthread_t thread, size_t size, cpu_set_t* set) {
	return sched_getaffinity(pthread_gettid_np(thread), size, set);
}
