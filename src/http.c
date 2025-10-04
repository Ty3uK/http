#include "request.h"
#include "util.h"
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <net/if.h>
#include <netdb.h>
#include <stdbool.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

struct addrinfo *get_address(void) {
    int status;
    struct addrinfo hints, *res;

    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    if ((status = getaddrinfo(NULL, "3000", &hints, &res)) != 0) {
        LOG_ERROR_ARGS("getaddrinfo error: %d (%s)", errno, strerror(errno));
    };

    return res;
}

int main(void) {
    int status;
    const struct addrinfo *addr = get_address();
    // Obtain socket
    const int fd =
        socket(addr->ai_family, addr->ai_socktype, addr->ai_protocol);
    if (fd == -1) {
        LOG_ERROR_ARGS("socket error: %d (%s)\n", errno, strerror(errno));
    }
    // Reuse address and port
    const int enabled = 1;
    if ((status = setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &enabled,
                             sizeof enabled)) != 0) {
        LOG_ERROR_ARGS("setsockopt error: %d (%s)\n", errno, strerror(errno));
    };
    if ((status = setsockopt(fd, SOL_SOCKET, SO_REUSEPORT, &enabled,
                             sizeof enabled)) != 0) {
        LOG_ERROR_ARGS("setsockopt error: %d (%s)\n", errno, strerror(errno));
    }
    // Bind socket to address
    if ((status = bind(fd, addr->ai_addr, addr->ai_addrlen)) != 0) {
        LOG_ERROR_ARGS("bind error: %d (%s)\n", errno, strerror(errno));
    }
    // Listen to socket
    if ((status = listen(fd, 1)) != 0) {
        LOG_ERROR_ARGS("listen error: %d (%s)\n", errno, strerror(errno));
    }
    int read;
    char buf[1024];
    while (1) {
        // Accept remote connection
        const int remote_fd = accept(fd, NULL, NULL);
        if (remote_fd == -1) {
            LOG_ERROR_ARGS("remote socket error: %d (%s)\n", errno,
                           strerror(errno));
        }
        memset(buf, 0, sizeof buf);
        // Read data from remote socket
        if ((read = recv(remote_fd, buf, sizeof buf, 0)) == -1) {
            LOG_ERROR_ARGS("recv error: %d (%s)\n", errno, strerror(errno));
        }
        Request req = request_init(buf, read);
        printf("Method: %.*s\nPath: %.*s\nVersion: %.*s\n\n", req.method.len,
               req.method.ptr, req.path.len, req.path.ptr, req.version.len,
               req.version.ptr);
        for (int i = 0; i < req.headers.len; i += 1) {
            printf("Name: %.*s\nValue: %.*s\n\n", req.headers.items[i].name.len,
                   req.headers.items[i].name.ptr,
                   req.headers.items[i].value.len,
                   req.headers.items[i].value.ptr);
        }
        printf("Body:\n%.*s\n", req.body.len, req.body.ptr);
        char *res = "HTTP/1.1 200 OK\r\n\r\n";
        // Send response
        if ((read = send(remote_fd, res, strlen(res), 0)) == -1) {
            LOG_ERROR_ARGS("send error: %d (%s)\n", errno, strerror(errno));
        }
        // Close remote socket
        if ((status = close(remote_fd)) != 0) {
            LOG_ERROR_ARGS("close error: %d (%s)\n", errno, strerror(errno));
        }
    }
    // Close socket
    if ((status = close(fd)) != 0) {
        LOG_ERROR_ARGS("close error: %d (%s)\n", errno, strerror(errno));
    }
    return 0;
}
