#ifndef PARSER_H
#define PARSER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 函数声明
int parse_string(const char* input, char* output, int max_len);
int parse_file(const char* filename, char* output, int max_len);
void trim_whitespace(char* str);
int is_valid_input(const char* input);

#endif // PARSER_H
