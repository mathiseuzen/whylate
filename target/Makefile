CC = qcc
CFLAGS = -Vgcc_ntox86_64 -Wall -Wextra -O2

all: whylate rt_demo

whylate: src/main.c src/process.c src/process.h
	$(CC) $(CFLAGS) src/main.c src/process.c -o $@

rt_demo: src/rt_demo.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f whylate rt_demo

.PHONY: all clean
