#include "parser.h"
#include <stdio.h>

int main(int argc, char* argv[]) {
    printf("=== 简单解析器演示程序 ===\n\n");
    
    // 测试字符串解析
    char input1[] = "  Hello, Parser!  ";
    char output1[100];
    
    printf("1. 测试字符串解析:\n");
    printf("   输入: \"%s\"\n", input1);
    
    int result1 = parse_string(input1, output1, sizeof(output1));
    if (result1 >= 0) {
        printf("   输出: \"%s\"\n", output1);
        printf("   长度: %d 字符\n\n", result1);
    } else {
        printf("   解析失败！\n\n");
    }
    
    // 测试文件解析
    char output2[1000];
    
    printf("2. 测试文件解析:\n");
    
    // 先创建一个临时测试文件
    FILE* test_file = fopen("test_input.txt", "w");
    if (test_file) {
        fprintf(test_file, "  这是一个测试文件  \n");
        fprintf(test_file, "  包含多行内容  \n");
        fprintf(test_file, "  用于解析器测试  \n");
        fclose(test_file);
        
        printf("   已创建测试文件: test_input.txt\n");
        
        int result2 = parse_file("test_input.txt", output2, sizeof(output2));
        if (result2 >= 0) {
            printf("   解析结果: \"%s\"\n", output2);
            printf("   文件内容长度: %d 字符\n\n", result2);
        } else {
            printf("   文件解析失败！\n\n");
        }
        
        // 清理测试文件
        remove("test_input.txt");
    }
    
    // 测试无效输入
    printf("3. 测试无效输入处理:\n");
    char* null_input = NULL;
    char output3[100];
    
    int result3 = parse_string(null_input, output3, sizeof(output3));
    printf("   空指针输入测试: %s\n", 
           result3 < 0 ? "✓ 正确处理" : "✗ 处理错误");
    
    char empty_input[] = "";
    int result4 = parse_string(empty_input, output3, sizeof(output3));
    printf("   空字符串测试: %s\n", 
           result4 < 0 ? "✓ 正确处理" : "✗ 处理错误");
    
    printf("\n=== 程序执行完毕 ===\n");
    
    return 0;
}
