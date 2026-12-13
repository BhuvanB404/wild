//#Config:progbits-after-bss
//#ReferenceLinkers:lld
//#LinkerScript:progbits-after-bss.ld
//#Object:runtime.c
//#CompArgs:-fPIE -DTEST_PROGBITS_AFTER_BSS
//#LinkArgs:-no-pie --gc-sections

//#Config:builtin-init-array
//#ReferenceLinkers:lld
//#Mode:dynamic
//#LinkerScript:builtin-init-array.ld
//#Object:runtime.c
//#Object:init.c
//#ExpectDynamic:DT_INIT_ARRAY
//#ExpectDynamic:DT_INIT_ARRAYSZ
//#ExpectDynamic:DT_FINI_ARRAY
//#ExpectDynamic:DT_FINI_ARRAYSZ
//#CompArgs:-fPIE -DTEST_BUILTIN_INIT_ARRAY
//#LinkArgs:-pie --gc-sections

//#Config:phdrs
//#ReferenceLinkers:lld
//#LinkerScript:phdrs-insert.ld
//#LinkerScript:phdrs-full.ld
//#Object:runtime.c
//#ExpectProgramHeader:LOAD flags=RX,sections=[.text]
//#ExpectProgramHeader:LOAD flags=RW,sections=[.data,.data.after,.data.before_bss,.bss,.bss.after,*]
//#DiffIgnore:segment.LOAD.RW.alignment
//#CompArgs:-fPIE -fno-asynchronous-unwind-tables -DTEST_PHDRS
//#LinkArgs:-no-pie --gc-sections

//#Config:duplicate-and-leading-dot
//#ReferenceLinkers:bfd
//#LinkerScript:duplicate-and-leading-dot.ld
//#Object:runtime.c
//#CompArgs:-fPIE -DTEST_DUP_AND_DOT
//#LinkArgs:-no-pie --gc-sections

#include <stddef.h>
#include <stdint.h>

#include "../common/runtime.h"

#ifdef TEST_PROGBITS_AFTER_BSS

uint8_t reg_bss[257];
__attribute__((section(".data.after_bss"), used)) static uint64_t after_bss_val =
    0x1122334455667788ULL;

void _start(void) {
  runtime_init();

  for (size_t i = 0; i < sizeof(reg_bss); i++) {
    if (reg_bss[i] != 0) {
      exit_syscall(1);
    }
  }
  if (after_bss_val != 0x1122334455667788ULL) {
    exit_syscall(2);
  }
  if ((uintptr_t)&after_bss_val <= (uintptr_t)reg_bss) {
    exit_syscall(3);
  }
  reg_bss[0] = 0xAA;
  after_bss_val = 0x55;
  if (reg_bss[0] != 0xAA || after_bss_val != 0x55) {
    exit_syscall(4);
  }

  exit_syscall(42);
}

#elif defined(TEST_BUILTIN_INIT_ARRAY)

#include "../common/init.h"

static int regular_data = 10;
static int ctor_ran = 0;

__attribute__((constructor)) static void test_ctor(void) { ctor_ran = 1; }
__attribute__((destructor)) static void test_dtor(void) {}

void _start(void) {
  runtime_init();
  call_init_functions();

  if (ctor_ran != 1) {
    exit_syscall(1);
  }
  regular_data = 20;
  if (regular_data != 20) {
    exit_syscall(2);
  }

  exit_syscall(42);
}

#elif defined(TEST_PHDRS)

int regular_data = 10;
int regular_bss = 0;

__attribute__((section(".data.before_bss"), used)) static uint64_t before_bss = 7;
__attribute__((section(".data.after"), used)) static uint64_t after_data = 33;
__attribute__((section(".bss.after"), used)) static uint64_t after_bss = 0;

void _start(void) {
  runtime_init();

  if (regular_data != 10 || regular_bss != 0 || before_bss != 7 || after_data != 33 ||
      after_bss != 0) {
    exit_syscall(1);
  }
  if ((uintptr_t)&after_data <= (uintptr_t)&regular_data) {
    exit_syscall(2);
  }
  if ((uintptr_t)&before_bss <= (uintptr_t)&after_data ||
      (uintptr_t)&before_bss >= (uintptr_t)&regular_bss) {
    exit_syscall(3);
  }
  if ((uintptr_t)&after_bss <= (uintptr_t)&regular_bss) {
    exit_syscall(4);
  }
  after_data = 44;
  before_bss = 17;
  after_bss = 99;
  if (after_data != 44 || before_bss != 17 || after_bss != 99) {
    exit_syscall(5);
  }

  exit_syscall(42);
}

#elif defined(TEST_DUP_AND_DOT)

int regular_data = 1;
const int regular_ro = 2;

__attribute__((section(".foo.1"), used)) static uint64_t foo_1 = 11;
__attribute__((section(".foo.2"), used)) static uint64_t foo_2 = 22;
__attribute__((section(".data.aligned"), used)) static uint64_t aligned_val = 33;
__attribute__((section(".ro.custom"), used)) static const uint64_t ro_val = 44;

extern char __before_aligned[];
extern char __before_ro[];

void _start(void) {
  runtime_init();

  if (regular_data != 1 || regular_ro != 2 || foo_1 != 11 || foo_2 != 22 || aligned_val != 33 ||
      ro_val != 44) {
    exit_syscall(1);
  }
  if (((uintptr_t)&aligned_val & 63) != 0) {
    exit_syscall(2);
  }
  if ((uintptr_t)__before_aligned != (uintptr_t)&aligned_val) {
    exit_syscall(3);
  }
  if ((uintptr_t)__before_ro == 0 || (uintptr_t)__before_ro != (uintptr_t)&ro_val) {
    exit_syscall(4);
  }

  exit_syscall(42);
}

#endif
