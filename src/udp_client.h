/**
 * @file udp_client.h
 * @author Radek Janečka (xjanec34@stud.fit.vutbr.cz)
 * @brief Header file for udp_client.c
 * @date 2023-3-19
 * 
 * Part of school project on VUT-FIT for subject IPK.
 */

#ifndef _UDP_CLIENT_
#define _UDP_CLIENT_

/**
 * @brief UDP client for IPK Calculator Protocol
 * 
 * @param server_hostname hostname of IPK Calculator Server
 * @param port_number integer value of port number on which IPK Calculator Server is listening
*/
void udp_client(char *server_hostname, int port_number);

#endif