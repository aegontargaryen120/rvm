#ifndef RVM_H_
#define RVM_H_

#include	<stdio.h>
#include	<stdlib.h>
#include	<stdint.h>
#include	<stdbool.h>
#include	<string.h>

#define MEM_MAX 4096

enum {
  R0,   R1,   R2,
  R3,   R4,   R5,
  R6,   R7,   R_COUNT
};

enum {
  OP_NOP	= 0x0,  // Does nothing.
  OP_LDI	= 0x1,  // Loads a constant into a register
  OP_ADD	= 0x2,  // Adds two registers
  OP_SUB	= 0x3,  // Subtracts two registers
  OP_OUT	= 0x4,  // Prints the character form of a register value
  OP_DUMP	= 0x5,  // Prints the literal form of a register value
  OP_AND	= 0x6,  // Bitwise AND
  OP_OR		= 0x7,  // Bitwise OR
  OP_XOR	= 0x8,  // Bitwise XOR
  OP_NOT	= 0x9,  // Bitwise NOT
  OP_JMP	= 0xA,  // Jumps to an address
  OP_JE		= 0xB,  // Jumps to an address only if the register value is ZERO
  OP_CMP	= 0xC,  // Compares two registers. If equal, `0`, not: `1`
  OP_HALT	= 0xF,  // Does this really need any explanation?
};

enum {
  FLAG_ZERO	= 1	<< 0,
  FLAG_NEGATIVE = 1	<< 1,
};

typedef struct {
  uint8_t memory[MEM_MAX];
  uint8_t reg[R_COUNT];
  uint16_t pc;
  uint8_t flags;
  bool halted;
} VM;

VM      *vm_create(void);
void    vm_destroy(VM *vm);
void    vm_mem_reset(VM *vm);

void vm_mem_write(VM *vm, uint16_t addr, uint8_t val);
bool vm_mem_read(VM *vm, uint16_t addr, uint8_t *out);
bool vm_fetch8(VM *vm, uint8_t *out);

void vm_load_program(VM *vm, const uint8_t *program, size_t size);
void vm_step(VM *vm);
void vm_run(VM *vm);

#ifdef RVM_IMPLEMENTATION
#ifndef RVM_IMPLEMENTATION_GUARD
#define RVM_IMPLEMENTATION_GUARD

VM *vm_create(void) {
  VM *vm = calloc(1, sizeof(VM));
  return vm;
}

void vm_destroy(VM *vm) {
  free(vm);
}

void vm_mem_reset(VM *vm) {
  if (vm == NULL) return;
  memset(vm->memory, 0, sizeof(vm->memory));
}

void vm_mem_write(VM *vm, uint16_t addr, uint8_t val) {
  if (vm == NULL || addr >= MEM_MAX) return;
  vm->memory[addr] = val;
}

bool vm_mem_read(VM *vm, uint16_t addr, uint8_t *out) {
  if (vm == NULL || addr >= MEM_MAX || out == NULL) return false;
  *out = vm->memory[addr];
  return true;
}

void vm_load_program(VM *vm, const uint8_t *program, size_t size) {
  if (vm == NULL || program == NULL || size > MEM_MAX)
    return;

  memset(vm->memory, 0, sizeof(vm->memory));
  memcpy(vm->memory, program, size);

  vm->pc	= 0;
  vm->flags	= 0;
  vm->halted	= false;
}

bool vm_fetch8(VM *vm, uint8_t *out) {
  if (!vm_mem_read(vm, vm->pc, out)) {
    vm->halted = true;
    return false;
  }

  vm->pc++;
  return true;
}

static void update_flags(VM *vm, uint8_t result) {
  if (vm == NULL) return;

  vm->flags = 0;

  if (result == 0)
    vm->flags |= FLAG_ZERO;

  if (result & 0x80)
    vm->flags |= FLAG_NEGATIVE;
}

static bool vm_fetch_reg(VM *vm, uint8_t *reg) {
  if (!vm_fetch8(vm, reg))
    return false;

  if (*reg >= R_COUNT) {
    vm->halted = true;
    return false;
  }

  return true;
}

void vm_step(VM *vm) {
  if (vm == NULL || vm->halted) { return; }

  uint8_t instruction = 0;
  if (!vm_fetch8(vm, &instruction)) { return; }

  switch (instruction) {
  case OP_NOP:
    break;

  case OP_LDI: {
    uint8_t rd = 0;
    if (!vm_fetch8(vm, &rd)) { vm->halted = true; return; }
    
    uint8_t operand = 0;
    if (!vm_fetch8(vm, &operand)) { vm->halted = true; return; }
    
    if (rd >= R_COUNT) { vm->halted = true; return; }
    
    vm->reg[rd] = operand;
  } break;

  case OP_OUT: {
    uint8_t operand = 0;
    if (!vm_fetch8(vm, &operand)) { vm->halted = true; return; }
    
    printf("%c", operand);
  } break;

  case OP_DUMP: {
    uint8_t operand = 0;
    if (!vm_fetch8(vm, &operand)) { vm->halted = true; return; }
    
    printf("%u\n", operand);
  } break;

  case OP_HALT: {
    vm->halted = true;
  } break;

  case OP_ADD: {
    uint8_t rd, rs1, rs2;

    if (!vm_fetch_reg(vm, &rd) ||
	!vm_fetch_reg(vm, &rs1) ||
	!vm_fetch_reg(vm, &rs2)) { return; }
    
    uint8_t result = vm->reg[rs1] + vm->reg[rs2];
    vm->reg[rd] = result;
    update_flags(vm, result);
  } break;

  case OP_SUB: {
    uint8_t rd, rs1, rs2;
    
    if (!vm_fetch_reg(vm, &rd) ||
	!vm_fetch_reg(vm, &rs1) ||
	!vm_fetch_reg(vm, &rs2)) { return; }

    uint8_t result = vm->reg[rs1] - vm->reg[rs2];
    vm->reg[rd] = result;
    update_flags(vm, result);
  } break;

  case OP_AND: {
    uint8_t rd, rs1, rs2;
    
    if (!vm_fetch_reg(vm, &rd) ||
	!vm_fetch_reg(vm, &rs1) ||
	!vm_fetch_reg(vm, &rs2)) { return; }
    
    uint8_t result = vm->reg[rs1] & vm->reg[rs2];
    vm->reg[rd] = result;
    update_flags(vm, result);
  } break;

  case OP_OR: {
    uint8_t rd = 0;
    if (!vm_fetch8(vm, &rd)) { vm->halted = true; return; }

    if (rd >= R_COUNT) { vm->halted = true; return; }

    uint8_t rs1 = 0;
    if (!vm_fetch8(vm, &rs1)) { vm->halted = true; return; }

    if (rs1 >= R_COUNT) { vm->halted = true; return; }
    
    uint8_t rs2 = 0;
    if (!vm_fetch8(vm, &rs2)) { vm->halted = true; return; }

    if (rs2 >= R_COUNT) { vm->halted = true; return; }

    uint8_t result = vm->reg[rs1] | vm->reg[rs2];
    vm->reg[rd] = result;
    update_flags(vm, result);
  } break;

  case OP_XOR: {
    uint8_t rd = 0;
    if (!vm_fetch8(vm, &rd)) { vm->halted = true; return; }

    if (rd >= R_COUNT) { vm->halted = true; return; }

    uint8_t rs1 = 0;
    if (!vm_fetch8(vm, &rs1)) { vm->halted = true; return; }

    if (rs1 >= R_COUNT) { vm->halted = true; return; }
    
    uint8_t rs2 = 0;
    if (!vm_fetch8(vm, &rs2)) { vm->halted = true; return; }

    if (rs2 >= R_COUNT) { vm->halted = true; return; }

    uint8_t result = vm->reg[rs1] ^ vm->reg[rs2];
    vm->reg[rd] = result;
    update_flags(vm, result);
  } break;

  case OP_NOT: {
    uint8_t rd = 0;
    if (!vm_fetch8(vm, &rd)) { vm->halted = true; return; }
    
    if (rd >= R_COUNT) { vm->halted = true; return; }

    uint8_t rs = 0;
    if (!vm_fetch8(vm, &rs)) { vm->halted = true; return; }
    
    if (rs >= R_COUNT) { vm->halted = true; return; }

    uint8_t result = ~vm->reg[rs];
    vm->reg[rd] = result;
    update_flags(vm, result);
  } break;

  case OP_JMP: {
    uint8_t lo, hi;

    if (!vm_fetch8(vm, &lo) ||
	!vm_fetch8(vm, &hi)) { return; }

    uint16_t address = (uint16_t)lo | ((uint16_t)hi << 8);

    if (address >= MEM_MAX) { vm->halted = true; return; }
    vm->pc = address;
  } break;

  case OP_CMP: {
    uint8_t rs1, rs2;

    if (!vm_fetch_reg(vm, &rs1) ||
	!vm_fetch_reg(vm, &rs2)) { return; }
    
    uint8_t result = vm->reg[rs1] - vm->reg[rs2];
    
    update_flags(vm, result);
  } break;
    
  case OP_JE: {
    uint8_t lo, hi;

    if (!vm_fetch8(vm, &lo) ||
	!vm_fetch8(vm, &hi))
      return;

    uint16_t address = (uint16_t)lo | ((uint16_t)hi << 8);

    if (vm->flags & FLAG_ZERO) {
      if (address >= MEM_MAX) {
	vm->halted = true;
	return;
      }

      vm->pc = address;
    }
  } break;
  
  default:
    vm->halted = true;
    break;
  }
}

void vm_run(VM *vm) {
  if (vm == NULL) { return; }
  while (!vm->halted) { vm_step(vm); }
}

#endif /* RVM_IMPLEMENTATION_GUARD */
#endif /* RVM_IMPLEMENTATION */
#endif /* RVM_H_ */
