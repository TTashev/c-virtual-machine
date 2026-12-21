#ifndef X86VM_INSTRUCTION_H
#define X86VM_INSTRUCTION_H

enum opcode {
    OP_MOV, OP_RET,
};

typedef struct Instruction {
    enum opcode op;
    int reg_dst;
    int reg_src;
} Instruction;

#endif // X86VM_INSTRUCTION_H