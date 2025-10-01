#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
#include <fcntl.h>
#include <errno.h>

#define NUM_PORTS 65535

int scan_port(const char* hostname, int port) {
    int sockfd;
    struct sockaddr_in serv_addr;
    struct hostent *he;
    
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        return -1;
    }
    
    // Set socket to non-blocking for timeout
    fcntl(sockfd, F_SETFL, O_NONBLOCK);
    
    he = gethostbyname(hostname);
    if (he == NULL) {
        close(sockfd);
        return -1;
    }
    
    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    memcpy(&serv_addr.sin_addr, he->h_addr, he->h_length);
    serv_addr.sin_port = htons(port);
    
    int result = connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr));
    
    if (result == 0 || (result == -1 && errno == EISCONN)) { // Connected immediately or was already connected close(sockfd);
        return 1; // Port open
    }

    if (result == -1 && errno == EINPROGRESS) {
        // Connection in progress, use select() to wait with timeout
        fd_set writefds;
        struct timeval timeout;
        
        FD_ZERO(&writefds);
        FD_SET(sockfd, &writefds);
        timeout.tv_sec = 0;
        timeout.tv_usec = 500000; // 500 ms
        
        result = select(sockfd + 1, NULL, &writefds, NULL, &timeout);
        
        if (result > 0 && FD_ISSET(sockfd, &writefds)) {
            // Check if connection actually succeeded
            int error;
            socklen_t len = sizeof(error);
            if (getsockopt(sockfd, SOL_SOCKET, SO_ERROR, &error, &len) == 0 && error == 0) {
                close(sockfd);
                return 1; // Port open
            }
        }
    }        
        
    close(sockfd);
    return 0; // Port closed
}

int main(int argc, char** argv) {
    if (argc != 2) {
        printf("Usage: %s hostname\n", argv[0]);
        exit(1);
    }
    
    
    for (int i = 0; i < NUM_PORTS; i++) {
        printf("\rScanning port %d on %s...", i, argv[1]);
        fflush(stdout);
        if (scan_port(argv[1], i) == 1) {
            printf("\nPort %d: OPEN\n", i);
        }
    }
    
    return 0;
}