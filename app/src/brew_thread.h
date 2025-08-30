#ifndef BREW_THREAD_H
#define BREW_THREAD_H

#include <zephyr/kernel.h>

typedef enum {
	STATE_IDLE,
	STATE_WAITING_FOR_CUP,
	STATE_BREWING,
	STATE_DONE
} brew_state_t;

void brew_thread_entry(void *p1, void *p2, void *p3);

#endif // BREW_THREAD_H
