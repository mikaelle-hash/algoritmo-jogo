TARGET = quiz
CC = gcc
CFLAGS = -Wall -Wextra -std=c99
SRC = main.c cJSON.c
OBJ = $(SRC:.c=.o)

all: $(TARGET)
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

clean:
	del /f *.o $(TARGET).exe 2>nul || rm -f *.o $(TARGET)
