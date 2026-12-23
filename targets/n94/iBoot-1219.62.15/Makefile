TARGET_STAGE1_BASE ?= 0x9FF3C8FC
TARGET_STAGE2_BASE ?= 0x84000000

CC      := xcrun --sdk iphoneos clang
CFLAGS  := -arch armv7 -mcpu=cortex-a9 -mthumb -Os -Wl,-preload -Wl,-segalign,0x4 -nostdlib -static -e _start -include config.h

all: stage1.bin

stage1.o: stage1.S
	$(CC) $(CFLAGS) -Wl,-image_base,$(TARGET_STAGE1_BASE) -DSTAGE2_BASE=$(TARGET_STAGE2_BASE) stage1.S -o $@

stage1.bin: stage1.o
	python3 ../../../tools/extract_text.py stage1.o stage1.bin

clean:
	rm -f stage1.o stage1.bin
