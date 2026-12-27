
CC = gcc

CFLAGS = -m32 -std=gnu11 -O2 \
         -ffreestanding \
         -fno-stack-protector \
         -fno-pic -fno-pie \
         -fno-unwind-tables \
         -fno-asynchronous-unwind-tables \
         -Wall -Wextra -Werror

LDFLAGS = -m32 -T linker.ld \
          -ffreestanding \
          -nostdlib -no-pie \
          -Wl,--build-id=none \
          -Wl,-Map=$(BUILD)/kernel.map

BUILD = build
ISO_DIR = $(BUILD)/isodir

KERNEL = $(BUILD)/kernel.elf
ISO = $(BUILD)/ox-kernel.iso

all: $(ISO)

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/boot.o: boot/boot.s | $(BUILD)
	$(CC) -m32 -c $< -o $@

$(BUILD)/kernel.o: kernel/kernel.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(KERNEL): $(BUILD)/boot.o $(BUILD)/kernel.o linker.ld
	$(CC) $(LDFLAGS) -o $@ \
	    $(BUILD)/boot.o $(BUILD)/kernel.o -lgcc

check: $(KERNEL)
	grub-file --is-x86-multiboot $(KERNEL)

$(ISO): $(KERNEL) grub/grub.cfg
	mkdir -p $(ISO_DIR)/boot/grub
	cp $(KERNEL) $(ISO_DIR)/boot/kernel.elf
	cp grub/grub.cfg $(ISO_DIR)/boot/grub/grub.cfg
	grub-mkrescue -o $@ $(ISO_DIR)

run: $(ISO)
	qemu-system-i386 -cdrom $(ISO) -m 128M

clean:
	rm -rf $(BUILD)

.PHONY: all check run clean
