#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <string.h>
#include <limits.h>
//for socket
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h> // hostbyname


#define BASE 10
#define MAX_PORT_NUMBER 65535
#define BUFFER_SIZE 300
#define ERROR_HOST_NAME 1
#define ERROR_PORT 2
#define ERROR_MODE 3
#define ERROR_UNKNOWN_ARGUMENT 4
#define ERROR_MISSING_VALUE 5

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

// verifying host name
bool is_host_name(char* host_name){
    size_t length = strlen(host_name);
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

void parse_args(char **host_name, int *port, bool *mode_tcp, int argc, char *argv[]){
    int opt;
    char *optstring = ":h:p:m:";
    while((opt = getopt(argc, argv, optstring)) != -1) 
    { 
        switch(opt) 
        { 
            case 'p':
                if(!is_port_number(optarg)){
                    fprintf(stderr, "Port number is not in range 1-65535!\n");
                    exit(ERROR_PORT);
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
                    exit(ERROR_MODE);
                }
                break; 
            case 'h':
                if(!is_host_name(optarg)){
                    fprintf(stderr, "Host name should be in IPv4 format!\n");
                    exit(ERROR_HOST_NAME);
                }
                *host_name = optarg;
                break; 
            case ':': 
                printf("Option needs a value\n");
                printf("Usage: ipkcpc -h <host> -p <port> -m <mode>\n");
                exit(ERROR_MISSING_VALUE);
                break;
            case '?': 
                printf("Unknown option: %c\n", optopt);
                printf("Usage: ipkcpc -h <host> -p <port> -m <mode>\n");
                exit(ERROR_UNKNOWN_ARGUMENT);
                break; 
        } 
    }
}

int main(int argc, char *argv[]){
    char* server_hostname = "0.0.0.0";
    int port = 2023;
    bool mode_tcp = true; // for TCP ... true, UDP ... false
    
    parse_args(&server_hostname, &port, &mode_tcp, argc, argv);
      
    return 0;
}