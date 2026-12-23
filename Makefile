.PHONY: all build

all: build

build:
	mkdir -p build/
	gcc src/main.c -o build/ztree
