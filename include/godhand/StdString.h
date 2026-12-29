/* include/godhand/StdString.h - the g++ 2.x libstdc++ string.
 *
 * A string is one pointer to its character data. The reference-counted Rep
 * header sits right in front of the data, so the length lives 16 bytes
 * before `dat`.
 */
#ifndef GODHAND_STDSTRING_H
#define GODHAND_STDSTRING_H

typedef struct StdStringRep {
    unsigned int len;                   /* 0x0 characters, no terminator */
    unsigned int res;                   /* 0x4 capacity */
    unsigned int ref;                   /* 0x8 */
    int selfish;                        /* 0xC */
} StdStringRep;

typedef struct StdString {
    char *dat;
} StdString;

#define STDSTRING_REP(s)  ((StdStringRep *)(s)->dat - 1)

#ifdef __cplusplus
extern "C" {
#endif
/* Rep::clone: an unshared copy of the string body; returns its characters. */
char *func_003BB058(StdStringRep *self);
/* basic_string::replace: n1 characters at pos become the n2 characters of s. Returns self. */
StdString *func_003BB178(StdString *self, unsigned int pos, unsigned int n1, const char *s,
                         unsigned int n2);
/* basic_string::rfind(c, pos) */
unsigned int func_003BBEC0(StdString *self, char c, unsigned int pos);
/* The number of '/' in the path minus one, at least 0. */
int StdString_pathDepth(StdString *path);
#ifdef __cplusplus
}
#endif

#endif
