SHELL := /usr/bin/bash

SHARED_CXX_FLAGS := -std=c++20
DEBUG_CXX_FLAGS := -fsanitize=address,undefined -Og -ggdb3 -Wall -Wextra -Wpedantic -Wno-unknown-pragmas -Wnon-virtual-dtor -Woverloaded-virtual -Wsuggest-override -fdiagnostics-show-template-tree
RELEASE_CXX_FLAGS := -O3 -flto=auto -march=native -DNDEBUG -D_FORTIFY_SOURCE=3 -fstack-protector-strong -fstack-clash-protection -fcf-protection=full -fPIE -pie -Wl,-z,relro,-z,now,-z,noexecstack -D_GLIBCXX_ASSERTIONS
RELEASE_LD_FLAGS := -flto=auto

TOCLEAN := debug release .cache

.PHONY: debug release c clean t test ft fast-test all

debug:
	@cmake -B $@ \
		-DCMAKE_C_COMPILER=gcc-11 \
		-DCMAKE_CXX_COMPILER=/usr/bin/g++-11 \
		-DCMAKE_BUILD_TYPE=Debug \
		-DCMAKE_CXX_FLAGS="${SHARED_CXX_FLAGS} ${DEBUG_CXX_FLAGS}"
	@cmake --build $@ -j

release:
	@cmake -B $@ \
		-DCMAKE_C_COMPILER=gcc-11 \
		-DCMAKE_CXX_COMPILER=/usr/bin/g++-11 \
		-DCMAKE_BUILD_TYPE=Release \
		-DENABLE_CLANG_TIDY=OFF \
		-DCMAKE_CXX_FLAGS="${SHARED_CXX_FLAGS} ${RELEASE_CXX_FLAGS}" \
		-DCMAKE_SHARED_LINKER_FLAGS="${RELEASE_LD_FLAGS}"
	@cmake --build $@ -j


c clean:
	@-rm -rvf ${TOCLEAN}

t test:
	$(MAKE) debug -j
	ctest --test-dir debug --output-on-failure -j

ft fast-test:
	$(MAKE) release -j
	ctest --test-dir release --output-on-failure -j

all:
	$(MAKE) release -j
	$(MAKE) test -j