ENTRY(_start)
SECTIONS {
    . = 1M;          /* Le kernel commence à 1Mo */
    .text : { *(.text) }
    .data : { *(.data) }
    .bss  : { *(.bss)  }
}