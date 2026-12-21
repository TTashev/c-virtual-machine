#include "cpu.h"
#include "parser.h"

int main(void) 
{
    parse_program("program.asm");

    Cpu cpu;
    cpu_init(&cpu);
    cpu_dump(&cpu, stdout);
    return 0;
}
