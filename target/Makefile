CC = qcc
CFLAGS = -Vgcc_ntox86_64 -Wall -Wextra -O2

whylate: src/main.c src/process.c src/process.h
	$(CC) $(CFLAGS) src/main.c src/process.c -o $@

clean:
	rm -f whylate

.PHONY: clean
