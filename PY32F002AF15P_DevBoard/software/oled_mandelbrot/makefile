# ===================================================================================
# Project Makefile
# ===================================================================================
# Project:  PY32F002 Example
# Authors:  Stefan Wagner, frak0d
# Year:     2023
# URL:      https://github.com/wagiminator
# ===================================================================================
# Install toolchain:
#   sudo apt install build-essential gcc-arm-none-eabi
#   sudo apt install python3 python3-pip
#   pip install puyaisp
#
# Type "make flash" in the command line.
#
# For C++ see the commented CC and CFLAGS lines below
# ===================================================================================

# Files and Folders
PROJECT  = oled_mandelbrot
SOURCE   = src
OUTPUT   = bin
INCLUDE  = -I$(SOURCE)

# Microcontroller Settings
TARGET   = py32f002ax5
F_CPU    = 48000000
LDSCRIPT = ld/$(TARGET).ld
CPUARCH  = -mcpu=cortex-m0plus -mthumb

# Toolchain
PREFIX   = arm-none-eabi
CC       = $(PREFIX)-gcc
# CC       = $(PREFIX)-g++
OBJCOPY  = $(PREFIX)-objcopy
OBJDUMP  = $(PREFIX)-objdump
OBJSIZE  = $(PREFIX)-size
ISPTOOL  = puyaisp -f $(OUTPUT)/$(PROJECT).bin
# ISPTOOL  = pyocd load $(OUTPUT)/$(PROJECT).bin -t $(TARGET)

# NOTE: do not use -flto and -nostartfiles together for a C++ project (remove
# -nostartfiles from LDFLAGS). For C projects it saves 200 bytes of flash and
# 36 bytes of SRAM.

# Compiler Flags
CSTD    := $(shell $(CC) -std=gnu23 -E -x c /dev/null >/dev/null 2>&1 && echo gnu23 || echo gnu2x)
CFLAGS   = -Os -flto -std=$(CSTD) -Wall
# CFLAGS   = -Os -flto -std=c++26 -fno-exceptions -fno-rtti -Wall -Wno-volatile -Wno-register -fpermissive
CFLAGS  += $(INCLUDE) $(CPUARCH) -DF_CPU=$(F_CPU) -fdata-sections -ffunction-sections -fno-builtin -fno-common
LDFLAGS  = -T$(LDSCRIPT) -nostartfiles --specs=nano.specs --specs=nosys.specs
LDFLAGS += -Wl,--gc-sections,--build-id=none,--print-memory-usage
LDFLAGS += $(shell $(CC) -Wl,--no-warn-rwx-segments -Wl,--version >/dev/null 2>&1 && echo -Wl,--no-warn-rwx-segments)
CFILES   = $(wildcard $(SOURCE)/*.c) $(wildcard $(SOURCE)/*.cpp) $(wildcard $(SOURCE)/*.S)
CFILES  += $(wildcard $(SOURCE)/*/*.c) $(wildcard $(SOURCE)/*/*.cpp) $(wildcard $(SOURCE)/*/*.S)

# Symbolic Targets
help:
	@echo "Use the following commands:"
	@echo "make all       compile and build $(PROJECT).elf/.bin/.hex/.asm"
	@echo "make hex       compile and build $(PROJECT).hex"
	@echo "make asm       compile and disassemble to $(PROJECT).asm"
	@echo "make bin       compile and build $(PROJECT).bin"
	@echo "make flash     compile and upload to MCU"
	@echo "make clean     remove all build files"

$(OUTPUT)/$(PROJECT).elf: $(CFILES)
	@echo "Building $(OUTPUT)/$(PROJECT).elf ..."
	@mkdir -p $(OUTPUT)
	@$(CC) -o $@ $^ $(CFLAGS) $(LDFLAGS)

$(OUTPUT)/$(PROJECT).lst: $(OUTPUT)/$(PROJECT).elf
	@echo "Building $(OUTPUT)/$(PROJECT).lst ..."
	@$(OBJDUMP) -S $^ > $(OUTPUT)/$(PROJECT).lst

$(OUTPUT)/$(PROJECT).map: $(OUTPUT)/$(PROJECT).elf
	@echo "Building $(OUTPUT)/$(PROJECT).map ..."
	@$(OBJDUMP) -t $^ > $(OUTPUT)/$(PROJECT).map

$(OUTPUT)/$(PROJECT).bin: $(OUTPUT)/$(PROJECT).elf
	@echo "Building $(OUTPUT)/$(PROJECT).bin ..."
	@$(OBJCOPY) -O binary $< $(OUTPUT)/$(PROJECT).bin

$(OUTPUT)/$(PROJECT).hex: $(OUTPUT)/$(PROJECT).elf
	@echo "Building $(OUTPUT)/$(PROJECT).hex ..."
	@$(OBJCOPY) -O ihex $< $(OUTPUT)/$(PROJECT).hex

$(OUTPUT)/$(PROJECT).asm: $(OUTPUT)/$(PROJECT).elf
	@echo "Disassembling to $(OUTPUT)/$(PROJECT).asm ..."
	@$(OBJDUMP) -d $(OUTPUT)/$(PROJECT).elf > $(OUTPUT)/$(PROJECT).asm

all:	$(OUTPUT)/$(PROJECT).lst $(OUTPUT)/$(PROJECT).map $(OUTPUT)/$(PROJECT).bin $(OUTPUT)/$(PROJECT).hex $(OUTPUT)/$(PROJECT).asm size

elf:	$(OUTPUT)/$(PROJECT).elf

bin:	$(OUTPUT)/$(PROJECT).bin size removeelf

hex:	$(OUTPUT)/$(PROJECT).hex size removeelf

asm:	$(OUTPUT)/$(PROJECT).asm removeelf

flash:	$(OUTPUT)/$(PROJECT).bin size removeelf
	@echo "Uploading to MCU ..."
	@$(ISPTOOL)

clean:
	@echo "Cleaning all up ..."
	@rm -rf $(OUTPUT)

size:
	@echo "------------------"
	@echo "FLASH: $(shell $(OBJSIZE) -d $(OUTPUT)/$(PROJECT).elf | awk '/[0-9]/ {print $$1 + $$2}') bytes"
	@echo "SRAM:  $(shell $(OBJSIZE) -d $(OUTPUT)/$(PROJECT).elf | awk '/[0-9]/ {print $$2 + $$3}') bytes"
	@echo "------------------"

removeelf:
	@echo "Removing $(OUTPUT)/$(PROJECT).elf ..."
	@rm -f $(OUTPUT)/$(PROJECT).elf
