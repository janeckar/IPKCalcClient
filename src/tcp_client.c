/**
 * @file tcp_client.c
 * @author Radek Janečka (xjanec34@stud.fit.vutbr.cz)
 * @brief Source file of tcp_client.c
 * @date 2023-3-19
 * 
 * Part of school project on VUT-FIT for subject IPK.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include "tcp_client.h"

#define BUFSIZETCP 1024
#define LINE_FEED 10

bool my_strcmp(char *str1, char *str2){
    int i = 0;
    for(; str1[i]!=LINE_FEED && str1[i]!='\0' && str2[i]!=LINE_FEED && str2[i]!='\0'; i++){
        if(str1[i]!=str2[i]){
            return false;
        }
    }
    if(((str2[i]==LINE_FEED || str2[i]=='\0') && (str1[i]==LINE_FEED || str1[i]=='\0'))){
        return true;
    }
    else{
        return false;
    }
}

void my_print(char* str){
    for(int i = 0; str[i]!=LINE_FEED && str[i]!='\0'; i++){
        printf("%c", str[i]);
    }
    printf("\n");
}

void write_buf_tcp(char* buf, const char* msg){
    bzero(buf, BUFSIZETCP);
    for(int i=0; msg[i] != '\0'; i++){
        buf[i] = msg[i];
    }
}

void sigintHandler(int sig_num)
{
    signal(SIGINT, sigintHandler);   
}

void tcp_client(char *server_hostname, int port_number){
    int client_socket, bytestx, bytesrx;
    struct hostent *server;
    struct sockaddr_in server_address;
    char msg[BUFSIZETCP];

    ///////////Start: Used code from IPK repository Stubs/cpp/DemoTcp/client.c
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
    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if(client_socket < 0){
        fprintf(stderr, "Socket could not be created.\n");
        exit(EXIT_FAILURE);
    }
    ///////////End: Used code from IPK repository Stubs/cpp/DemoTcp/client.c

    if (connect(client_socket, (const struct sockaddr *) &server_address, sizeof(server_address)) != 0)
    {
		fprintf(stderr ,"Client could not connect to sever!\n");
		exit(EXIT_FAILURE);        
    }

    signal(SIGINT, sigintHandler);

    while(1){
        if(errno == SIGINT){
            write_buf_tcp(msg, "BYE");
        }
        else{
            bzero(msg, BUFSIZETCP);
            fgets(msg, BUFSIZETCP, stdin);
        }

        /* send message to server */
        bytestx = send(client_socket, msg, strlen(msg), 0);
        if (bytestx < 0) 
            fprintf(stderr, "Function sendto failed!\n");

        /* receiving of message and its printing */
        bytesrx = recv(client_socket, msg, BUFSIZETCP, 0);
        if (bytesrx < 0) 
            fprintf(stderr, "Function recvfrom failed!\n");

        my_print(msg);
        
        if(my_strcmp(msg, "BYE")){
            close(client_socket);
            break;
        }
    }
}   