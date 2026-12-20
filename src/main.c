#include "cpu.h"

int main(void) {
    Cpu cpu;
    cpu_init(&cpu);
    cpu_dump(&cpu, stdout);
    return 0;
}
