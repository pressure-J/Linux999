#include "parser.h"
#include <ctype.h>

// 去除字符串两端的空白字符
void trim_whitespace(char* str) {
    if (str == NULL) return;
    
    char* end;
    
    // 去除开头空白
    while(isspace((unsigned char)*str)) str++;
    
    if(*str == 0) return;
    
    // 去除结尾空白
    end = str + strlen(str) - 1;
    while(end > str && isspace((unsigned char)*end)) end--;
    
    // 添加字符串结束符
    *(end + 1) = 0;
}

// 检查输入是否有效
int is_valid_input(const char* input) {
    if (input == NULL || strlen(input) == 0) {
        return 0;
    }
    
    // 检查是否只包含可打印字符
    for (int i = 0; input[i] != '\0'; i++) {
        if (!isprint((unsigned char)input[i]) && input[i] != '\n') {
            return 0;
        }
    }
    
    return 1;
}

// 解析字符串
int parse_string(const char* input, char* output, int max_len) {
    if (!is_valid_input(input) || output == NULL || max_len <= 0) {
        return -1;
    }
    
    strncpy(output, input, max_len - 1);
    output[max_len - 1] = '\0';
    
    trim_whitespace(output);
    
    return strlen(output);
}

// 解析文件
int parse_file(const char* filename, char* output, int max_len) {
    if (filename == NULL || output == NULL || max_len <= 0) {
        return -1;
    }
    
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }
    
    // 读取文件内容
    char buffer[256];
    int total_len = 0;
    output[0] = '\0';
    
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        if (total_len + strlen(buffer) >= max_len - 1) {
            break;
        }
        strcat(output, buffer);
        total_len += strlen(buffer);
    }
    
    fclose(file);
    
    trim_whitespace(output);
    
    return strlen(output);
}
