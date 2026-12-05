#include <stdlib.h>
#include <string.h>

// Complete TH12 pathname allocation including its terminator.
char *__stdcall DuplicatePbgResourcePath(const char *source)
{
    char *copy = static_cast<char *>(malloc(strlen(source) + 1));
    if (copy)
        strcpy(copy, source);
    return copy;
}
