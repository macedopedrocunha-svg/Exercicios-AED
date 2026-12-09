CC=gcc
CFLAGS=-Wall -Wextra -std=c99
DIRS=$(wildcard ex*)

all:
	@for d in $(DIRS); do $(MAKE) -s -C $$d || exit 1; done

run: all
	@for d in $(DIRS); do echo "=== $$d ==="; ./$$d/programa; echo; done

clean:
	@for d in $(DIRS); do $(MAKE) -s -C $$d clean; done
