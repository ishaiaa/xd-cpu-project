# My Custom CPU

I designed and built this custom CPU with its own instruction set. This project includes the CPU circuit, a C++ simulator, a Python assembler and disassembler, and example programs written in my assembly language.

## Project showcase

- `cpu.circ` - my CPU design in Logisim Evolution.
- `custom-cpu-simulation/` - the C++ simulator.
- `custom-cpu-assembler/` - the assembler, disassembler, and assembly programs.
- `readme assets/rig.png` - a look at the physical build.
- `readme assets/cpu_scheme.png` - a view of the CPU circuit.
- `readme assets/pong.mp4` - my Pong demo.
- `readme assets/binary-to-decimal.mp4` - a binary-to-decimal demo.

The example programs include Fibonacci and Pong. The assembler supports labels, data declarations, memory access, and the instructions listed below.

## CPU design

The CPU has 32 32-bit registers and 32-bit word-addressed memory. Each instruction is 48 bits long:

| Bits | Field |
| --- | --- |
| 47-42 | 6-bit opcode |
| 41-37 | First register field |
| 36-32 | Second register field |
| 31-0 | 32-bit immediate or offset |

### Registers

| Registers | Use |
| --- | --- |
| `xna`-`xnh` | General purpose registers |
| `xxa`-`xxh` | General purpose registers |
| `xaa`-`xah` | Address and general purpose registers |
| `xer` | Error register |
| `xrr` | Return register |
| `xsp` | Stack pointer |
| `xbp` | Base pointer |
| `xoa`, `xob` | Operand registers for comparisons and math/logic operations |
| `xoc`, `xod` | Additional temporary registers |

## Instruction set

Opcode values are six bits. In the descriptions below, `r` is a register, `imm` is an immediate value, `[r + offset]` and `[r - offset]` access memory relative to a register, and `[imm]` accesses memory at an immediate address.

### No operation and data movement

| Opcode | Instruction | Description |
| --- | --- | --- |
| `000000` | `NOP` | No operation. |
| `000001` | `MOV r, imm` | Move an immediate value into a register. |
| `000010` | `MOV r, r` | Move a value from one register to another. |
| `000011` | `MOV [r + offset], r` | Store a register value at a register-relative address. |
| `000100` | `MOV [imm], r` | Store a register value at an immediate address. |
| `000101` | `MOV r, [r + offset]` | Load a value from a register-relative address. |
| `000110` | `MOV r, [imm]` | Load a value from an immediate address. |

### Jumps and conditions

`JE`, `JG`, `JL`, `JNE`, `JNG`, and `JNL` compare `xoa` with `xob`. `JZ` and `JNZ` check `xoa`. Jump destinations can be registers or immediate addresses.

| Opcode | Instruction | Condition |
| --- | --- | --- |
| `000111` | `JMP r` | Jump to the address in a register. |
| `001000` | `JMP imm` | Jump to an immediate address. |
| `001001` | `JE r` | Jump if `xoa` equals `xob`. |
| `001010` | `JE imm` | Jump if `xoa` equals `xob`. |
| `001011` | `JG r` | Jump if `xoa` is greater than `xob`. |
| `001100` | `JG imm` | Jump if `xoa` is greater than `xob`. |
| `001101` | `JL r` | Jump if `xoa` is less than `xob`. |
| `001110` | `JL imm` | Jump if `xoa` is less than `xob`. |
| `001111` | `JZ r` | Jump if `xoa` is zero. |
| `010000` | `JZ imm` | Jump if `xoa` is zero. |
| `010001` | `JNE r` | Jump if `xoa` is not equal to `xob`. |
| `010010` | `JNE imm` | Jump if `xoa` is not equal to `xob`. |
| `010011` | `JNG r` | Jump if `xoa` is less than or equal to `xob`. |
| `010100` | `JNG imm` | Jump if `xoa` is less than or equal to `xob`. |
| `010101` | `JNL r` | Jump if `xoa` is greater than or equal to `xob`. |
| `010110` | `JNL imm` | Jump if `xoa` is greater than or equal to `xob`. |
| `010111` | `JNZ r` | Jump if `xoa` is not zero. |
| `011000` | `JNZ imm` | Jump if `xoa` is not zero. |

### Math

Math instructions use the values in `xoa` and `xob` and save the result to the specified register.

| Opcode | Instruction | Description |
| --- | --- | --- |
| `011001` | `ADD r` | Add `xoa` and `xob`. |
| `011010` | `SUB r` | Subtract `xob` from `xoa`. |
| `011011` | `MUL r` | Multiply `xoa` by `xob`. |
| `011100` | `DIV r` | Divide `xoa` by `xob`. |
| `011101` | `MOD r` | Get the remainder of `xoa` divided by `xob`. |
| `011110` | `INC r` | Increment the specified register. |
| `011111` | `DEC r` | Decrement the specified register. |

### Shifting and logic

Shift and logic instructions use `xoa` and `xob` as their input values and save the result to the specified register. `NOT` uses `xoa`.

| Opcode | Instruction | Description |
| --- | --- | --- |
| `100000` | `SHL r` | Shift `xoa` left by the amount in `xob`. |
| `100001` | `SHR r` | Shift `xoa` right by the amount in `xob`. |
| `100010` | `RL r` | Rotate `xoa` left by the amount in `xob`. |
| `100011` | `RR r` | Rotate `xoa` right by the amount in `xob`. |
| `100100` | `AND r` | Bitwise AND. |
| `100101` | `NAND r` | Bitwise NAND. |
| `100110` | `OR r` | Bitwise OR. |
| `100111` | `NOR r` | Bitwise NOR. |
| `101000` | `XOR r` | Bitwise XOR. |
| `101001` | `XNOR r` | Bitwise XNOR. |
| `101010` | `NOT r` | Bitwise NOT of `xoa`. |

### Stack and subroutines

| Opcode | Instruction | Description |
| --- | --- | --- |
| `101011` | `POP r` | Pop a value into a register. |
| `101100` | `PUSH r` | Push a register value onto the stack. |
| `101101` | `PUSH [r + offset]` | Push a value from memory. |
| `101110` | `PUSH imm` | Push an immediate value onto the stack. |
| `101111` | `PEEK r` | Copy the top stack value into a register. |
| `110000` | `CALL r` | Call the address in a register. |
| `110001` | `CALL imm` | Call an immediate address. |
| `110010` | `RET` | Return from a subroutine. |

### Halt and input/output

| Opcode | Instruction | Description |
| --- | --- | --- |
| `110011` | `HALT` | Halt program execution. |
| `110100` | `IN r, r` | Read input using the first register and save it to the second register. |
| `110101` | `OUT r, r` | Send a register value to the output bus. |
| `110110` | `OUT [r + offset], r` | Send a value from memory to the output bus. |
| `110111` | `OUT [imm], r` | Send a value from memory at an immediate address to the output bus. |

## Writing and assembling programs

Assembly files have `#data` and `#code` sections. Data can be declared with `db` or `dw`. Code supports labels ending in `:` and `;` comments. Number formats include decimal, hexadecimal with `0x`, and binary with `0b`.

Example:

```asm
#data
message dw "Hi!"

#code
start:
    MOV xoa, 1
    MOV xob, 2
    ADD xnc
    HALT
```

To assemble the Fibonacci example from the project root:

```sh
python3 custom-cpu-assembler/assembler.py custom-cpu-assembler/fibbonacci.xdcpu /tmp/fibonacci.hex
```

The assembler writes the program as six-byte instructions. The project also includes a disassembler in `custom-cpu-assembler/disassembler.py`.

## C++ simulator

Build the simulator with CMake:

```sh
cmake -S custom-cpu-simulation -B custom-cpu-simulation/build
cmake --build custom-cpu-simulation/build
```

Run the simulator from its build directory:

```sh
cd custom-cpu-simulation/build
./custom-cpu
```

## Media

![CPU circuit](readme%20assets/cpu_scheme.png)

![Physical build](readme%20assets/rig.png)

- [Pong demo](readme%20assets/pong.mp4)
- [Binary-to-decimal demo](readme%20assets/binary-to-decimal.mp4)
