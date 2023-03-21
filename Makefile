# Makefile for ipk1 2023 
# author Radek Janečka (xjanec34@vutbr.cz)
<<<<<<< HEAD:Makefile
OPT=
#-Werror -std=c99 -Wall -Wextra -pedantic
=======
OPT=-Wall -Wextra -pedantic -g
#-Werror -std=c99
>>>>>>> main:src/Makefile

all:
	cd src/ && \
	gcc $(OPT) main.c arg_parse.c arg_parse.h tcp_client.c tcp_client.h udp_client.c udp_client.h -o ipkcpc && \
	mv ipkcpc ../ipkcpc