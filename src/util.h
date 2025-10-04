#ifndef UTIL_H
#define UTIL_H

#include <stdio.h>

#define LOG_ERROR_ARGS(format, ...)                                            \
    fprintf(stderr, "ERROR\t%s:%d:%s\t" format, __FILE__, __LINE__, __func__,  \
            __VA_ARGS__)
#define LOG_ERROR(format)                                                      \
    fprintf(stderr, "ERROR\t%s:%d:%s\t" format, __FILE__, __LINE__, __func__)

#endif
