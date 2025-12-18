CC = gcc
CFLAGS = -Wall -O2
TARGET = c_dictionary.exe

all: $(TARGET)

$(TARGET): c_dictionary.c
	$(CC) $(CFLAGS) -o $(TARGET) c_dictionary.c

clean:
	del $(TARGET) 2>nul || true
	