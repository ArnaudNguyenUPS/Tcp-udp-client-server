CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11
TARGETS = client_tcp serveur_tcp client_udp serveur_udp

.PHONY: all clean
all: $(TARGETS)

%: src/%.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(TARGETS)
