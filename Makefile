
CC = gcc
CFLAGS = -Iinclude

SRCS = src/main.c src/lexer.c src/parser.c src/semantic.c src/rollback.c
OBJS = $(SRCS:.c=.o)
TARGET = compiler.exe

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) -o $(TARGET) $(SRCS) $(CFLAGS)

clean:
	rm -f $(TARGET)


