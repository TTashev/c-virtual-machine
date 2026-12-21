#ifndef X86VM_PARSER_H
#define X86VM_PARSER_H

#include "instruction.h"

Instruction instructions[256];

void parse_program(const char *filename);

#endif // X86VM_PARSER  _H