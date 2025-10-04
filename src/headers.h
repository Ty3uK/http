#ifndef HEADERS_H
#define HEADERS_H

#include "slice.h"

typedef struct {
    Slice name;
    Slice value;
} Header;

typedef struct {
    Header *items;
    int len;
    int cap;
} Headers;

Headers headers_init(int cap);
void headers_grow(Headers *headers);
void headers_add(Headers *headers, Header header);

#endif // HEADERS_H
