#ifndef PARSER_H
#define PARSER_H

#include "executor.h"

// Parse input line into a linked list of Command structs
Command* parse_input(const char *input);

// Free memory allocated for a linked list of Command structs
void free_command_list(Command *head);

#endif

