/**
 * @file arg_parse.c
 * @author Radek Janečka (xjanec34@stud.fit.vutbr.cz)
 * @brief Source file of arg_parse.c
 * @date 2023-3-19
 * 
 * Part of school project on VUT-FIT for subject IPK.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <getopt.h>
#include <string.h>
#include <limits.h>
#include "arg_parse.h"

#define BASE 10
#define MAX_PORT_NUMBER 65535

bool strtoi(char *str, int *num)
{
    char* endptr;
    long long_num;
    long_num = strtol(str, &endptr, BASE);
    if (endptr[0] != '\0')
    {
        return false;
    }

    if (long_num < INT_MAX)
    {
        *num = (int)long_num;
    }
    else
    {
        return false;
    }
    return true;
}

bool is_host_name(char* host_name){
    int length = strlen(host_name);
    char buffer[10];
    int j = 0; // indexing in buffer
    for(int i=0; i < length; i++){
        if(j > 3){
            return false;
        }
        else if('0' <= host_name[i] && host_name[i] <= '9'){
            buffer[j] = host_name[i];
            buffer[j+1] = '\0';
            j++;
        }
        else if(host_name[i] == '.'){
            int host_num = 0;
            if(!strtoi(buffer, &host_num)){
                return false;
            }
            if(host_num > 255){
                return false;
            }
            buffer[0] = '\0';
            j = 0;
        }
        else{
            return false;
        }
    }
    int host_num = 0;
    if(!strtoi(buffer, &host_num)){
        return false;
    }
    else if(host_num > 255){
        return false;
    }

   return true;
}

bool is_port_number(char* port_str){
    int port=0;
    if(!strtoi(port_str, &port)){
        return false;
    }
    if(port > 0 && port <= MAX_PORT_NUMBER){
        return true;
    }
    return false;
}

void parse_args(char **host_name, int *port, bool *mode_tcp, int argc, char *const argv[]){
    int opt;
    const char *optstring = ":h:p:m:";
    while((opt = getopt(argc, argv, optstring)) != -1) 
    { 
        switch(opt) 
        { 
            case 'p':
                if(!is_port_number(optarg)){
                    fprintf(stderr, "Port number is not in range 1-65535!\n");
                    exit(EXIT_FAILURE);
                }
                strtoi(optarg, port);
                break;
            case 'm': 
                if(strcmp(optarg, "udp") == 0){
                    *mode_tcp = false;
                }
                else if(strcmp(optarg, "tcp") == 0){
                    *mode_tcp = true;
                }
                else{
                    fprintf(stderr, "This protocol is not supported %s.\n", optarg);
                    exit(EXIT_FAILURE);
                }
                break; 
            case 'h':
                if(!is_host_name(optarg)){
                    fprintf(stderr, "Host name should be in IPv4 format!\n");
                    exit(EXIT_FAILURE);
                }
                *host_name = optarg;
                break; 
            case ':': 
                printf("Option needs a value\n");
                printf("Usage: ipkcpc -h <host> -p <port> -m <mode>\n");
                exit(EXIT_FAILURE);
                break;
            case '?': 
                printf("Unknown option: %c\n", optopt);
                printf("Usage: ipkcpc -h <host> -p <port> -m <mode>\n");
                exit(EXIT_FAILURE);
                break; 
        } 
    }
}