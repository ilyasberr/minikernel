CC = gcc
CFLAGS = -m32 -ffreestanding -fno-stack-protector -nostdlib -Iinclude

SRC = kernel/kernel.c drivers/screen.c drivers/keyboard.c lib/string.c
OBJ = $(SRC:.c=.o) boot/boot.o

all: minikernel.iso

boot/boot.o: boot/boot.asm
	nasm -f elf32 boot/boot.asm -o boot/boot.o

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

minikernel.bin: $(OBJ)
	$(CC) -m32 -nostdlib -T linker.ld -o $@ $(OBJ)

minikernel.iso: minikernel.bin
	mkdir -p iso/boot/grub
	cp minikernel.bin iso/boot/
	echo -e 'set timeout=0\nset default=0\nmenuentry "MiniKernel" {\n  multiboot /boot/minikernel.bin\n  boot\n}' > iso/boot/grub/grub.cfg
	grub-mkrescue -o minikernel.iso iso

run: minikernel.iso
	qemu-system-x86_64 -cdrom minikernel.iso

clean:
	rm -f $(OBJ) minikernel.bin minikernel.iso
	rm -rf iso/