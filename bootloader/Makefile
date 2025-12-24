# Makefile - ARM64 Bootloader Build System

# Toolchain
CC      = aarch64-linux-gnu-gcc
AS      = aarch64-linux-gnu-as
LD      = aarch64-linux-gnu-ld
OBJCOPY = aarch64-linux-gnu-objcopy
OBJDUMP = aarch64-linux-gnu-objdump

# Directories
SRC_DIR     = arch/arm64
INCLUDE_DIR = include
BUILD_DIR   = build

# Source files
SRCS = $(SRC_DIR)/boot.s \
       $(SRC_DIR)/entry.S \
       $(SRC_DIR)/uart.c \
       $(SRC_DIR)/mmu.c \
       $(SRC_DIR)/cpu.c \
       $(SRC_DIR)/memory.c \
       $(SRC_DIR)/string.c \
       main.c

# Object files
OBJS = $(SRCS:%.c=$(BUILD_DIR)/%.o)
OBJS := $(OBJS:%.s=$(BUILD_DIR)/%.o)
OBJS := $(OBJS:%.S=$(BUILD_DIR)/%.o)

# Flags
CFLAGS   = -I$(INCLUDE_DIR) -nostdlib -nostartfiles -ffreestanding \
           -mgeneral-regs-only -O2 -Wall -Wextra
ASFLAGS  = -I$(INCLUDE_DIR)
LDFLAGS  = -T $(SRC_DIR)/link.ld -Map $(BUILD_DIR)/bootloader.map

# Targets
TARGET_ELF = $(BUILD_DIR)/bootloader.elf
TARGET_BIN = $(BUILD_DIR)/bootloader.bin

.PHONY: all clean run debug

all: $(TARGET_BIN)

$(TARGET_BIN): $(TARGET_ELF)
	$(OBJCOPY) -O binary $< $@

$(TARGET_ELF): $(OBJS)
	$(LD) $(LDFLAGS) $^ -o $@

# Compile C files
$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Compile assembly files
$(BUILD_DIR)/%.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.S
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)/*

run: $(TARGET_BIN)
	qemu-system-aarch64 \
		-M virt \
		-cpu cortex-a57 \
		-kernel $(TARGET_BIN) \
		-nographic \
		-serial mon:stdio

debug: $(TARGET_BIN)
	qemu-system-aarch64 \
		-M virt \
		-cpu cortex-a57 \
		-kernel $(TARGET_BIN) \
		-nographic \
		-serial mon:stdio \
		-S -s

dump: $(TARGET_ELF)
	$(OBJDUMP) -D $(TARGET_ELF) > $(BUILD_DIR)/bootloader.dis

size: $(TARGET_ELF)
	$(OBJDUMP) -h $(TARGET_ELF)
	@echo "Binary size:"
	@wc -c $(TARGET_BIN)
