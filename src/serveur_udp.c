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
    /*
     * Variables du serveur
     *
     * Déclarer ici les variables suivantes :
     * - sockfd le descripteur de socket
     * - structure d’adresse locale du serveur
     * - structure d’adresse du client
     * - taille de l’adresse du client
     */
    int sockfd;
    struct sockaddr_in serveuraddr;
    struct sockaddr_in clientaddr;
    socklen_t longueurclient;
    char buffer[21];
    ssize_t n;

    /*
     * Code du serveur
     *
     * - Ouvrir le socket du serveur
     * - Remplir la structure d’adresse locale du serveur :
     * - la famille d’adresse
     * - l’adresse IP
     * - le port
     * - Spécifier l’adresse locale du socket du serveur
     */
    sockfd = socket(PF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) { perror("socket"); return 1; }

    memset(&serveuraddr, 0, sizeof(serveuraddr));
    serveuraddr.sin_family = AF_INET;
    serveuraddr.sin_addr.s_addr = INADDR_ANY;
    serveuraddr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serveuraddr, sizeof(serveuraddr)) < 0) {
        perror("bind");
        close(sockfd);
        return 1;
    }

    /*
     * Boucle générale du serveur (infinie)
     */
    while (1) {
        /*
         * Code de l’éintrieur de la boucle
         */
        memset(&clientaddr, 0, sizeof(clientaddr));
        memset(buffer, 0, sizeof(buffer));
        longueurclient = sizeof(clientaddr);

        n = recvfrom(sockfd, buffer, 20, 0,(struct sockaddr *)&clientaddr, &longueurclient);
        if (n < 0) { perror("recvfrom"); continue; }
        buffer[n] = '\0';
        printf("Recu: %s\n", buffer);

        if (sendto(sockfd, buffer, n, 0,(struct sockaddr *)&clientaddr, longueurclient) < 0) {
            perror("sendto");
        }
    
    }
    
    return 0;
}
