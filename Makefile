# Build the host ramdisk assembler, stage1, stage2 and the exploit image.
#
# Usage:
#   make [TARGET=targets/<board>/<iBoot-version>]
#
# TARGET defaults to the ./target symlink. Output is written to
# build/targets/<board>/<iBoot-version>/exploit.dmg.

TARGET		?= target

ifneq ($(MAKECMDGOALS),clean)
ifeq ($(wildcard $(TARGET)/config.h),)
$(error TARGET '$(TARGET)' not found; set TARGET=targets/... or create ./target symlink)
endif
include $(TARGET)/env
endif

STAGE1_BASE	:= $(strip $(TARGET_STAGE1_BASE))
STAGE2_BASE	:= $(strip $(TARGET_STAGE2_BASE))
STAGE2_BASE	:= $(if $(STAGE2_BASE),$(STAGE2_BASE),0x84000000)

TARGET_REAL	:= $(shell cd "$(TARGET)" 2>/dev/null && pwd -P)
BUILD_DIR	:= build/$(patsubst $(CURDIR)/%,%,$(TARGET_REAL))
OUTPUT		:= $(BUILD_DIR)/exploit.dmg

CROSS_COMPILE	?= arm-none-eabi-
ARM_CC		:= $(CROSS_COMPILE)gcc
ARM_LD		:= $(CROSS_COMPILE)ld
ARM_NM		:= $(CROSS_COMPILE)nm
ARM_OBJCOPY	:= $(CROSS_COMPILE)objcopy

HOSTCC		?= cc
HOSTCFLAGS	?= -O2 -std=c11 -Wall -Wextra -Wpedantic

ARM_CFLAGS	:= -march=armv7-a -mthumb -Os -ffreestanding -fno-builtin \
		   -nostdlib -fno-pic -fno-pie
ARM_CPPFLAGS	:= -I. -include $(TARGET)/config.h

RDSK		:= build/rdsk

all: $(OUTPUT)

$(RDSK): main.c rdsk.c rdsk.h
	@mkdir -p $(@D)
	$(HOSTCC) $(HOSTCFLAGS) main.c rdsk.c -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: %.c funcs.h $(TARGET)/config.h
	@mkdir -p $(@D)
	$(ARM_CC) $(ARM_CFLAGS) $(ARM_CPPFLAGS) -c $< -o $@

$(BUILD_DIR)/stage1.o: $(TARGET)/stage1.S $(TARGET)/config.h
	@mkdir -p $(@D)
	$(ARM_CC) -x assembler-with-cpp $(ARM_CFLAGS) $(ARM_CPPFLAGS) \
		-DSTAGE2_BASE=$(STAGE2_BASE) -c $< -o $@

$(BUILD_DIR)/stage1.elf: $(BUILD_DIR)/stage1.o $(TARGET)/env
	$(ARM_LD) -Ttext=$(STAGE1_BASE) -e _start $< -o $@

$(BUILD_DIR)/stage1.bin: $(BUILD_DIR)/stage1.elf
	$(ARM_OBJCOPY) -O binary $< $@

$(BUILD_DIR)/stage2.elf: $(BUILD_DIR)/stage2.o $(BUILD_DIR)/heap_repair.o $(TARGET)/env
	$(ARM_LD) -Ttext=$(STAGE2_BASE) -e start $(BUILD_DIR)/stage2.o \
		$(BUILD_DIR)/heap_repair.o -o $@
	@entry=$$($(ARM_NM) -n $@ | awk '$$2 == "T" && $$3 == "start" { print $$1; exit }'); \
	 expected=$$(printf '%08x' $$(( $(STAGE2_BASE) ))); \
	 if [ "$$entry" != "$$expected" ]; then \
		echo "stage2: entry point 'start' at 0x$$entry, expected 0x$$expected" >&2; \
		exit 1; \
	 fi

$(BUILD_DIR)/stage2.bin: $(BUILD_DIR)/stage2.elf
	$(ARM_OBJCOPY) -O binary $< $@

$(OUTPUT): $(RDSK) $(BUILD_DIR)/stage1.bin $(BUILD_DIR)/stage2.bin $(TARGET)/base.dmg $(TARGET)/env
	$(RDSK) $(TARGET) $(BUILD_DIR)/stage1.bin $(BUILD_DIR)/stage2.bin $@

clean:
	rm -rf build

.PHONY: all clean
.DELETE_ON_ERROR:
