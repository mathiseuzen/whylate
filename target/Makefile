CC = qcc
CFLAGS = -Vgcc_ntox86_64 -Wall -Wextra -O2

rt_test: src/rt_test.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f rt_test

.PHONY: clean
