#define UART0_BASE 0x10000000

/* ---------- UART 输出函数定义 ---------- */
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

/* ---------- 外部声明 ---------- */
void timer_init(void);

/* ---------- 主函数 ---------- */
void kmain(void) {
    uart_puts("timer test start\n");
    timer_init();

    unsigned long count = 0;
    while (1) {
        count++;
        if (count % 50000000UL == 0) {
            uart_puts("main loop: ");
            uart_puthex(count);
            uart_putc('\n');
        }
    }
}
