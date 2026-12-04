void uart_putc(char c);
void uart_puts(const char *s);
void uart_puthex(unsigned long v);

#define CLINT_MTIMECMP   (0x2000000UL + 0x4000)
#define CLINT_MTIME      (0x2000000UL + 0xBFF8)
#define TIMER_INTERVAL   1000000UL

void trap_handler(void) {
    unsigned long mcause, mepc;
    asm volatile("csrr %0, mcause" : "=r"(mcause));
    asm volatile("csrr %0, mepc"   : "=r"(mepc));

    if (mcause & (1UL << 63)) {
        /* 最高位为 1：中断 */
        if ((mcause & 0xFF) == 7) {
            /* M-Mode timer interrupt，重排下一次闹钟 */
            volatile unsigned long *mtimecmp = (volatile unsigned long *)CLINT_MTIMECMP;
            volatile unsigned long *mtime    = (volatile unsigned long *)CLINT_MTIME;
            *mtimecmp = *mtime + TIMER_INTERVAL;
        }
        /* 中断返回时 mepc 保持不变 */
    } else {
        /* 最高位为 0：同步异常，跳过 ecall */
        uart_puts("exception mcause=");
        uart_puthex(mcause);
        uart_putc('\n');
        asm volatile("csrw mepc, %0" :: "r"(mepc + 4));
    }
}
