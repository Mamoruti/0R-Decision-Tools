CC = gcc

CFLAGS = -std=c11 -Wall -Wextra -Werror -g -O0 -Iinclude
GTK_CFLAGS = $(shell pkg-config --cflags gtk+-3.0)
GTK_LIBS = $(shell pkg-config --libs gtk+-3.0)

GUI = or_decision_gui




VALGRIND = valgrind
VFLAGS = --leak-check=full --show-leak-kinds=all --error-exitcode=1 

TARGET = or_decision_tools
DEMO = matrix_demo
TEST = test_decision

SRC = src/decision.c
HEADER = include/decision.h

.PHONY: all run demo debug debug-demo memcheck-demo test memcheck-test debug-test clean gui

all: $(TARGET)

$(TARGET): src/main.c $(SRC) $(HEADER)
	$(CC) $(CFLAGS) src/main.c $(SRC) -o $(TARGET)

$(DEMO): tests/matrix_demo.c $(SRC) $(HEADER)
	$(CC) $(CFLAGS) tests/matrix_demo.c $(SRC) -o $(DEMO)

$(TEST): tests/test_decision.c $(SRC) $(HEADER)
	$(CC) $(CFLAGS) tests/test_decision.c $(SRC) -o $(TEST)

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

test: $(TEST)
	./$(TEST)

$(GUI): src/gui.c $(SRC) $(HEADER)
		$(CC) $(CFLAGS) $(GTK_CFLAGS) src/gui.c $(SRC) -o $(GUI) $(GTK_LIBS)

gui: $(GUI)
		./$(GUI)

memcheck-test: $(TEST)
	$(VALGRIND) $(VFLAGS) ./$(TEST)

debug-test: $(TEST)
	gdb ./$(TEST)

clean:
	rm -f $(TARGET) $(DEMO) $(TEST) $(GUI)
