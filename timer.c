#define CLINT_BASE       0x2000000UL
#define CLINT_MTIMECMP   (CLINT_BASE + 0x4000)
#define CLINT_MTIME      (CLINT_BASE + 0xBFF8)

#define TIMER_INTERVAL   1000000UL   /* 每次中断间隔，单位是 mtime 的 tick */

void timer_init(void) {
    volatile unsigned long *mtimecmp = (volatile unsigned long *)CLINT_MTIMECMP;
    volatile unsigned long *mtime    = (volatile unsigned long *)CLINT_MTIME;

    *mtimecmp = *mtime + TIMER_INTERVAL;
}
