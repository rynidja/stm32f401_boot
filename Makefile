SRC := startup.c main.c
LINKER_SCRIPT := stm32f401rc.ld
MCU = STM32F401xC
CPU = cortex-m4

CC = arm-none-eabi-gcc
OPT = -mcpu=$(CPU) -D$(MCU) -T $(LINKER_SCRIPT) -Os -nostdlib
BUILD_DIR = ./dist/


all: build

build:
	mkdir -p $(BUILD_DIR)
	$(CC) $(OPT) $(SRC) -o $(BUILD_DIR)/firmware.elf

clean:
	rm $(BUILD_DIR)/*
