all: record

record: record_cli.c
	gcc -Wall -Wextra -std=c17 -g record_cli.c -o record
clean:
	rm -f record

debug:
	valgrind --leak-check=full --show-leak-kinds=all ./record
