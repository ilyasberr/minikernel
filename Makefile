CC = gcc
# Options pour compiler sans OS (freestanding) [cite: 85, 86]
CFLAGS = -m32 -ffreestanding -fno-stack-protector -nostdlib -Iinclude

# Liste des fichiers objets à générer [cite: 90]
OBJS = boot/boot.o kernel/kernel.o drivers/screen.o drivers/keyboard.o lib/string.o

all: minikernel.bin

boot/boot.o: boot/boot.asm
	nasm -f elf32 $< -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Liaison des fichiers pour créer le binaire final [cite: 17, 18]
minikernel.bin: $(OBJS)
	ld -m elf_i386 -T linker.ld -o $@ $(OBJS)

# Commande pour lancer l'émulateur QEMU [cite: 18, 26]
run: minikernel.bin
	qemu-system-i386 -kernel minikernel.bin

clean:
	rm -f $(OBJS) minikernel.bin