SHELL := /usr/bin/bash

# Compiler flags live in CMakeLists.txt, where they can be scoped to our own
# targets. Passing them through CMAKE_CXX_FLAGS here would also apply them
# (sanitizers, -Wpedantic, ...) to every TDLib source file.

CXX := g++-11

# TDLib has some very large translation units (1-2 GB of RAM each when
# optimizing). Plain `-j` means "no limit" and can run the machine out of
# memory, so cap the job count. Override with e.g. `make release JOBS=2`.
JOBS ?= $(shell nproc)

CMAKE_COMMON := \
	-DCMAKE_C_COMPILER=gcc-11 \
	-DCMAKE_CXX_COMPILER=$(CXX)

TOCLEAN := build debug release .cache

.PHONY: debug release c clean t test ft fast-test all

debug:
	@cmake -B $@ $(CMAKE_COMMON) -DCMAKE_BUILD_TYPE=Debug
	@cmake --build $@ -j $(JOBS)

release:
	@cmake -B $@ $(CMAKE_COMMON) -DCMAKE_BUILD_TYPE=Release -DENABLE_CLANG_TIDY=OFF
	@cmake --build $@ -j $(JOBS)

c clean:
	@-rm -rvf ${TOCLEAN}

t test: debug
	ctest --test-dir debug --output-on-failure -j $(JOBS)

ft fast-test: release
	ctest --test-dir release --output-on-failure -j $(JOBS)

# Sequential on purpose: two TDLib builds at once doubles peak memory.
all:
	$(MAKE) release
	$(MAKE) test
