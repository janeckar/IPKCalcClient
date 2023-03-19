#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include "arg_parse.h"
#include "tcp_client.h"
#include "udp_client.h"

int main(int argc,char *const argv[]){
    char* server_hostname = "0.0.0.0";
    int port = 2023;
    bool mode_tcp = true; // for TCP ... true, UDP ... false
    
    parse_args(&server_hostname, &port, &mode_tcp, argc, argv);
      
    if(mode_tcp){
        tcp_client(server_hostname, port);
    }
    else{
        udp_client(server_hostname, port);
    }
    
    return 0;
}