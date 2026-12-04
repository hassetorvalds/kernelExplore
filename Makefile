CROSS   := riscv64-linux-gnu-
CC      := $(CROSS)gcc
AS      := $(CROSS)as
LD      := $(CROSS)ld
QEMU    := qemu-system-riscv64

CFLAGS  := -mcmodel=medany -ffreestanding -fno-stack-protector -Wall -Wextra
OBJS    := boot.o trap_entry.o trap.o kmain.o timer.o

kernel.elf: $(OBJS) linker.ld
	$(LD) -T linker.ld -o $@ $(OBJS)

%.o: %.S
	$(AS) -o $@ $<

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

run: kernel.elf
	$(QEMU) -machine virt -bios none -kernel kernel.elf -nographic

clean:
	rm -f *.o kernel.elf

.PHONY: run clean
