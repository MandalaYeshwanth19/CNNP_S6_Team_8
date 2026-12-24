#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <time.h>

int main() {
    char domain[256], ip[INET6_ADDRSTRLEN];
    struct addrinfo hints, *result, *p;
    struct timespec start, end;
    char *lookup[] = {"First", "Second", "Third"};

    printf("Enter domain name: ");
    scanf("%255s", domain);

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    for (int i = 0; i < 3; i++) {
        clock_gettime(CLOCK_MONOTONIC, &start);

        int status = getaddrinfo(domain, NULL, &hints, &result);

        clock_gettime(CLOCK_MONOTONIC, &end);

        if (status != 0) {
            printf("DNS Error: %s\n", gai_strerror(status));
            continue;
        }

        double time = (end.tv_sec - start.tv_sec) * 1000.0 +
                      (end.tv_nsec - start.tv_nsec) / 1000000.0;

        printf("\n--- %s DNS Lookup ---\n", lookup[i]);
        printf("DNS Lookup time: %.3f ms\n", time);
        printf("Resolved IP address(es):\n");

        for (p = result; p != NULL; p = p->ai_next) {
            void *addr;

            if (p->ai_family == AF_INET)
                addr = &((struct sockaddr_in *)p->ai_addr)->sin_addr;
            else if (p->ai_family == AF_INET6)
                addr = &((struct sockaddr_in6 *)p->ai_addr)->sin6_addr;
            else
                continue;

            inet_ntop(p->ai_family, addr, ip, sizeof(ip));
            printf("%s\n", ip);
        }

        freeaddrinfo(result);
    }

    return 0;
}
