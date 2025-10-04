#include "headers.h"
#include "util.h"
#include <stdlib.h>
#include <string.h>

Headers headers_init(int cap) {
    Headers headers = {
        .items = malloc(cap * sizeof(Header)),
        .len = 0,
        .cap = cap,
    };
    return headers;
}

void headers_add(Headers *headers, Header header) {
    if (headers == NULL) {
        LOG_ERROR("Pointer is NULL\n");
        return;
    }
    if (headers->len == headers->cap) {
        headers->cap *= 2;
        Header *items = malloc(headers->cap * sizeof(Header));
        memcpy(items, headers->items, headers->len * sizeof(Header));
        headers->items = items;
    }
    headers->items[headers->len] = header;
    headers->len += 1;
}
