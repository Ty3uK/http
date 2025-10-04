#ifndef REQUEST_H
#define REQUEST_H

#include "headers.h"
#include "slice.h"

typedef struct {
    Slice method;
    Slice path;
    Slice version;
    Headers headers;
    Slice body;
} Request;

Request request_init(char *buf, int buf_len);

#endif // REQUEST_H
