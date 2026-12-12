SECTIONS {
    /DISCARD/ : { *(.data.custom) }
} INSERT AFTER .no_such_section;
