/**
 * @file udp_client.c
 * @author Radek Janečka (xjanec34@stud.fit.vutbr.cz)
 * @brief Source file of udp_client.c
 * @date 2023-3-19
 * 
 * Part of school project on VUT-FIT for subject IPK.
 */

#include "udp_client.h"

void udp_client(char *server_hostname, int port_number){
<<<<<<< Updated upstream
    (void) server_hostname;
    (void) port_number;
=======
    int client_socket, bytestx, bytesrx;
    socklen_t serverlen;
    struct hostent *server;
    struct sockaddr_in server_address;
    char buffer[BUFSIZE];
    char msg[BUFSIZE];
    struct timeval tv = {
    .tv_sec = 2
    };

    ///////////Start: Used code from IPK repository Stubs/cpp/DemoUdp/client.c
    /* Aquiring address of server with help of DNS*/
    server = gethostbyname(server_hostname);
    if (server == NULL || h_errno != 0) {
        fprintf(stderr, "Hostname was not found: %s\n", server_hostname);
        exit(EXIT_FAILURE);
    }
    
    /* Finding of server IP adress and inicialization of structure server_adress */
    bzero((char *) &server_address, sizeof(server_address));
    server_address.sin_family = AF_INET;
    bcopy((char *)server->h_addr, (char *)&server_address.sin_addr.s_addr, server->h_length);
    server_address.sin_port = htons(port_number);

    /* Creating socket */
    client_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if(client_socket < 0){
        fprintf(stderr, "Socket could not be created.\n");
        exit(EXIT_FAILURE);
    }
    ///////////End: Used code from IPK repository Stubs/cpp/DemoUdp/client.c

    if(setsockopt(client_socket, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0){
        fprintf(stderr, "Setting the timeout failed!\n");
        exit(EXIT_FAILURE);
    }

    while(1){
        /* processing input from stdin */
        bzero(buffer, BUFSIZE);
        bzero(msg, BUFSIZE);
        fgets(msg, BUFSIZE, stdin);
        write_buf(buffer, msg);

        /* send message to server */
        serverlen = sizeof(server_address);
        bytestx = sendto(client_socket, buffer, len_buf(buffer), 0, (struct sockaddr *) &server_address, serverlen);
        if (bytestx < 0){ 
            fprintf(stderr, "Function sendto failed!\n");
        
        }
        
        /* receiving of message and its printing */
        bytesrx = recvfrom(client_socket, buffer, BUFSIZE, 0, (struct sockaddr *) &server_address, &serverlen);
        if (bytesrx < 0){
            if(errno == EAGAIN || errno == EWOULDBLOCK){
                fprintf(stderr, "Timeout.\n");
            }
            else{
                fprintf(stderr, "Function recvfrom failed!\n");
                exit(EXIT_FAILURE);
            }
        }
        else{
            print_response_buf(buffer);
        }
    }
>>>>>>> Stashed changes
}