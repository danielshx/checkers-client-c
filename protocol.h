#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <unistd.h>

int responsePrefix(char * Response);
void getVariable(int spaces, char *Response, char *target, size_t target_size);
int read_server_response(int fd, char *buffer, size_t buffer_size);

#endif