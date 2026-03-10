# SIMPLEX Assembler and Emulator

This project implements a **two-pass assembler** and an **emulator** for a SIMPLEX architecture.

The assembler converts a SIMPLEX assembly program (`.asm`) into machine code (`.o`) and generates a listing file (`.lst`).  
The emulator loads the machine code and executes it by simulating registers and memory.

---

# Project Structure
project-folder/
│
├── assembler.cpp
├── emu.cpp
│
├── bubble.asm
│
├── bubble.o
├── bubble.lst
├── bubble.log
│
└── README.md



---

# SIMPLEX Architecture

The emulator simulates the following registers:

| Register | Description |
|--------|-------------|
| A | Accumulator register |
| B | Secondary register |
| PC | Program Counter |
| SP | Stack Pointer |

Memory size:  1 << 20 = 1,048,576 words


---

# Instruction Format

Machine instructions are encoded as:
machine_code = (operand << 8) | opcode


Decoding:
opcode = instruction & 0xFF
operand = instruction >> 8



---

# Instruction Set

| Instruction | Description |
|-------------|-------------|
| ldc value | Load constant |
| adc value | Add constant |
| ldl offset | Load local |
| stl offset | Store local |
| ldnl offset | Load non-local |
| stnl offset | Store non-local |
| add | A = B + A |
| sub | A = B - A |
| shl | Shift left |
| shr | Shift right |
| adj value | Adjust stack pointer |
| a2sp | A → SP |
| sp2a | SP → A |
| call offset | Function call |
| return | Return from call |
| brz label | Branch if zero |
| brlz label | Branch if negative |
| br label | Unconditional branch |
| HALT | Stop execution |

---

# Assembler Design

The assembler works in **two passes**.

## Pass-1
- Read assembly file
- Remove comments
- Detect labels
- Build symbol table
- Track program counter

Example:
start: ldc 5


Symbol table entry:
start -> address


---

## Pass-2
- Convert instructions to machine code
- Resolve label addresses
- Generate `.o` object file
- Generate `.lst` listing file

Example:

Assembly:
ldc 5

Machine code: 00000500


---

# Error Detection

The assembler detects the following errors:

| Error | Example |
|------|--------|
Invalid instruction | `ldx 5` |
Missing operand | `adc` |
Unexpected operand | `add 5` |
Duplicate label | `start:` defined twice |
Undefined label | `br loop` |

Errors are written to: error.log

Example log:
Error: Invalid instruction 'ldx' at line 4
Error: Missing operand at line 6


---

# Example Assembly Program

Example program (`bubble.asm`):


---

# Compilation

Compile the assembler:


g++ assembler.cpp -o asm


Compile the emulator:


g++ emu.cpp -o emu


---

# Run the Assembler

Convert assembly code to machine code:


./asm bubble.asm


Generated files:


bubble.o
bubble.lst
bubble.log


---

# Run the Emulator

Execute the program:


./emu


Input object file:


Enter object file: bubble.o


---

# Emulator Output Example

Program loaded: 51 instructions
HALT encountered

Registers
A = 0
B = 0
PC = 44
SP = 1048575

Execution finished



---

# Features Implemented

- Two-pass assembler
- Symbol table generation
- Instruction parsing
- Label resolution
- Machine code generation
- Error detection
- Listing file generation
- Object file generation
- SIMPLEX emulator
- Register simulation
- Memory simulation

---

# Author
Prashant Raj , 2401cs04
SIMPLEX Assembler & Emulator  
CS2206 Project  
Computer Architecture


