DEBUG_FLAGS = -D__FINAL__=1
LOG_TYPE = -D__USE_PRINTF__
BUILD_TYPE = _final

ifeq ($(DEBUG),1)
    DEBUG_FLAGS = -D__FINAL__=0
    BUILD_TYPE = _debug
endif

TYPE         := $(BUILD_TYPE)
FINAL        := $(DEBUG_FLAGS)
BUILD_DIR    := $(CURDIR)/../../build/device
OUTPUT_PRX   := arab_cars_spawner
TARGET       := $(BUILD_DIR)/$(OUTPUT_PRX)
TARGET_ELF   := $(BUILD_DIR)/$(OUTPUT_PRX)
TOOLCHAIN    := $(OO_PS4_TOOLCHAIN)
GH_SDK       := $(GOLDHEN_SDK)
PROJDIR      := source
INTDIR       := build
COMMON_DIR   := ../../common

LIBS := --start-group -lSceLibcInternal -lSceGnmDriver -lSceVideoOut -lGoldHEN_Hook -lkernel -lSceSysmodule -lc++ -lc++abi -lunwind --end-group
EXTRAFLAGS := $(DEBUG_FLAGS) $(LOG_TYPE) -Wall

CFILES := $(wildcard $(PROJDIR)/*.c)
CPPFILES := $(wildcard $(PROJDIR)/*.cpp)
CORE_CPPFILES := ../../src/menu_model.cpp ../../src/menu_controller.cpp ../../src/menu_view_model.cpp ../../src/menu_input_command_sink.cpp ../../src/menu_runtime_bridge.cpp
COBJS := $(patsubst $(PROJDIR)/%.c,$(INTDIR)/%.o,$(CFILES))
CPPOBJS := $(patsubst $(PROJDIR)/%.cpp,$(INTDIR)/%.o,$(CPPFILES))
CORE_OBJS := $(patsubst ../../src/%.cpp,$(INTDIR)/core_%.o,$(CORE_CPPFILES))
OBJS := $(COBJS) $(CPPOBJS) $(CORE_OBJS)

ifeq ($(shell uname -s),Linux)
CC := clang
CXX := clang++
LD := ld.lld
CDIR := linux
else ifeq ($(shell uname -s),Darwin)
CC := /usr/local/opt/llvm/bin/clang
CXX := /usr/local/opt/llvm/bin/clang++
LD := /usr/local/opt/llvm/bin/ld.lld
CDIR := macos
else
$(error Unsupported build host: $(shell uname -s))
endif

CFLAGS := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -c $(EXTRAFLAGS) -isysroot $(TOOLCHAIN) -isystem $(TOOLCHAIN)/include -I$(GH_SDK)/include -I$(COMMON_DIR) -I../../include
CXXFLAGS := $(CFLAGS) -D_POSIX_C_SOURCE=200809L -std=c++17 -isystem $(TOOLCHAIN)/include/c++/v1
LDFLAGS := -m elf_x86_64 -pie --script $(TOOLCHAIN)/link.x -e _init --eh-frame-hdr -L$(TOOLCHAIN)/lib -L$(GH_SDK) $(LIBS)

.PHONY: all clean build-info
.DEFAULT_GOAL := all

all: build-info $(BUILD_DIR) $(INTDIR)/plugin_common.o $(TARGET).prx

$(BUILD_DIR):
	mkdir -p $@

$(INTDIR):
	mkdir -p $@

build-info:
	mkdir -p $(COMMON_DIR)
	printf '#define GIT_COMMIT "%s"\n' "$$(git -C ../.. rev-parse HEAD 2>/dev/null || echo unknown)" > $(COMMON_DIR)/git_ver.h
	printf '#define GIT_VER "arab-cars-spawner"\n' >> $(COMMON_DIR)/git_ver.h
	printf '#define GIT_NUM 0\n' >> $(COMMON_DIR)/git_ver.h
	printf '#define BUILD_DATE "%s"\n' "$$(date -u '+%b %d %Y @ %T UTC')" >> $(COMMON_DIR)/git_ver.h

$(INTDIR)/plugin_common.o: $(COMMON_DIR)/plugin_common.c $(COMMON_DIR)/plugin_common.h $(COMMON_DIR)/git_ver.h | $(INTDIR)
	$(CC) $(CFLAGS) -o $@ $<

$(INTDIR)/%.o: $(PROJDIR)/%.c | $(INTDIR)
	$(CC) $(CFLAGS) -I$(PROJDIR) -o $@ $<

$(INTDIR)/%.o: $(PROJDIR)/%.cpp | $(INTDIR)
	$(CXX) $(CXXFLAGS) -I$(PROJDIR) -o $@ $<

$(INTDIR)/core_%.o: ../../src/%.cpp | $(INTDIR)
	$(CXX) $(CXXFLAGS) -o $@ $<

$(TARGET).prx: $(OBJS) $(INTDIR)/plugin_common.o
	$(LD) $(GH_SDK)/build/crtprx.o $(OBJS) $(INTDIR)/plugin_common.o -o $(TARGET_ELF).elf $(LDFLAGS)
	$(TOOLCHAIN)/bin/$(CDIR)/create-fself -in=$(TARGET_ELF).elf -out=$(TARGET_ELF).oelf --lib=$@ --paid 0x3800000000000011
	test -s $@

clean:
	rm -rf $(BUILD_DIR)/$(OUTPUT_PRX)* $(INTDIR)
