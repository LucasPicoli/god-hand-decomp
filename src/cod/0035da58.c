/* cygnus-2.96 matched TU. */

typedef struct Elem_35DA58 {
    char pad0[0x18];
    unsigned char id;
} Elem_35DA58;

__attribute__((section(".text.searchStmId")))
Elem_35DA58 *searchStmId(void *sfh, int id)
{
    Elem_35DA58 *found;
    Elem_35DA58 *p;
    char *base;
    int i;

    found = 0;
    for (i = 0; i < 26; i++) {
        base = (char *)sfh + i * 64;
        p = (Elem_35DA58 *)(base + 0x180);
        if (p->id == id) {
            found = p;
            break;
        }
    }
    return found;
}
