#include <arpa/inet.h>
#include <asm-generic/socket.h>
#include <errno.h>
#include <fcntl.h>
#include <net/if.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define LOG_ERROR(format, ...)                                                 \
    fprintf(stderr, "ERROR\t%s:%d:%s\t" format, __FILE__, __LINE__, __func__,  \
            __VA_ARGS__)

struct addrinfo *get_address(void) {
    int status;
    struct addrinfo hints, *res;

    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    if ((status = getaddrinfo(NULL, "3000", &hints, &res)) != 0) {
        LOG_ERROR("getaddrinfo error: %d (%s)", errno, strerror(errno));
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
        LOG_ERROR("socket error: %d (%s)\n", errno, strerror(errno));
    }
    // Reuse address and port
    const int enabled = 1;
    if ((status = setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &enabled,
                             sizeof enabled)) != 0) {
        LOG_ERROR("setsockopt error: %d (%s)\n", errno, strerror(errno));
    };
    if ((status = setsockopt(fd, SOL_SOCKET, SO_REUSEPORT, &enabled,
                             sizeof enabled)) != 0) {
        LOG_ERROR("setsockopt error: %d (%s)\n", errno, strerror(errno));
    }
    // Bind socket to address
    if ((status = bind(fd, addr->ai_addr, addr->ai_addrlen)) != 0) {
        LOG_ERROR("bind error: %d (%s)\n", errno, strerror(errno));
    }
    // Listen to socket
    if ((status = listen(fd, 1)) != 0) {
        LOG_ERROR("listen error: %d (%s)\n", errno, strerror(errno));
    }
    char buf[1024] = {0};
    while (1) {
        // Accept remote connection
        const int remote_fd = accept(fd, NULL, NULL);
        if (remote_fd == -1) {
            LOG_ERROR("remote socket error: %d (%s)\n", errno, strerror(errno));
        }
        fcntl(remote_fd, F_SETFL, O_NONBLOCK);
        // Read data from remote socket
        if ((status = recv(remote_fd, buf, sizeof buf, 0)) == -1) {
            LOG_ERROR("recv error: %d (%s)\n", errno, strerror(errno));
        }
        printf("%s\n", buf);
        // Close remote socket
        if ((status = close(remote_fd)) != 0) {
            LOG_ERROR("close error: %d (%s)\n", errno, strerror(errno));
        }
    }
    // Close socket
    if ((status = close(fd)) != 0) {
        LOG_ERROR("close error: %d (%s)\n", errno, strerror(errno));
    }
    return 0;
}
