/* See COPYRIGHT for copyright information. */

#ifndef JOS_KERN_SCHED_H
#define JOS_KERN_SCHED_H
#ifndef JOS_KERNEL
#error "This is a JOS kernel header; user programs should not #include it"
#endif

// This function does not return.
void sched_yield(void) __attribute__((noreturn));

// Despierta los environments dormidos cuyo env_sleep_until ya venció.
// Parte 2: implementar en kern/sched.c, llamar desde trap_dispatch.
void sched_wakeup_sleeping(void);

#endif  // !JOS_KERN_SCHED_H
