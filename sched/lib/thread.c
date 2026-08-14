// User-space thread library (Parte 4)
//
// Provee thread_create() como abstracción sobre sys_thread_create().
// El caller es responsable de alocar y liberar el stack del thread.

#include <inc/lib.h>

// Tamaño del stack de cada thread (en bytes). Puede cambiarse si se justifica.
#define THREAD_STACK_SIZE PGSIZE

// Crea un nuevo thread que ejecuta func(arg).
//
// Retorna el envid del thread en éxito, o < 0 en error.
//
// Parte 4: Tu código aquí.
// Hints:
//   1. Alocar el stack del thread con sys_page_alloc, en el espacio de
//      direcciones del proceso actual (envid 0).
//   2. Elegir dónde ubicarlo y documentar el criterio. Atención: la página
//      [USTACKTOP - PGSIZE, USTACKTOP) ya está ocupada por el stack del
//      thread principal (ver region_alloc en load_icode), y cada thread
//      necesita su propio rango sin solaparse con los demás.
//   3. Preparar el stack de modo que al retornar de func se llame a exit(),
//      y que func reciba arg como argumento.
//   4. Llamar a sys_thread_create(func, stack_top) para crear el thread.
envid_t
thread_create(void (*func)(void *), void *arg)
{
	// Your code here
	panic("thread_create not implemented");
}
