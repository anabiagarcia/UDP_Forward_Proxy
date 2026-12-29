CC = gcc
CFLAGS = -Wall -Wextra

all: proxy receiver sender

proxy: src/proxy.c
	$(CC) $(CFLAGS) -o proxy src/proxy.c

receiver: src/receiver.c
	$(CC) $(CFLAGS) -o receiver src/receiver.c

sender: src/sender.c
	$(CC) $(CFLAGS) -o sender src/sender.c

clean:
	rm -f proxy receiver sender
