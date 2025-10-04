#include "request.h"
#include <stdbool.h>

Request request_init(char *buf, int buf_len) {
    Request req = {0};
    int ln = 0;
    int start = 0;
    int colon = 0;
    bool is_parsing_header = false;
    req.headers = headers_init(2);
    Header header;
    for (int i = 0; i < buf_len; i += 1) {
        if (ln == 0 && (buf[i] == ' ' || buf[i] == '\r')) {
            if (req.method.len == 0) {
                req.method.ptr = buf + start;
                req.method.len = i - start;
            } else if (req.path.len == 0) {
                req.path.ptr = buf + start;
                req.path.len = i - start;
            } else if (req.version.len == 0) {
                req.version.ptr = buf + start;
                req.version.len = i - start;
            }
            start = i + 1;
            if (buf[i] == '\r') {
                start += 1;
            }
        } else if (buf[i] == ':' && !is_parsing_header) {
            colon = i;
            is_parsing_header = true;
        } else if (buf[i] == '\n' && buf[i - 1] == '\r') {
            if (i < buf_len - 2 && buf[i + 1] == '\r' && buf[i + 2] == '\n') {
                req.body.ptr = buf + i + 3;
                req.body.len = buf_len - (i + 3);
                break;
            } else if (colon != 0) {
                header = (Header){
                    .name =
                        (Slice){
                            .ptr = buf + start,
                            .len = colon - start,
                        },
                    .value =
                        (Slice){
                            .ptr = buf + colon + 2,
                            .len = i - colon - 2,
                        },
                };
                headers_add(&req.headers, header);
                is_parsing_header = false;
            }
            ln += 1;
            start = i + 1;
        }
    }
    return req;
}
