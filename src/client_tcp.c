#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>

/* Port du serveur */
#define PORT 9600

int main(int argc, char *argv[])
{
    int sockfd;

    struct sockaddr_in serveuradrr;
    struct hostent *host;

    char buffer[21];
    char reponse[21];
    int len;

    sockfd = socket(PF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) { perror("socket"); return 1; }

    host = gethostbyname(argv[1]);
    if (host == NULL) {
        fprintf(stderr, "Machine inconnue\n");
        close(sockfd);
        return 1;
    }

    memset(&serveuradrr, 0, sizeof(serveuradrr));
    serveuradrr.sin_family = AF_INET;
    serveuradrr.sin_port = htons(PORT);
    memcpy(&serveuradrr.sin_addr.s_addr, host->h_addr_list[0], host->h_length);

    if (connect(sockfd, (struct sockaddr *)&serveuradrr, sizeof(serveuradrr)) < 0) {
        perror("connect");
        close(sockfd);
        return 1;
    }

    memset(buffer, 0, sizeof(buffer));
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        fprintf(stderr, "Erreur lecture stdin\n");
        close(sockfd);
        return 1;
    }

    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') buffer[len - 1] = '\0';

    if (write(sockfd, buffer, strlen(buffer) + 1) < 0) {
        perror("write");
        close(sockfd);
        return 1;
    }

    memset(reponse, 0, sizeof(reponse));
    if (read(sockfd, reponse, 20) < 0) {
        perror("read");
        close(sockfd);
        return 1;
    }
    reponse[20] = '\0';

    printf("Réponse serveur : %s\n", reponse);

    close(sockfd);

    return 0;
}
