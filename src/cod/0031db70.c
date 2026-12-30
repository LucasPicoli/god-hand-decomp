/* ee-2.9-991111 matched TU. */

extern void _IO_init_marker(void *obj);
extern void func_003B6818(void *obj);
extern void KExit(void *obj);
extern void __do_global_dtors(void);
extern void func_003A62B0(void);
extern void _exit(int status);

__attribute__((section(".text.func_0038B578")))
void *func_0038B578(void *obj) {
    _IO_init_marker(obj);
    return obj;
}

__attribute__((section(".text.Exit")))
void Exit(void *obj) {
    func_003B6818(obj);
    KExit(obj);
}

/* exit: the start code passes it what main returns (0x100240). */
__attribute__((section(".text.func_0031DB70")))
void func_0031DB70(int status) {
    __do_global_dtors();
    func_003A62B0();
    _exit(status);
}
