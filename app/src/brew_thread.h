#ifndef BREW_THREAD_H
#define BREW_THREAD_H

#include <zephyr/kernel.h>

void brew_thread_entry(void *p1, void *p2, void *p3);
void abort_brew(void);

#endif // BREW_THREAD_H
