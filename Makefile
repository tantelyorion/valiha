CC = gcc
CFLAGS = -Wall -Wextra -O2 -I./src -D_GNU_SOURCE
LDFLAGS = -lncurses -lmpg123 -lao -lsndfile -lpthread -lm

SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin

SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES))
TARGET = $(BIN_DIR)/valiha

all: $(TARGET)

$(TARGET): $(OBJECTS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

install: $(TARGET)
	mkdir -p /usr/local/bin
	cp $(TARGET) /usr/local/bin/valiha
	mkdir -p /usr/share/valiha/themes
	cp themes/*.theme /usr/share/valiha/themes/ 2>/dev/null || true

uninstall:
	rm -f /usr/local/bin/valiha
	rm -rf /usr/share/valiha

debug: CFLAGS += -g -DDEBUG
debug: $(TARGET)

.PHONY: all clean install uninstall debug