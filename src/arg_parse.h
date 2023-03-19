/**
 * @file arg_parse.h
 * @author Radek Janečka (xjanec34@stud.fit.vutbr.cz)
 * @brief Header file for arg_parse.c
 * @date 2023-3-19
 * 
 * Part of school project on VUT-FIT for subject IPK.
 */

#ifndef _ARG_PARSE_
#define _ARG_PARSE_

#include <stdbool.h>

/**
 * @brief Parse a string to integer
 * 
 * @param str string representation of integer to be parsed
 * @param num throught this parameter is number returned if the function succeeds
 * 
 * @return bool true is returned when the parsing succeeded
 */
bool strtoi(char *str, int *num);

/**
 * @brief Checks whether the string is host name in IPv4 format
 * 
 * @return bool true is returned when the string is host name
*/
bool is_host_name(char* host_name);

/**
 * @brief Checks whether the string is port number
 * 
 * @return bool true is returned when the string is port number
*/
bool is_port_number(char* port_str);

/**
 * @brief Parses arguments from command line
 * 
 * @param host_name returns parsed host name
 * @param port returns parsed port number
 * @param mode_tcp returns which type of comunication will be used TCP or UDP
*/
void parse_args(char **host_name, int *port, bool *mode_tcp, int argc, char *const argv[]);

#endif