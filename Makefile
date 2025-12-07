CC      = gcc
CFLAGS  = -Wall -Wextra -Isrc
LDFLAGS =

SRC_DIR = src

SRCS = \
	$(SRC_DIR)/main.c \
	$(SRC_DIR)/scheduler.c \
	$(SRC_DIR)/simulation.c \
	$(SRC_DIR)/tasks.c

OBJS   = $(SRCS:.c=.o)
TARGET = freertos_sim

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	del /Q $(SRC_DIR)\*.o 2>nul & del /Q $(TARGET).exe 2>nul
