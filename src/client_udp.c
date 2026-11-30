#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>

#define SIZE 100
#define PORT 9600

int main (int argc, char *argv[])
{
    /*
    * Variables du client
    *
    * Déclarer ici les variables suivantes :
    * - sockfd le descripteur de socket
    * - structure d’adresse du serveur
    * - pointeur vers la structure descriptive de machine (hostent)
    * - zone de mémoire destinée à accueillir la chaîne
    * entrée au clavier
    * - taille de la chaîne à envoyer
    */
    int sockfd;
    struct sockaddr_in serveuradrr;
    struct hostent *host;

    char buffer[SIZE];
    int len;
    ssize_t n;

    /*
    * Code du client
    *
    * - Ouvrir le socket du client
    * - Récupérer l’adresse IP du serveur à partir de son nom
    * donné en ligne de commande
    * - Remplir la structure d’adresse du serveur
    * - Lire une ligne de l’entrée standard
    * - Envoyer la chaîne lue au serveur
    */
    sockfd = socket(PF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) { perror("socket"); return 1; }

    host = gethostbyname(argv[1]);
    if (host == NULL) {fprintf(stderr, "Machine inconnue\n"); close(sockfd); return 1;}

    memset(&serveuradrr, 0, sizeof(serveuradrr));
    serveuradrr.sin_family = AF_INET;
    serveuradrr.sin_port = htons(PORT);
    memcpy(&serveuradrr.sin_addr.s_addr, host->h_addr_list[0], host->h_length);

    fgets(buffer, SIZE, stdin);
    len = strlen(buffer);

    if (len > 20) len = 20;

    sendto(sockfd, buffer, len, 0,
           (struct sockaddr *)&serveuradrr, sizeof(serveuradrr));

    struct sockaddr_in from;
        socklen_t fromlen = sizeof(from);

        memset(&from, 0, sizeof(from));
        memset(buffer, 0, sizeof(buffer));

        n = recvfrom(sockfd, buffer, 20, 0, (struct sockaddr *)&from, &fromlen);
        if (n < 0) { perror("recvfrom"); }
        else {
            buffer[n] = '\0';
            printf("Reponse serveur: %s\n", buffer);
        }

    close(sockfd);
    return 0;
}
