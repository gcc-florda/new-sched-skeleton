// Parte 4: test de threads en espacio de usuario.
//
// Objetivo: crear al menos NTHREADS threads con thread_create() que compartan
// la variable global shared_counter y que impriman su progreso, mostrando que
// todos ven la misma memoria (a diferencia de lo que ocurriría con fork).
//
// Parte 4: Tu código aquí.

#include <inc/lib.h>

#define NTHREADS 3
#define NITER 5

// Variable compartida por todos los threads del proceso (vive en el BSS, que
// forma parte del espacio de direcciones compartido).
static volatile int shared_counter = 0;

// Función que ejecuta cada thread.
//
// Hints:
//   - Imprimir el valor de shared_counter antes y después de modificarlo, para
//     evidenciar que los cambios de un thread son visibles para los demás.
//   - Ceder la CPU con sys_yield() dentro del loop para intercalar la
//     ejecución de los threads.
//   - Para identificarse, usar sys_getenvid(): la variable global thisenv es
//     compartida entre los threads y apunta al env del proceso principal.
static void
thread_func(void *arg)
{
	// Your code here
}

void
umain(int argc, char **argv)
{
	// Your code here
	// Hints:
	//   1. Crear NTHREADS threads con thread_create(thread_func, arg),
	//      pasando en arg un identificador distinto para cada uno.
	//   2. Esperar a que terminen antes de imprimir el resultado final
	//      (con sys_yield(), o con algún esquema de espera propio).
	//   3. Imprimir shared_counter al final: si los threads comparten
	//      memoria debe valer NTHREADS * NITER, no 0.
}
