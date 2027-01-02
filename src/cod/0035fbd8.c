/* cygnus-2.96 matched TU. */

typedef struct E_35FBD8 { void (*fn)(void *arg, void *s); void *arg; int count; } E_35FBD8;
extern E_35FBD8 D_003EE340;

__attribute__((section(".text.SFXLIB_Error")))
void SFXLIB_Error(void *a, void *b, void *s)
{
    E_35FBD8 *e;
    void (*fn)(void *arg, void *s);
    void *arg;

    e = &D_003EE340;
    e->count++;
    fn = e->fn;
    arg = e->arg;
    if (fn != 0) {
        fn(arg, s);
    }
}
