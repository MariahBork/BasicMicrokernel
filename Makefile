CROSS = riscv64-unknown-elf-
CC = $(CROSS)gcc
LD = $(CROSS)ld
CFLAGS = -march=rv64gc -mabi=lp64 -mcmodel=medany -msmall-data-limit=0 -ffreestanding -nostdlib -nostartfiles -fno-stack-protector -Wall

OBJS = start.o trap_entry.o context.o main.o uart.o memory.o task.o scheduler.o trap.o timer.o

all: kernel.elf

kernel.elf: $(OBJS)
	$(LD) -T linker.ld $(OBJS) -o kernel.elf

%.o: boot/%.S
	$(CC) $(CFLAGS) -Iinclude -c $< -o $@

%.o: kernel/%.S
	$(CC) $(CFLAGS) -Iinclude -c $< -o $@

%.o: kernel/%.c
	$(CC) $(CFLAGS) -Iinclude -c $< -o $@

clean:
	rm -f *.o kernel.elf

run: kernel.elf
	qemu-system-riscv64 -machine virt -m 128M -nographic -bios default -kernel kernel.elf

.PHONY: all clean run
