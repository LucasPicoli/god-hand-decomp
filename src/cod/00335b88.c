/* cygnus-2.96 matched TU. */

extern void func_00335CD8(void);
extern void LSC_SetFlowLimit(int a0, int a1);

__attribute__((section(".text.func_00335B88")))
int func_00335B88(int a0, int a1) {
    func_00335CD8();
    LSC_SetFlowLimit(a0, a1);
    return func_00335CE0();
}
