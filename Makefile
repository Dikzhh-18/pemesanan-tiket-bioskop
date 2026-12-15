CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = tiket_bioskop
OBJS = main.o studio_transaksi.o algoritma.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c bioskop.h algoritma.h
	$(CC) $(CFLAGS) -c main.c

studio_transaksi.o: studio_transaksi.c bioskop.h algoritma.h
	$(CC) $(CFLAGS) -c studio_transaksi.c

algoritma.o: algoritma.c algoritma.h bioskop.h
	$(CC) $(CFLAGS) -c algoritma.c

clean:
	rm -f $(OBJS) $(TARGET)
