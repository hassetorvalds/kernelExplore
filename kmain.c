#define UART0_BASE 0x10000000

void uart_putc(char c) {
    *(volatile char *)UART0_BASE = c;
}

void uart_puts(const char *s) {
    while (*s) {
        uart_putc(*s);
        s++;
    }
}

void uart_puthex(unsigned long v) {
    uart_puts("0x");
    for (int i = 60; i >= 0; i -= 4) {
        unsigned int nibble = (v >> i) & 0xF;
        uart_putc(nibble < 10 ? '0' + nibble : 'a' + nibble - 10);
    }
}

void kmain(void) {
    uart_puts("before ecall\n");
    asm volatile("ecall");
    uart_puts("after ecall\n");
    while (1);
}
