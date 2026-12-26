SRC_DIR=src/
SOURCES=$(wildcard $(SRC_DIR)*.c)
OBJECTS=$(patsubst %.c, %.o, $(SOURCES))
TST_DIR=test/
TEST_SOURCES=$(wildcard $(TST_DIR)*.c)
TEST_OBJECTS=$(patsubst %.c, %.o, $(TEST_SOURCES))
TESTS=$(patsubst %.c, %.test, $(TEST_SOURCES))
PARG_VERSION=1.0.3
UNITY_VERSION=2.7.0
bfcc=bin/bfcc

SOURCES+=lib/parg-$(PARG_VERSION)/parg.c

CC=gcc
CFLAGS=-O2 -DNDEBUG -fomit-frame-pointer -Ilib/parg-$(PARG_VERSION)/

all: setup $(bfcc)

$(bfcc): $(OBJECTS)
	$(CC) $^ -o $@

$(SRC_DIR)/%.o: %.cpp
	$(CC) -c $(CFLAGS) $< -o $@

setup:
	-@echo "Setting up bin dir."
	-@mkdir bin

clean:
	-@rm $(OBJECTS)
	-@rm -rf bin
	-@rm -f $(TEST_OBJECTS)
	-@rm -f $(TESTS)

help:
	-@echo "Targets: all clean helloworld"

helloworld: all
	./bin/bfcc examples/helloworld.bf > helloworld.bf.c
	gcc helloworld.bf.c -o helloworld

$(TST_DIR)%.test: $(filter-out %main.o,$(OBJECTS)) $(TST_DIR)%.o lib/unity-$(UNITY_VERSION)/src/unity.o
	$(CC) $(CFLAGS) $^ -o $@
	@echo "---------------------------------"
	@echo "RUNNING TEST $@"
	@echo "---------------------------------"
	-./$@
	@echo "---------------------------------"
	rm $@

tests: CFLAGS+=-Isrc/ -Ilib/unity-$(UNITY_VERSION)/src -DTESTING
tests: $(TESTS) 
	
.PHONY : all setup clean help
