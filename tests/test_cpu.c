#include "cpu.h"

#include <string.h>

static int failures = 0;

#define CHECK(cond) \
    do { \
        if (!(cond)) { \
            fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #cond); \
            failures++; \
        } \
    } while (0)

static void test_init_zeroes_everything(void) {
    Cpu cpu;
    memset(&cpu, 0xFF, sizeof(cpu));
    cpu_init(&cpu);
    for (int i = 0; i < REG_COUNT; i++) {
        CHECK(cpu.regs[i] == 0);
    }
    CHECK(cpu.rip == 0);
    CHECK(cpu.rflags == 0);
}

static void test_reg_names(void) {
    CHECK(strcmp(cpu_reg_name(REG_RAX), "rax") == 0);
    CHECK(strcmp(cpu_reg_name(REG_RSP), "rsp") == 0);
    CHECK(strcmp(cpu_reg_name(REG_R15), "r15") == 0);
    CHECK(strcmp(cpu_reg_name(REG_COUNT), "?") == 0);
}

static void test_registers_are_independent(void) {
    Cpu cpu;
    cpu_init(&cpu);
    cpu.regs[REG_RCX] = 0x1122334455667788u;
    CHECK(cpu.regs[REG_RAX] == 0);
    CHECK(cpu.regs[REG_RDX] == 0);
    CHECK(cpu.regs[REG_RCX] == 0x1122334455667788u);
}

int main(void) {
    test_init_zeroes_everything();
    test_reg_names();
    test_registers_are_independent();
    if (failures > 0) {
        fprintf(stderr, "%d check(s) failed\n", failures);
        return 1;
    }
    printf("All tests passed\n");
    return 0;
}
