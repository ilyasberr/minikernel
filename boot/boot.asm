[bits 32]

section .multiboot
    dd 0x1BADB002        ; magic number GRUB
    dd 0x00              ; flags
    dd -(0x1BADB002)     ; checksum

section .text
[global _start]

_start:
    call kernel_main     ; appelle kernel C
    hlt                  ; arrête le CPU si kernel_main retourne