CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c99
TARGET = canteen_billing
SRCS = main.c menu.c billing.c storage.c admin.c
OBJS = $(SRCS:.c=.o)

ifeq ($(OS),Windows_NT)
    BIN = $(TARGET).exe
else
    BIN = $(TARGET)
endif

all: $(BIN)

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c canteen.h ui.h
	$(CC) $(CFLAGS) -c $< -o $@

run: $(BIN)
	./$(BIN)

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe

clean-all: clean
	rm -f canteen_records.bin canteen_menu.bin
