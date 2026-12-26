/* sn-2.95.3-136: strncasecmp, newlib strncasecmp (_tolower is tolower). */
extern int _tolower(int c);

__attribute__((section(".text.strncasecmp")))
int strncasecmp(const char *s1, const char *s2, unsigned int n)
{
    if (n == 0)
        return 0;
    while (n-- != 0 && _tolower(*s1) == _tolower(*s2)) {
        if (n == 0 || *s1 == '\0' || *s2 == '\0')
            break;
        s1++;
        s2++;
    }
    return _tolower(*(unsigned char *)s1) - _tolower(*(unsigned char *)s2);
}
