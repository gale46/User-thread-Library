# 變數設定
CC = gcc
CFLAGS = -Wall -g
TARGET = thread_test
OBJS = thread.o queue.o test.o

# 預設目標：編譯出執行檔
all: $(TARGET)

# 連結所有 .o 檔案生成執行檔
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# 編譯各個 .c 檔案生成 .o 檔案
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# 清理編譯產生的檔案
clean:
	rm -f $(OBJS) $(TARGET)

# 執行測試
run: all
	./$(TARGET)