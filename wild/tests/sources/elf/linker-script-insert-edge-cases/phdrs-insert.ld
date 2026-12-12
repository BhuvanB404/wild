SECTIONS {
    .data.after : {
        KEEP(*(.data.after))
    }
} INSERT AFTER .data;

SECTIONS {
    .data.before_bss : {
        KEEP(*(.data.before_bss))
    }
} INSERT BEFORE .bss;

SECTIONS {
    .bss.after : {
        KEEP(*(.bss.after))
    }
} INSERT AFTER .bss;
