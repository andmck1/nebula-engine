# Thin wrapper around CMake + Ninja.
#
#   make            configure (if needed) and build everything
#   make run        build and run the application
#   make test       build and run the core tests
#   make rebuild    wipe the build directory, then configure and build from scratch
#   make clean      remove compiled objects but keep the configuration and fetched deps
#   make distclean  delete the build directory entirely
#
# Overridable: make BUILD_TYPE=Release, make run ARGS="--foo", make test TEST_ARGS="-tc=*Logger*"

BUILD_DIR  ?= build
BUILD_TYPE ?= Debug
GENERATOR  ?= Ninja
JOBS       ?= $(shell nproc)

BIN_DIR   := $(BUILD_DIR)/bin
APP       := $(BIN_DIR)/nebula-engine
TESTS     := $(BIN_DIR)/nebula-engine-core-tests
CACHE     := $(BUILD_DIR)/CMakeCache.txt

ARGS      ?=
TEST_ARGS ?=

.DEFAULT_GOAL := build
.PHONY: all build configure app tests run test rebuild clean distclean help

all: build

# Configure only when the cache is missing or a CMakeLists.txt has changed.
$(CACHE): CMakeLists.txt $(wildcard src/*/CMakeLists.txt src/*/tests/CMakeLists.txt)
	cmake -G $(GENERATOR) -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=$(BUILD_TYPE)

configure:
	cmake -G $(GENERATOR) -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=$(BUILD_TYPE)

build: $(CACHE)
	cmake --build $(BUILD_DIR) -j $(JOBS)

app: $(CACHE)
	cmake --build $(BUILD_DIR) -j $(JOBS) --target nebula-engine

tests: $(CACHE)
	cmake --build $(BUILD_DIR) -j $(JOBS) --target nebula-engine-core-tests

run: app
	./$(APP) $(ARGS)

test: tests
	./$(TESTS) $(TEST_ARGS)

rebuild: distclean
	$(MAKE) build

clean:
	@if [ -f $(CACHE) ]; then cmake --build $(BUILD_DIR) --target clean; fi

distclean:
	rm -rf $(BUILD_DIR)

help:
	@sed -n '3,11p' Makefile | sed 's/^# \{0,1\}//'
