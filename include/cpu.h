#ifndef X86VM_CPU_H
#define X86VM_CPU_H

#include <stdint.h>
#include <stdio.h>

#include "instruction.h"

/* General-purpose registers, in the order x86-64 itself numbers them. */
typedef enum Reg {
    REG_RAX, REG_RCX, REG_RDX, REG_RBX,
    REG_RSP, REG_RBP, REG_RSI, REG_RDI,
    REG_R8,  REG_R9,  REG_R10, REG_R11,
    REG_R12, REG_R13, REG_R14, REG_R15,
    REG_COUNT
} Reg;

/* Status flags, at the same bit positions as in the real RFLAGS register. */
enum {
    FLAG_CF = 1u << 0,  /* carry: unsigned overflow */
    FLAG_ZF = 1u << 6,  /* zero: result was 0 */
    FLAG_SF = 1u << 7,  /* sign: result was negative */
    FLAG_OF = 1u << 11  /* overflow: signed overflow */
};

typedef struct Cpu {
    uint64_t regs[REG_COUNT];
    uint64_t rip;    /* index of the next instruction to execute */
    uint64_t rflags;
} Cpu;

void cpu_init(Cpu *cpu);
const char *cpu_reg_name(Reg reg);
Reg cpu_reg_from_name(const char *name);
void cpu_dump(const Cpu *cpu, FILE *out);

#endif
