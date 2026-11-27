CC = clang
CFLAGS = -Wall -Wextra -Wpedantic -O2 -std=c11
LDFLAGS = -lm

SRC = vec_int.c functions.c solution.c main.c
OBJ = $(SRC:.c=.o)
TARGET = dm_lab03

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

test: $(TARGET)
	@echo "=== Тестирование Задания 48 (Дзета-функция) ==="
	@echo "48 2 1e-4" | ./$(TARGET)
	@echo "\n=== Тестирование Задания 49 (x = 4: ожидается Euler=2, Moebius=0, Divs=3) ==="
	@echo "49 4" | ./$(TARGET)
	@echo "\n=== Тестирование Задания 49 (x = 12: ожидается Euler=4, Moebius=0, Divs=6) ==="
	@echo "49 12" | ./$(TARGET)
	@echo "\n=== Тестирование Задания 49 (x = 30: ожидается Euler=8, Moebius=-1, Divs=8) ==="
	@echo "49 30" | ./$(TARGET)
	@echo "\n=== Тестирование Задания 49 (x = 10000000) ==="
	@echo "49 10000000" | ./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET) test_runner

.PHONY: all clean test
