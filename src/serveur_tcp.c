#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>

/* Port local du serveur */
#define PORT 9600

int main(int argc, char *argv[])
{
    int sockfd;
    int newsockfd;

    struct sockaddr_in serveuradrr;
    struct sockaddr_in clientadrr;
    socklen_t longueurclient;
    char buffer[21];

    sockfd = socket(PF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) { perror("socket"); return 1; }

    memset(&serveuradrr, 0, sizeof(serveuradrr));
    serveuradrr.sin_family = AF_INET;
    serveuradrr.sin_addr.s_addr = INADDR_ANY;
    serveuradrr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serveuradrr, sizeof(serveuradrr)) < 0) {
        perror("bind");
        close(sockfd);
        return 1;
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen");
        close(sockfd);
        return 1;
    }

    memset(&clientadrr, 0, sizeof(clientadrr));
    longueurclient = sizeof(clientadrr);

    newsockfd = accept(sockfd, (struct sockaddr *)&clientadrr, &longueurclient);
    if (newsockfd < 0) {
        perror("accept");
        close(sockfd);
        return 1;
    }

    memset(buffer, 0, sizeof(buffer));
    if (read(newsockfd, buffer, 20) < 0) {
        perror("read");
        close(newsockfd);
        close(sockfd);
        return 1;
    }

    buffer[20] = '\0';

    printf("Message reçu : %s\n", buffer);
    fflush(stdout);

    if (write(newsockfd, buffer, strlen(buffer) + 1) < 0) {
        perror("write");
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}
