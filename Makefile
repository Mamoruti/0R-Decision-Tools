CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -g -O0 -Iinclude

TARGET = or_decision_tools
DEMO = matrix_demo

SRC = src/decision.c
HEADER = include/decision.h

.PHONY: all run demo debug debug-demo clean

all: $(TARGET)

$(TARGET): src/main.c $(SRC) $(HEADER)
	$(CC) $(CFLAGS) src/main.c $(SRC) -0 $(TARGET)

$(DEMO): tests/matrix_demo.c $(SRC) $(HEADER)
	$(CC) $(CFLAGS) tests/matrix_demo.c $(SRC) -o $(DEMO)

run: $(TARGET)
	./$(TARGET)

demo: $(DEMO)
	./$(DEMO)

debug: $(TARGET)
	gdb ./$(TARGET)

debug-demo: $(DEMO)
	gdb ./$(DEMO)

clean:
	rm -f $(TARGET) $(DEMO)
