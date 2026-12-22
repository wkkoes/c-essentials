CC       := gcc
CFLAGS   := -std=c11 -Wall -Wextra -Werror -Wpedantic -Wconversion
SANFLAGS := -fsanitize=address,undefined -g

TARGET   := test_rb
SRCS     := ring_buffer.c test_ring_buffer.c

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(SRCS) ring_buffer.h
	$(CC) $(CFLAGS) $(SANFLAGS) $(SRCS) -o $(TARGET)

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
