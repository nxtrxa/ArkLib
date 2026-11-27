CC            := clang
CSTD          := -std=c2y

SRC_DIR       := src
INCLUDE_DIR   := include
TEST_DIR      := tests
VENDOR_DIR    := external
BLOCKS_DIR    := $(VENDOR_DIR)/BlocksRuntime
OPENGLTV_DIR  := $(VENDOR_DIR)/opengltv
MODULEMAP     := $(INCLUDE_DIR)/module.modulemap

# Set WITH_OPENGLTV=1 to compile and link external/opengltv/*.c into the library
WITH_OPENGLTV ?= 0

# Install locations (override with PREFIX=... / DESTDIR=...)
PREFIX        ?= /usr

# include directory flags
IFLAGS  := -Iinclude -Iinclude/core -Iinclude/internals -Iexternal

# warning flags
WFLAGS  := -Wall -Wextra -Wpedantic -Wswitch-enum -Wno-import-preprocessor-directive-pedantic \
           -Wsizeof-pointer-memaccess -Wshift-overflow -Wincomplete-umbrella -Wtype-limits -Wimplicit-fallthrough

# feature flag
FFLAGS  := -fdefer-ts -fmodules -fbuiltin-module-map -D_GNU_SOURCE -fblocks -fPIC -fstrict-aliasing \
           -Xclang -fexperimental-bounds-safety -Xclang -fexperimental-overflow-behavior-types -D_FORTIFY_SOURCE=3

CFLAGS  := $(IFLAGS) $(WFLAGS) $(FFLAGS)

# BlocksRuntime is compiled into the library (see BLOCK_OBJS), so it is not
# linked separately with -lBlocksRuntime.
LDFLAGS :=

DEPFLAGS := -MMD -MP -MF

# LTO flags (only used in release mode)
LTOFLAGS := -flto=thin

# Release / Debug extra flags
CFLAGS_REL_NOLTO := -O3 -march=native
CFLAGS_REL       := $(CFLAGS_REL_NOLTO) $(LTOFLAGS)
CFLAGS_DBG       := -g -O0 -DDEBUG -fno-omit-frame-pointer

SANITIZE_BOUNDS := -fsanitize=bounds
SANITIZE_ASAN := -fsanitize=address
SANITIZE_MSAN := -fsanitize=memory -fsanitize-memory-track-origins
SANITIZE_TSAN := -fsanitize=thread

# llvm-ar (required for LTO object archives, safe for normal objects too)
AR := llvm-ar

# ------------------------------------------------------------------------------
# Mode detection & directory setup
# ------------------------------------------------------------------------------
ifdef DEBUG
    BUILD_MODE   := debug
    CFLAGS       += $(CFLAGS_DBG)
    BIN_DIR      := bin/debug
    LIB_DIR      := arklib/debug
    TEST_OUT_DIR := tests/out/debug
else ifdef BDS
    BUILD_MODE   := debug
    CFLAGS       += $(CFLAGS_DBG) $(SANITIZE_BOUNDS)
    BIN_DIR      := bin/debug/bounds
    LIB_DIR      := arklib/debug/bounds
    TEST_OUT_DIR := tests/out/debug/bounds
else ifdef ASAN
    BUILD_MODE   := debug
    CFLAGS       += $(CFLAGS_DBG) $(SANITIZE_ASAN)
    BIN_DIR      := bin/debug/asan
    LIB_DIR      := arklib/debug/asan
    TEST_OUT_DIR := tests/out/debug/asan
else ifdef MSAN
    BUILD_MODE   := debug
    CFLAGS       += $(CFLAGS_DBG) $(SANITIZE_MSAN)
    BIN_DIR      := bin/debug/msan
    LIB_DIR      := arklib/debug/msan
    TEST_OUT_DIR := tests/out/debug/msan
else ifdef TSAN
    BUILD_MODE   := debug
    CFLAGS       += $(CFLAGS_DBG) $(SANITIZE_TSAN)
    BIN_DIR      := bin/debug/tsan
    LIB_DIR      := arklib/debug/tsan
    TEST_OUT_DIR := tests/out/debug/tsan
else ifdef RELEASE
    BUILD_MODE   := release
    CFLAGS       += $(CFLAGS_REL)
    LDFLAGS      += $(LTOFLAGS)   # LTO must also be passed to the linker
    BIN_DIR      := bin/release
    LIB_DIR      := arklib/release
    TEST_OUT_DIR := tests/out/release
else ifdef ASM_DBG
    # Assembly output only (used by asm_% targets). No LTO, so -S emits real
    # assembly instead of LLVM IR.
    BUILD_MODE   := debug
    CFLAGS       += $(CFLAGS_DBG)
    BIN_DIR      := bin/asm/debug
    LIB_DIR      := arklib/asm/debug
    TEST_OUT_DIR := tests/asm/debug
else ifdef ASM_REL
    BUILD_MODE   := release
    CFLAGS       += $(CFLAGS_REL_NOLTO)
    BIN_DIR      := bin/asm/release
    LIB_DIR      := arklib/asm/release
    TEST_OUT_DIR := tests/asm/release
else
    # Default to release when no mode is given
    BUILD_MODE   := release
    CFLAGS       += $(CFLAGS_REL)
    LDFLAGS      += $(LTOFLAGS)
    BIN_DIR      := bin/release
    LIB_DIR      := arklib/release
    TEST_OUT_DIR := tests/out/release
endif

CFLAGS += -fmodule-map-file=$(abspath $(MODULEMAP)) \
          -fmodules-cache-path=$(abspath $(BIN_DIR))/modcache

# ------------------------------------------------------------------------------
# Files & targets
# ------------------------------------------------------------------------------
STATIC_TARGET := $(LIB_DIR)/libarklib.a
SHARED_TARGET := $(LIB_DIR)/libarklib.so

# Find all source and test files
SRC_FILES     := $(shell find $(SRC_DIR) -type f -name "*.c")
TEST_FILES    := $(shell find $(TEST_DIR) -type f -name "*.c" 2>/dev/null)

# Object files from main sources
OBJ_FILES     := $(patsubst $(SRC_DIR)/%.c, $(BIN_DIR)/%.o, $(SRC_FILES))

# BlocksRuntime objects
BLOCK_OBJS    := $(BIN_DIR)/BlocksRuntime/runtime.o $(BIN_DIR)/BlocksRuntime/data.o
OBJ_FILES     += $(BLOCK_OBJS)

# Optional opengltv objects
ifeq ($(WITH_OPENGLTV),1)
OPENGLTV_SRCS := $(wildcard $(OPENGLTV_DIR)/*.c)
OBJ_FILES     += $(patsubst $(OPENGLTV_DIR)/%.c, $(BIN_DIR)/opengltv/%.o, $(OPENGLTV_SRCS))
endif

# Dependency files (.d) generated alongside .o files
DEP_FILES     := $(OBJ_FILES:.o=.d)

# Targets that are not actual files
.PHONY: all clean install test debug release asan msan tsan

# ------------------------------------------------------------------------------
# Top-level targets
# ------------------------------------------------------------------------------
all: $(STATIC_TARGET) $(SHARED_TARGET)

# Mode shortcuts: `make debug`, `make asan`, ...
debug:
	@$(MAKE) DEBUG=1 all
release:
	@$(MAKE) RELEASE=1 all
bds:
	@$(MAKE) BDS=1 all
asan:
	@$(MAKE) ASAN=1 all
msan:
	@$(MAKE) MSAN=1 all
tsan:
	@$(MAKE) TSAN=1 all

# Create necessary directories
$(BIN_DIR) $(LIB_DIR) $(TEST_OUT_DIR):
	@mkdir -p $@

# Compile main sources .c -> .o
$(BIN_DIR)/%.o: $(SRC_DIR)/%.c | $(BIN_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(CSTD) $(CFLAGS) -fmodule-name=arklib -c $< -o $@ $(DEPFLAGS) $(@:.o=.d)

# Compile BlocksRuntime sources .c -> .o
$(BIN_DIR)/BlocksRuntime/%.o: $(BLOCKS_DIR)/%.c | $(BIN_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(CSTD) $(CFLAGS) -I$(BLOCKS_DIR) -c $< -o $@ $(DEPFLAGS) $(@:.o=.d)

$(BIN_DIR)/BlocksRuntime/%.o: CFLAGS += -Wno-unused-parameter -Wno-unused-function

# Compile opengltv sources .c -> .o (only linked when WITH_OPENGLTV=1)
$(BIN_DIR)/opengltv/%.o: $(OPENGLTV_DIR)/%.c | $(BIN_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(CSTD) $(CFLAGS) -I$(OPENGLTV_DIR) -c $< -o $@ $(DEPFLAGS) $(@:.o=.d)

$(BIN_DIR)/opengltv/%.o: CFLAGS += -Wno-unused-parameter -Wno-unused-function

# Static library
$(STATIC_TARGET): $(OBJ_FILES) | $(LIB_DIR)
	$(AR) rcs $@ $^

# Shared library
$(SHARED_TARGET): $(OBJ_FILES) | $(LIB_DIR)
	$(CC) -shared $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Rebuild everything when the module map changes
$(OBJ_FILES): $(MODULEMAP)

# Clang records module maps as plain prerequisites in the generated .d files,
# sometimes with bare relative names (e.g. "module.modulemap"). Treat any
# *.modulemap that has no other rule as always up to date so a stale or oddly
# pathed entry can never break the build.
%.modulemap: ;

# Install headers and libraries (optional)
install: all
	@echo "Installing headers to $(DESTDIR)$(PREFIX)/include/ark..."
	install -d $(DESTDIR)$(PREFIX)/include/ark
	cp -r $(INCLUDE_DIR)/. $(DESTDIR)$(PREFIX)/include/ark/
	@echo "Installing libraries to $(DESTDIR)$(PREFIX)/lib..."
	install -d $(DESTDIR)$(PREFIX)/lib
	install -m 644 $(STATIC_TARGET) $(DESTDIR)$(PREFIX)/lib/
	install -m 755 $(SHARED_TARGET) $(DESTDIR)$(PREFIX)/lib/
	@echo "Installation complete."

# Include auto-generated dependency files (if they exist)
-include $(DEP_FILES)

# Clean build artifacts (removes ALL modes, not just the current one)
clean:
	rm -rf bin arklib tests/out tests/asm

# ------------------------------------------------------------------------------
# Generic test runner: compile and execute any tests/%.c with the current mode.
# The test binary gets an absolute rpath to the library directory, so it runs
# without LD_LIBRARY_PATH (a relative $ORIGIN rpath would not resolve from
# tests/out/...).
# ------------------------------------------------------------------------------
run_%: $(STATIC_TARGET) $(SHARED_TARGET) | $(TEST_OUT_DIR)
	$(CC) $(CSTD) $(CFLAGS) $(TEST_DIR)/$*.c -o $(TEST_OUT_DIR)/$* \
		-L$(LIB_DIR) -larklib -Wl,-rpath,$(abspath $(LIB_DIR)) $(LDFLAGS)
	$(TEST_OUT_DIR)/$*

# Emit assembly for a test (use via asmd_% / asmr_%)
asm_%: | $(TEST_OUT_DIR)
	$(CC) $(CSTD) $(CFLAGS) -S $(TEST_DIR)/$*.c -o $(TEST_OUT_DIR)/$*.s

# ------------------------------------------------------------------------------
# Convenience targets that force a specific build mode and then run a test.
# (Pattern rules cannot be declared .PHONY; these never match a real file, so
# they always run.)
# Usage: make dbg_<test>    e.g. make dbg_main
#        make rel_<test>
#        make asan_<test>
#        make msan_<test>
#        make tsan_<test>
#        make asmd_<test>   (debug assembly   -> tests/asm/debug/<test>.s)
#        make asmr_<test>   (release assembly -> tests/asm/release/<test>.s)
# ------------------------------------------------------------------------------
dbg_%:
	@$(MAKE) DEBUG=1 run_$*
rel_%:
	@$(MAKE) RELEASE=1 run_$*
bds_%:
	@$(MAKE) BDS=1 run_$*
asan_%:
	@$(MAKE) ASAN=1 run_$*
msan_%:
	@$(MAKE) MSAN=1 run_$*
tsan_%:
	@$(MAKE) TSAN=1 run_$*
asmd_%:
	@$(MAKE) ASM_DBG=1 asm_$*
asmr_%:
	@$(MAKE) ASM_REL=1 asm_$*

# ------------------------------------------------------------------------------
# Run all tests using the current (default) build mode
# ------------------------------------------------------------------------------
TEST_NAMES := $(notdir $(basename $(TEST_FILES)))
test: all
	@$(MAKE) $(addprefix run_,$(TEST_NAMES))
