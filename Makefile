CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c99 -Iinclude
TARGET = canteen_billing
SRCDIR = src
SRCS = $(SRCDIR)/main.c $(SRCDIR)/menu.c $(SRCDIR)/billing.c $(SRCDIR)/storage.c $(SRCDIR)/admin.c
OBJS = $(SRCS:.c=.o)

ifeq ($(OS),Windows_NT)
    BIN = $(TARGET).exe
else
    BIN = $(TARGET)
endif

all: $(BIN) app

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(SRCDIR)/%.o: $(SRCDIR)/%.c include/canteen.h include/ui.h
	$(CC) $(CFLAGS) -c $< -o $@

# Build macOS Native .app Desktop Application
app:
ifeq ($(shell uname -s 2>/dev/null),Darwin)
	@mkdir -p "Campus Canteen.app/Contents/MacOS" "Campus Canteen.app/Contents/Resources"
	clang -arch arm64 -arch x86_64 -framework Cocoa -framework WebKit platforms/macos/gui_macos.m -o "Campus Canteen.app/Contents/MacOS/CampusCanteen"
	@cp -f platforms/macos/AppIcon.icns "Campus Canteen.app/Contents/Resources/AppIcon.icns" 2>/dev/null || true
	@cp -f public/index.html "Campus Canteen.app/Contents/Resources/index.html"
	@cp -f platforms/macos/Info.plist "Campus Canteen.app/Contents/Info.plist"
	@xattr -cr "Campus Canteen.app"
	@codesign --force --deep --sign - "Campus Canteen.app"
	@echo "Built and signed universal native desktop app: 'Campus Canteen.app'"
endif

# Run native desktop window
run-app: app
ifeq ($(shell uname -s 2>/dev/null),Darwin)
	open "Campus Canteen.app"
endif

run: $(BIN)
	./$(BIN)

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe
	rm -rf "Campus Canteen.app"

clean-all: clean
	rm -f canteen_records.bin canteen_menu.bin
