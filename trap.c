void uart_putc(char c);
void uart_puts(const char *s);
void uart_puthex(unsigned long v);

void trap_handler(void) {
    unsigned long mcause, mepc;
    asm volatile("csrr %0, mcause" : "=r"(mcause));
    asm volatile("csrr %0, mepc"   : "=r"(mepc));

    uart_puts("trap! mcause=");
    uart_puthex(mcause);
    uart_puts(" mepc=");
    uart_puthex(mepc);
    uart_putc('\n');

    /* 跳过触发 trap 的 ecall 指令（4 字节） */
    asm volatile("csrw mepc, %0" :: "r"(mepc + 4));
}
