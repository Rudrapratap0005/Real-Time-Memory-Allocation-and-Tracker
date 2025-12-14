CC = gcc
CFLAGS = -Wall -Wextra -O2 -fPIC
LDFLAGS = -shared -ldl

TARGET = libmemory_tracker.so
SRCS = memory_hook.c allocation_analyzer.c report_generator.c
OBJS = $(SRCS:.c=.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

install: $(TARGET)
	install -m 755 $(TARGET) /usr/local/lib/
	install -m 644 memory_tracker.h /usr/local/include/

uninstall:
	rm -f /usr/local/lib/$(TARGET)
	rm -f /usr/local/include/memory_tracker.h 