//#Config:default
//#LinkerScript:linker-script-insert-missing.ld
//#ExpectError:.no_such_section
//#CompArgs:-fPIE
//#LinkArgs:-no-pie

//#Config:discard-only
//#LinkerScript:linker-script-insert-missing-discard.ld
//#ExpectError:.no_such_section
//#CompArgs:-fPIE
//#LinkArgs:-no-pie

int data_var = 1;
__attribute__((section(".data.custom"), used)) int custom_var = 2;

void _start(void) {}
