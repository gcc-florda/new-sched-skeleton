// Parte 3: test del scheduler con prioridades.
//
// El padre crea varios hijos y le asigna a cada uno una prioridad distinta.
// Esto está permitido por las reglas de sys_setpriority: un proceso puede
// modificar la prioridad de sus hijos directos con cualquier valor.
//
// Cada hijo imprime su progreso cediendo la CPU en cada iteración, así el
// orden y la frecuencia de las líneas muestran a quién favorece el scheduler.
// Al final, el padre verifica las reglas de seguridad sobre su propia
// prioridad: no debe poder aumentarla, sí reducirla.
//
// Nota: las prioridades se asignan relativas a la prioridad por defecto que
// devuelve sys_getpriority(), para no depender del valor elegido en env_alloc.
// Si la implementación acota el rango de prioridades, ajustar NCHILD.

#include <inc/lib.h>

#define NCHILD 4
#define NITER 5

static void
worker(int prio)
{
	int i;

	for (i = 0; i < NITER; i++) {
		cprintf("[%08x] prio=%d iteracion %d\n", thisenv->env_id, prio, i);
		sys_yield();
	}
}

void
umain(int argc, char **argv)
{
	int i, r;
	int base = sys_getpriority(0);

	cprintf("priotest: prioridad por defecto = %d\n", base);

	// Crear los hijos, del de menor al de mayor prioridad.
	for (i = 1; i <= NCHILD; i++) {
		int prio = base + i;
		envid_t child = fork();

		if (child < 0)
			panic("priotest: fork: %e", child);

		if (child == 0) {
			// El hijo no conoce la prioridad que le asignó el
			// padre hasta consultarla.
			worker(sys_getpriority(0));
			exit();
		}

		r = sys_setpriority(child, prio);
		cprintf("priotest: hijo [%08x] -> prioridad %d (r=%d)\n",
		        child,
		        prio,
		        r);
	}

	// Reglas de seguridad sobre la propia prioridad.
	r = sys_setpriority(0, base + 1);
	if (r < 0)
		cprintf("priotest: OK, no se pudo aumentar la propia prioridad "
		        "(r=%d)\n",
		        r);
	else
		cprintf("priotest: ERROR, se pudo aumentar la propia "
		        "prioridad\n");

	if (base > 0) {
		r = sys_setpriority(0, base - 1);
		if (r == 0)
			cprintf("priotest: OK, se pudo reducir la propia "
			        "prioridad a %d\n",
			        base - 1);
		else
			cprintf("priotest: ERROR, no se pudo reducir la propia "
			        "prioridad (r=%d)\n",
			        r);
	} else {
		cprintf("priotest: prioridad por defecto 0, no se puede probar "
		        "la reducción\n");
	}

	// Ceder la CPU para que los hijos terminen antes que el padre.
	for (i = 0; i < NCHILD * NITER; i++)
		sys_yield();

	cprintf("priotest: fin del proceso padre\n");
}
