CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c99
TARGET = canteen_billing
SRCS = main.c menu.c billing.c storage.c admin.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c canteen.h ui.h
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

clean-all: clean
	rm -f canteen_records.bin canteen_menu.bin
