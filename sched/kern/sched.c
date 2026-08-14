#include <inc/assert.h>
#include <inc/x86.h>
#include <kern/spinlock.h>
#include <kern/env.h>
#include <kern/pmap.h>
#include <kern/monitor.h>
#include <kern/trap.h>

void sched_halt(void);

// Despierta los environments que estaban dormidos y cuyo env_sleep_until <= ticks.
// El contador global 'ticks' está declarado en kern/trap.h.
// Llamar desde trap_dispatch después de incrementar ticks y antes de sched_yield.
// Parte 2: Tu código aquí.
void
sched_wakeup_sleeping(void)
{
	// Your code here - wakeup sleeping envs
}

// Choose a user environment to run and run it.
void
sched_yield(void)
{
#ifdef SCHED_ROUND_ROBIN
	// Implementar scheduling round-robin con preemption por timer.
	//
	// Recorrer 'envs' en forma circular buscando un ENV_RUNNABLE,
	// comenzando justo después del último environment ejecutado en esta
	// CPU. Cambiar al primero que se encuentre.
	//
	// Si ningún env es runnable pero el environment que corría en esta CPU
	// sigue en ENV_RUNNING, es válido volver a elegirlo.
	//
	// Nunca elegir un environment que esté corriendo en otra CPU
	// (env_status == ENV_RUNNING). Si no hay ninguno disponible,
	// caer en sched_halt.

	// Your code here - Round robin
#endif

#ifdef SCHED_PRIORITIES
	// Implementar scheduling con prioridades y aging anti-starvation.
	//
	// Seleccionar el environment con mayor env_priority entre los ENV_RUNNABLE.
	// Incrementar env_wait_ticks de los environments que no son seleccionados.
	// Aplicar aging: si un environment lleva demasiado tiempo esperando,
	// aumentar temporalmente su prioridad efectiva para evitar starvation.
	//
	// Si el environment seleccionado es el mismo que curenv y sigue siendo
	// ENV_RUNNING, está bien volver a ejecutarlo.

	// Your code here - Priorities
#endif

	// TODO: remove after implementing the scheduler
	// Without scheduler, keep runing the last environment while it exists
	if (curenv) {
		env_run(curenv);
	}

	// sched_halt never returns
	sched_halt();
}

// Halt this CPU when there is nothing to do. Wait until the
// timer interrupt wakes it up. This function never returns.
//
void
sched_halt(void)
{
	int i;

	// For debugging and testing purposes, if there are no runnable
	// environments in the system, then drop into the kernel monitor.
	//
	// Parte 2: atención, un proceso dormido (sys_sleep) está en
	// ENV_NOT_RUNNABLE, así que no cuenta como "runnable" en este chequeo.
	// ¿Qué pasa entonces si todos los procesos están durmiendo a la vez?
	// Revisar esta condición para distinguir "no hay nada que hacer por
	// ahora" (hay que esperar al timer) de "ya no queda ningún proceso
	// vivo" (recién ahí corresponde imprimir estadísticas y cortar).
	for (i = 0; i < NENV; i++) {
		if ((envs[i].env_status == ENV_RUNNABLE ||
		     envs[i].env_status == ENV_RUNNING ||
		     envs[i].env_status == ENV_DYING))
			break;
	}
	if (i == NENV) {
		cprintf("No runnable environments in the system!\n");

		// Once the scheduler has finishied it's work, print statistics
		// on performance. Your code here

		while (1)
			monitor(NULL);
	}

	// Mark that no environment is running on this CPU
	curenv = NULL;
	lcr3(PADDR(kern_pgdir));

	// Mark that this CPU is in the HALT state, so that when
	// timer interupts come in, we know we should re-acquire the
	// big kernel lock
	xchg(&thiscpu->cpu_status, CPU_HALTED);

	// Release the big kernel lock as if we were "leaving" the kernel
	unlock_kernel();

	// Reset stack pointer, enable interrupts and then halt.
	asm volatile("movl $0, %%ebp\n"
	             "movl %0, %%esp\n"
	             "pushl $0\n"
	             "pushl $0\n"
	             "sti\n"
	             "1:\n"
	             "hlt\n"
	             "jmp 1b\n"
	             :
	             : "a"(thiscpu->cpu_ts.ts_esp0));
}
