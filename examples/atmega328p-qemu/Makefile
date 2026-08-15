ROOT := ../..
BUILD := build
TARGET := nuse-atmega328p

AVR_CC ?= avr-gcc
AVR_OBJCOPY ?= avr-objcopy
AVR_SIZE ?= avr-size
QEMU ?= qemu-system-avr

MCU ?= atmega328p
F_CPU ?= 16000000UL

KERNEL_SRCS := $(filter-out $(ROOT)/src/nuse_config.c,$(wildcard $(ROOT)/src/*.c))
SRCS := $(KERNEL_SRCS) $(ROOT)/ports/avr/nuse_avr.c nuse_config.c nuse_application.c
OBJS := $(addprefix $(BUILD)/,$(notdir $(SRCS:.c=.o)))

CPPFLAGS += -DNUSE_TARGET=NUSE_TARGET_AVR
CPPFLAGS += -DF_CPU=$(F_CPU)
CPPFLAGS += -include $(CURDIR)/nuse_config.h
CPPFLAGS += -I$(ROOT)/src -I$(ROOT)/ports/avr -I$(CURDIR)

CFLAGS += -std=gnu99 -Os -g -mmcu=$(MCU)
CFLAGS += -ffunction-sections -fdata-sections
CFLAGS += -Wall -Wextra -Wno-main
CFLAGS += -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast

LDFLAGS += -mmcu=$(MCU) -Wl,--gc-sections

vpath %.c $(ROOT)/src $(ROOT)/ports/avr $(CURDIR)

.PHONY: all clean run size

all: $(BUILD)/$(TARGET).elf $(BUILD)/$(TARGET).hex size

$(BUILD):
	mkdir -p $@

$(BUILD)/%.o: %.c | $(BUILD)
	$(AVR_CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BUILD)/$(TARGET).elf: $(OBJS)
	$(AVR_CC) $(LDFLAGS) $^ -o $@

$(BUILD)/$(TARGET).hex: $(BUILD)/$(TARGET).elf
	$(AVR_OBJCOPY) -O ihex -R .eeprom $< $@

size: $(BUILD)/$(TARGET).elf
	$(AVR_SIZE) -C --mcu=$(MCU) $<

run: $(BUILD)/$(TARGET).elf
	$(QEMU) -M uno -nographic -monitor none -serial stdio -bios $<

clean:
	rm -rf $(BUILD)
