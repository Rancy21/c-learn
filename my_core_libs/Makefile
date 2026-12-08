CC = gcc
CFLAGS = -Wall -Wextra  -g
COMPILE = $(CC) $(CFLAGS) 

ls: my_ls.c
	$(COMPILE) my_ls.c -o dist/ls

cat: my_cat.c
	$(COMPILE) my_cat.c -o dist/cat

grep: my_grep.c
	$(COMPILE) my_grep.c -o dist/grep && cp dist/grep grep_test_files

wc: my_wc.c
	$(COMPILE) my_wc.c -o dist/wc && cp dist/wc wc_test_files

find: my_find.c
	$(COMPILE) my_find.c -o dist/find

tree: my_tree.c
	$(COMPILE) my_tree.c -o dist/tree
test: test.c
	$(COMPILE) test.c -o dist/test

clean:
	rm -f dist/ls dist/cat dist/grep dist/wc dist/test	
	
.PHONY: ls cat grep wc test

