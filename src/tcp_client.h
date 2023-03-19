/**
 * @file tcp_client.h
 * @author Radek Janečka (xjanec34@stud.fit.vutbr.cz)
 * @brief Header file for tcp_client.c
 * @date 2023-3-19
 * 
 * Part of school project on VUT-FIT for subject IPK.
 */

#ifndef _TCP_CLIENT_
#define _TCP_CLIENT_

/**
 * @brief TCP client for IPK Calculator Protocol
 * 
 * @param server_hostname hostname of IPK Calculator Server
 * @param port_number integer value of port number on which IPK Calculator Server is listening
*/
void tcp_client(char *server_hostname, int port_number);

#endif