#define RVM_IMPLEMENTATION
#define RDISASM_IMPLEMENTATION

#include "rvm.h"
#include "rdisasm.h"

int main(void) {
  VM *vm = vm_create();

  if (vm == NULL)
    return 1;

  const uint8_t program[] = {
    /* 0: LDI R0, 10 */
    OP_LDI, R0, 10,

    /* 3: LDI R1, 20 */
    OP_LDI, R1, 20,

    /* 6: CMP R0, R1 */
    OP_CMP, R0, R1,

    /* 9: JE 19 */
    OP_JE, 19, 0,

    /* 12: OUT 'A' */
    OP_OUT, 'A',

    /* 14: OUT '\n' */
    OP_OUT, '\n',

    /* 16: JMP 19 */
    OP_JMP, 19, 0,

    /* 19: HALT */
    OP_HALT
  };

  vm_load_program(vm, program, sizeof(program));

  vm_run(vm);

  printf("\n-------------------------------------\n");
  vm_disassemble(program, (sizeof(program) / sizeof(program[0])), stdout);
  printf("-------------------------------------\n\n");
  
  printf("R0 = %u\n", (unsigned)vm->reg[R0]);
  printf("R1 = %u\n", (unsigned)vm->reg[R1]);
  printf("PC = %u\n", (unsigned)vm->pc);
  printf("FLAGS = 0x%02X\n", vm->flags);

  vm_destroy(vm);

  return 0;
}
