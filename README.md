# TCP/UDP Client-Server in C

An introductory network programming project implementing IPv4 echo clients and servers with POSIX sockets. The two implementations illustrate the differences between connection-oriented TCP and connectionless UDP.

## Features

- TCP client and single-connection echo server (`socket`, `connect`, `bind`, `listen`, `accept`, `read`, `write`).
- UDP client and iterative echo server (`sendto`, `recvfrom`).
- Hostname resolution with `gethostbyname` and port conversion with `htons`.
- Both protocols use port 9600 and exchange short messages (up to 20 bytes).

## Build and run

Requirements: Linux (or WSL on Windows), GCC and Make. Run all commands from the repository root.

```sh
make
```

### TCP

Terminal 1:

```sh
./serveur_tcp
```

Terminal 2:

```sh
printf 'Hello TCP\n' | ./client_tcp 127.0.0.1
```

The client prints `Réponse serveur : Hello TCP`. The server exits after one exchange; restart it for another connection.

### UDP

Terminal 1:

```sh
./serveur_udp
```

Terminal 2:

```sh
printf 'Hello UDP\n' | ./client_udp 127.0.0.1
printf 'Second request\n' | ./client_udp 127.0.0.1
```

The server echoes both datagrams and continues listening. Stop it with Ctrl+C. The UDP client retains a trailing newline if it fits within the 20-byte limit.

```sh
make clean
```

## Structure

```text
src/
  client_tcp.c
  serveur_tcp.c
  client_udp.c
  serveur_udp.c
Makefile
.gitignore
README.md
```

## Validation and limitations

All four original source files compiled with GCC on Linux using `-Wall -Wextra -std=gnu11`; warnings concern unused main parameters. A local TCP echo and two successive UDP echoes were tested successfully on 127.0.0.1.

This is an educational example, not a production network service. The original source is preserved. Clients require a hostname argument (not validated); TCP does not implement full partial-read/write handling or general message framing; UDP has no timeout or retry logic. UDP input and send errors are not fully checked. Servers bind to all IPv4 interfaces, so run only in a trusted local environment. The examples do not implement authentication or encryption.


## Authors

Developed as a collaborative Computer Science project at Université Paris-Saclay.

- Arnaud Nguyen
- Raphaël Rabuteau
