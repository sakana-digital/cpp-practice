CC := clang++
CFLAGS := -std=c++17 -Wall -Wextra -pedantic
TARGET := babanuki_game
SRC := main.cpp

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
