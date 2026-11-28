#ifndef RDISASM_H_
#define RDISASM_H_

#include <stdio.h>
#include "rvm.h"

void vm_disassemble(const uint8_t *program, size_t size, FILE *out);

#ifdef RDISASM_IMPLEMENTATION
#ifndef RDISASM_IMPLEMENTATION_GUARD
#define RDISASM_IMPLEMENTATION_GUARD

static bool disasm_require(
			   FILE *out,
			   const uint8_t *program,
			   size_t size,
			   size_t *pc,
			   size_t required,
			   size_t address,
			   uint8_t opcode,
			   const char *mnemonic
			  ) {
  if (required <= size - *pc)
    return true;

  fprintf(out, "%04zX  .BYTE 0x%02X ; truncated %s\n",
	  address, opcode, mnemonic);

  while (*pc < size) {
    fprintf(out, "%04zX  .BYTE 0x%02X\n",
	    *pc, program[*pc]);
    (*pc)++;
  }

  return false;
}

static void disasm_print_reg(FILE *out, uint8_t reg) {
  if (reg < R_COUNT)
    fprintf(out, "R%u", (unsigned)reg);
  else
    fprintf(out, "R?0x%02X", reg);
}

void vm_disassemble(const uint8_t *program, size_t size, FILE *out) {
  if (program == NULL || out == NULL)
    return;

  size_t pc = 0;

  while (pc < size) {
    size_t address = pc;
    uint8_t opcode = program[pc++];

    fprintf(out, "%04zX  ", address);

    switch (opcode) {
    case OP_NOP:
      fprintf(out, "NOP");
      break;

    case OP_LDI: {
      if (!disasm_require(out, program, size, &pc,
			  2, address, opcode, "LDI"))
	return;

      uint8_t rd = program[pc++];
      uint8_t imm = program[pc++];

      fprintf(out, "LDI ");
      disasm_print_reg(out, rd);
      fprintf(out, ", 0x%02X", imm);
    } break;

    case OP_ADD:
    case OP_SUB:
    case OP_AND:
    case OP_OR:
    case OP_XOR: {
      if (!disasm_require(out, program, size, &pc,
			  3, address, opcode, "arithmetic"))
	return;

      uint8_t rd  = program[pc++];
      uint8_t rs1 = program[pc++];
      uint8_t rs2 = program[pc++];

      const char *name =
	opcode == OP_ADD ? "ADD" :
	opcode == OP_SUB ? "SUB" :
	opcode == OP_AND ? "AND" :
	opcode == OP_OR  ? "OR"  : "XOR";

      fprintf(out, "%-4s ", name);
      disasm_print_reg(out, rd);
      fprintf(out, ", ");
      disasm_print_reg(out, rs1);
      fprintf(out, ", ");
      disasm_print_reg(out, rs2);
    } break;

    case OP_NOT: {
      if (!disasm_require(out, program, size, &pc,
			  2, address, opcode, "NOT"))
	return;

      uint8_t rd = program[pc++];
      uint8_t rs = program[pc++];

      fprintf(out, "NOT  ");
      disasm_print_reg(out, rd);
      fprintf(out, ", ");
      disasm_print_reg(out, rs);
    } break;

    case OP_OUT:
    case OP_DUMP: {
      if (!disasm_require(out, program, size, &pc,
			  1, address, opcode, "output"))
	return;

      uint8_t operand = program[pc++];

      fprintf(out, "%-4s 0x%02X",
	      opcode == OP_OUT ? "OUT" : "DUMP",
	      operand);
    } break;

    case OP_CMP: {
      if (!disasm_require(out, program, size, &pc,
			  2, address, opcode, "CMP"))
	return;

      uint8_t rs1 = program[pc++];
      uint8_t rs2 = program[pc++];

      fprintf(out, "CMP  ");
      disasm_print_reg(out, rs1);
      fprintf(out, ", ");
      disasm_print_reg(out, rs2);
    } break;

    case OP_JMP:
    case OP_JE: {
      if (!disasm_require(out, program, size, &pc,
			  2, address, opcode, "jump"))
	return;

      uint8_t lo = program[pc++];
      uint8_t hi = program[pc++];

      uint16_t target =
	(uint16_t)lo | ((uint16_t)hi << 8);

      fprintf(out, "%-4s 0x%04X",
	      opcode == OP_JMP ? "JMP" : "JE",
	      target);
    } break;

    case OP_HALT:
      fprintf(out, "HALT");
      break;

    default:
      fprintf(out, ".BYTE 0x%02X", opcode);
      break;
    }

    fputc('\n', out);
  }
}

#endif /* RDISASM_IMPLEMENTATION_GUARD */
#endif /* RDISASM_IMPLEMENTATION */
#endif /* RDISASM_H_ */
