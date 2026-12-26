/* cygnus-2.96 matched TU. */

extern void Forward33B658_3389F8(void);
extern void sjmem_PutChunk(void *a0, int a1, int a2);
extern void Forward33B670_338A10(void);
extern void sjmem_UngetChunk(void *a0, int a1, int a2);
extern void sjrbf_GetChunk(void *a0, int a1, int a2, int a3);
extern void sjrbf_PutChunk(void *a0, int a1, int a2);
extern void sjrbf_UngetChunk(void *a0, int a1, int a2);
extern void sjuni_EntryErrFunc(void *a0, int a1, int a2);

__attribute__((section(".text.SJMEM_PutChunk")))
void SJMEM_PutChunk(void *a0, int a1, int a2) {
    Forward33B658_3389F8();
    sjmem_PutChunk(a0, a1, a2);
    Forward33B670_338A10();
}

__attribute__((section(".text.SJMEM_UngetChunk")))
void SJMEM_UngetChunk(void *a0, int a1, int a2) {
    Forward33B658_3389F8();
    sjmem_UngetChunk(a0, a1, a2);
    Forward33B670_338A10();
}

__attribute__((section(".text.SJRBF_GetChunk")))
void SJRBF_GetChunk(void *a0, int a1, int a2, int a3) {
    Forward33B658_3389F8();
    sjrbf_GetChunk(a0, a1, a2, a3);
    Forward33B670_338A10();
}

__attribute__((section(".text.SJRBF_PutChunk")))
void SJRBF_PutChunk(void *a0, int a1, int a2) {
    Forward33B658_3389F8();
    sjrbf_PutChunk(a0, a1, a2);
    Forward33B670_338A10();
}

__attribute__((section(".text.SJRBF_UngetChunk")))
void SJRBF_UngetChunk(void *a0, int a1, int a2) {
    Forward33B658_3389F8();
    sjrbf_UngetChunk(a0, a1, a2);
    Forward33B670_338A10();
}

__attribute__((section(".text.SJUNI_EntryErrFunc")))
void SJUNI_EntryErrFunc(void *a0, int a1, int a2) {
    Forward33B658_3389F8();
    sjuni_EntryErrFunc(a0, a1, a2);
    Forward33B670_338A10();
}
