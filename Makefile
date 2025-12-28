CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
TARGET = parser
SOURCES = parser.c main.c
OBJECTS = $(SOURCES:.c=.o)
HEADERS = parser.h

# 默认目标
all: $(TARGET)

# 链接可执行文件
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^

# 编译源文件
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# 清理生成的文件
clean:
	rm -f $(OBJECTS) $(TARGET) test_input.txt

# 运行程序
run: $(TARGET)
	./$(TARGET)

# 调试编译
debug: CFLAGS += -g
debug: clean $(TARGET)

.PHONY: all clean run debug
