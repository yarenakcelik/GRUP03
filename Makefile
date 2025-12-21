CC      = gcc

CFLAGS  = -Wall -Wextra \
          -Isrc \
          -IFreeRTOS/include \
          -IFreeRTOS/portable/ThirdParty/GCC/Posix \
          -IFreeRTOS/portable/ThirdParty/GCC/Posix/utils

LDFLAGS = -lpthread

SRC_DIR = src
FREERTOS_DIR = FreeRTOS
FREERTOS_PORT_DIR = FreeRTOS/portable/ThirdParty/GCC/Posix

SRCS = \
	$(SRC_DIR)/main.c \
	$(SRC_DIR)/scheduler.c \
	$(SRC_DIR)/simulation.c \
	$(SRC_DIR)/tasks.c \
	$(SRC_DIR)/mlfq.c \
	$(FREERTOS_DIR)/list.c \
	$(FREERTOS_DIR)/queue.c \
	$(FREERTOS_DIR)/tasks.c \
	$(FREERTOS_DIR)/timers.c \
	$(FREERTOS_DIR)/event_groups.c \
	$(FREERTOS_DIR)/stream_buffer.c \
	$(FREERTOS_DIR)/portable/MemMang/heap_3.c \
	$(FREERTOS_PORT_DIR)/port.c \
	$(FREERTOS_PORT_DIR)/utils/wait_for_event.c

OBJS   = $(SRCS:.c=.o)
TARGET = freertos_sim

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe
