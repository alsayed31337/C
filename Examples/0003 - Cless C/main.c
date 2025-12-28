#define SYS_write 1
#define SYS_exit 60

#define STDOUT 1

// System call wrapper functions
static inline long syscall1(long number, long arg1) {
    long ret;
    __asm__ volatile (
        "syscall"
        : "=a" (ret)
        : "a" (number), "D" (arg1)
        : "rcx", "r11", "memory");
    return ret;
}

static inline long syscall3(long number, long arg1, long arg2, long arg3) {
    long ret;
    __asm__ volatile (
        "syscall"
        : "=a" (ret)
        : "a" (number), "D" (arg1), "S" (arg2), "d" (arg3)
        : "rcx", "r11", "memory");
    return ret;
}

void _start() {
    // Write "Hello, World!\n" to STDOUT
    const char msg[] = "Hello, World!\n";
    syscall3(SYS_write, STDOUT, (long)msg, sizeof(msg) - 1);
    
    // Exit with status code 0
    syscall1(SYS_exit, 0);
}
