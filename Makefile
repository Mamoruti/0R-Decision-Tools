CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -g -O0 -Iinclude

VALGRIND = valgrind
VFLAGS = --leak-check=full --show-leak-kinds=all --error-exitcode=1 

TARGET = or_decision_tools
DEMO = matrix_demo

SRC = src/decision.c
HEADER = include/decision.h

.PHONY: all run demo debug debug-demo memcheck-demo clean

all: $(TARGET)

$(TARGET): src/main.c $(SRC) $(HEADER)
	$(CC) $(CFLAGS) src/main.c $(SRC) -o $(TARGET)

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

memcheck-demo: $(DEMO)
	$(VALGRIND) $(VFLAGS) ./$(DEMO)

clean:
	rm -f $(TARGET) $(DEMO)
