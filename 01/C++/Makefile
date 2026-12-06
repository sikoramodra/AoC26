CMAKE ?= cmake
C_COMPILER ?= clang
CXX_COMPILER ?= clang++
CMAKE_BUILD_TYPE ?= debug
TARGET ?= day01
CLANG_FORMAT ?= clang-format
CLANG_TIDY ?= clang-tidy
DEBUGGER ?= lldb
GDB ?= gdb
LLDB ?= lldb
CXX_SOURCES := $(wildcard *.cpp *.cc *.cxx)
FORMAT_FILES := $(wildcard *.cpp *.cc *.cxx *.hpp *.hh *.hxx)
BUILD_DIR ?= build/$(C_COMPILER)/$(CMAKE_BUILD_TYPE)

.PHONY: help

help: ## Display this help screen
	@awk 'BEGIN {FS = ":.*##"; printf "\nUsage:\n  make \033[36m<target>\033[0m\n"} /^[a-zA-Z_-]+:.*?##/ { printf "  \033[36m%-15s\033[0m %s\n", $$1, $$2 } /^##@/ { printf "\n\033[1m%s\033[0m\n", substr($$0, 5) } ' $(MAKEFILE_LIST)

configure: ## Configure the selected compiler and build configuration
	$(CMAKE) -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=$(CMAKE_BUILD_TYPE) -DCMAKE_C_COMPILER=$(C_COMPILER) -DCMAKE_CXX_COMPILER=$(CXX_COMPILER) -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
	$(CMAKE) -E copy_if_different $(BUILD_DIR)/compile_commands.json build/compile_commands.json

build: configure ## Build with COMPILER=gcc|clang and CMAKE_BUILD_TYPE=debug|release
	$(CMAKE) --build $(BUILD_DIR) --parallel

run: build ## Build and run the selected executable
	./$(BUILD_DIR)/$(TARGET)

debug-binary: CMAKE_BUILD_TYPE = debug
debug-binary: build ## Build TARGET in debug mode and point build/debug-target at it (used by Zed)
	$(CMAKE) -E rm -f build/debug-target
	$(CMAKE) -E create_symlink $(abspath $(BUILD_DIR))/$(TARGET) build/debug-target

debug: debug-binary ## Build and start the executable in a DEBUGGER=gdb|lldb
ifeq ($(DEBUGGER),gdb)
	$(GDB) --args ./build/debug-target
else ifeq ($(DEBUGGER),lldb)
	$(LLDB) -- ./build/debug-target
else
	$(error DEBUGGER must be 'gdb' or 'lldb', got '$(DEBUGGER)')
endif

test: build ## Run registered CTest tests
	ctest --test-dir $(BUILD_DIR) --output-on-failure

lint: configure ## Run clang-tidy using the CMake compilation database
	$(CLANG_TIDY) --quiet --checks='bugprone-*,performance-*,portability-*' -p $(BUILD_DIR) $(CXX_SOURCES)

format: ## Format source and header files with .clang-format
	$(CLANG_FORMAT) -i $(FORMAT_FILES)

format-check: ## Check formatting without modifying files
	$(CLANG_FORMAT) --dry-run --Werror $(FORMAT_FILES)

check: format-check lint test ## Run formatting, static analysis and tests

clean: ## Remove generated build files
	$(CMAKE) -E rm -rf build
