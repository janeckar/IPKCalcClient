#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <bool.h>

bool is_host_name(char* host_name){
    char string[50] = "Hello! We are learning about strtok";
   // Extract the first token
   char *token = strtok(string, " ");
   // loop through the string to extract all other tokens
   while( token != NULL ) {
      printf( " %s\n", token ); //printing each token
      token = strtok(NULL, " ");
   }
   return true;
}


int main(int argc, char *argv[]){
    char* host_name = "";
    int port = 2023;
    bool mode_tcp = true; // for TCP ... true, UDP ... false
    
    int opt;
    char *optstring = ":h:p:m:";
    while((opt = getopt(argc, argv, optstring)) != -1) 
    { 
        switch(opt) 
        { 
            case 'h': 
            case 'p': 
            case 'm': 
                printf("option: %c\n", opt); 
                break; 
            case 'h':
                host_name = optarg;

                printf("filename: %s\n", optarg); 
                break; 
            case ':': 
                printf("option needs a value\n"); 
                break;
            case '?': 
                printf("unknown option: %c\n", optopt);
                break; 
        } 
    } 
      
    // optind is for the extra arguments
    // which are not parsed
    for(; optind < argc; optind++){     
        printf("extra arguments: %s\n", argv[optind]); 
    }
      

    is_host_name("sds");
    return 0;
}