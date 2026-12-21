#include "cpu.h"

#include <inttypes.h>
#include <string.h>

static const char *const REG_NAMES[REG_COUNT] = 
{
    "rax", "rcx", "rdx", "rbx", "rsp", "rbp", "rsi", "rdi",
    "r8",  "r9",  "r10", "r11", "r12", "r13", "r14", "r15"
};

void cpu_init(Cpu *cpu) 
{
    memset(cpu, 0, sizeof(*cpu));
}

const char *cpu_reg_name(Reg reg) 
{
    if ((unsigned)reg >= REG_COUNT) {
        return "?";
    }
    return REG_NAMES[reg];
}

Reg cpu_reg_from_name(const char *name)
{
    for (int i = 0; i < REG_COUNT; i++) 
    {
        if (strcmp(name, REG_NAMES[i]) == 0) // case sensitive ?
        {
            return (Reg)i;
        }
    }
    return (Reg)REG_COUNT; /* invalid register */
}

void cpu_dump(const Cpu *cpu, FILE *out) 
{
    for (int i = 0; i < REG_COUNT; i++) 
    {
        fprintf(out, "%-3s=0x%016" PRIx64 "%s", REG_NAMES[i], cpu->regs[i],
                (i % 4 == 3) ? "\n" : "  ");
    }
    fprintf(out, "rip=%" PRIu64 "  flags=[%s%s%s%s ]\n", cpu->rip,
            (cpu->rflags & FLAG_CF) ? " CF" : "",
            (cpu->rflags & FLAG_ZF) ? " ZF" : "",
            (cpu->rflags & FLAG_SF) ? " SF" : "",
            (cpu->rflags & FLAG_OF) ? " OF" : "");
}
