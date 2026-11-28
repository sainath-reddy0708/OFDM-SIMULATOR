CC = gcc

CFLAGS = -Wall -Wextra -std=c11

LIBS = -lm

SRC = src/main.c src/algorithm.c src/utilities.c

TEST_SRC = tests/test.c src/algorithm.c src/utilities.c

TARGET = ofdm_simulator

TEST_TARGET = test_ofdm

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LIBS)

test: $(TEST_SRC)
	$(CC) $(CFLAGS) $(TEST_SRC) -o $(TEST_TARGET) $(LIBS)
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET)

.PHONY: all test clean
