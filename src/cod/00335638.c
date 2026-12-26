/* cygnus-2.96 matched TU. */

extern void func_00335CD8(void);
extern void func_00335CE0(void);

/* MATCH via cygnus-2.96. */




__attribute__((section(".text.func_00335638")))
int func_00335638(int a0, int a1, int a2, int a3, int t0)
{
    int r;
    func_00335CD8();
    r = LSC_EntryFileRange(a0, a1, a2, a3, t0);
    func_00335CE0();
    return r;
}
