# Vole Machine Simulator (CS213 - Assignment 2, Part 2)

**Course:** CS213: Programming II (Object-Oriented Programming)  
**Faculty:** Faculty of Computers and Artificial Intelligence, Cairo University (FCAI-CU)  
**Year:** 2026–2027 (First Semester)  
**Section:** S32  

---

## 👥 Team Members

| Name | Student ID | Role / Contribution |
| :--- | :--- | :--- |
| **Member 1** | 20250433 | Core Classes & ALU Architecture |
| **Member 2** | 20250719 | CPU Instruction Decoding & Execution |
| **Member 3** | 20250868 | Memory & Register Implementation |
| **Member 4** | 20251360 | Testing, Bug Fixes, README & Video |

---

## 📖 Project Overview

This project is a C++ Object-Oriented simulator for the **Vole Machine** (a fictitious 8-bit computer architecture described by J. Glenn Brookshear in *Computer Science: An Overview*). 

The machine consists of:
- **16 General-Purpose Registers:** `R0` through `RF` (8 bits each).
- **256 Bytes of RAM:** Memory addresses `00` to `FF`.
- **Program Counter (PC):** Points to the next instruction byte to fetch.
- **ALU (Arithmetic Logic Unit):** Supports two's complement integer addition, excess-4 floating-point addition, circular bit rotations, and bitwise logic operations (`AND`, `OR`, `XOR`).
- **Memory-Mapped Screen:** Writing to address `FF` represents writing to the output screen.

---

## ⚙️ Supported Machine Instructions

All instructions are 16-bit words (2 bytes / 4 hexadecimal digits):

| Opcode | Format | Description |
| :---: | :---: | :--- |
| **1** | `1RXY` | **LOAD** register `R` with the byte at memory address `XY`. |
| **2** | `2RXY` | **LOAD** register `R` with the immediate bit pattern `XY`. |
| **3** | `3RXY` | **STORE** the contents of register `R` into memory address `XY` (`3RFF` writes to screen). |
| **4** | `40RS` | **MOVE** the contents of register `R` into register `S` (`R` = source, `S` = destination). |
| **5** | `5RST` | **ADD** (two's complement) contents of `S` and `T`; store result in `R`. |
| **6** | `6RST` | **ADD** (8-bit floating-point) contents of `S` and `T`; store result in `R`. |
| **7** | `7RST` | **OR** bits of `S` and `T`; store result in `R`. |
| **8** | `8RST` | **AND** bits of `S` and `T`; store result in `R`. |
| **9** | `9RST` | **XOR** bits of `S` and `T`; store result in `R`. |
| **A** | `AR0X` | **ROTATE** register `R` right circularly by `X` bit positions. |
| **B** | `BRXY` | **JUMP** to address `XY` if register `R` equals register `R0`. |
| **C** | `C000` | **HALT** execution. |

---

## 🛠️ How to Compile & Run

### Prerequisites
- Standard C++11 compliant compiler (`g++` / MinGW on Windows, GCC, or Clang).

### 1. Compilation
Open your terminal in the project directory and run:

```bash
g++ -std=c++11 -o vole.exe *.cpp
```

### 2. Execution
Run the compiled executable:

* **Windows:**
  ```bash
  .\vole.exe
  ```
* **Linux / macOS:**
  ```bash
  ./vole.exe
  ```

---

## 🖥️ Menu Options & How to Use

When the program starts, an interactive menu is displayed:

```text
===============================
       Vole Machine Menu       
===============================
1. Load program from file
2. Run program (Full execution)
3. Step-by-step execution
4. Display machine status (Registers & Memory)
5. Reset machine
6. Exit
```

1. **Option 1 (Load program):** Enter the relative or full path of a Vole text file (e.g., `tests/test01_add.txt`). Empty lines and comments starting with `;` are automatically ignored.
2. **Option 2 (Run):** Runs all instructions until a `C000` (Halt) instruction or invalid opcode is encountered.
3. **Option 3 (Step-by-step):** Executes a single instruction at a time and prints the updated Program Counter.
4. **Option 4 (Display status):** Prints all 16 registers (`R0`–`RF`), the PC, the halted status, and a full **16×16 Hexadecimal Memory Matrix** (displaying all 256 cells from `00` to `FF`).
5. **Option 5 (Reset):** Clears registers and memory back to `00`, resets PC to `00`, and clears the halted flag.
6. **Option 6 (Exit):** Closes the application.

---

## 🧪 Program File Format Rules

Program files should contain one 4-hex-digit instruction per line:
- Lines beginning with `;` are treated as comments and ignored.
- Inline comments after an instruction are supported.
- Empty lines are safely skipped.

**Example Program (`addition_example.txt`):**
```text
; Sample addition program
2005    ; Load immediate 05 into R0
2107    ; Load immediate 07 into R1
5201    ; Add R0 + R1, store in R2 (0x0C)
32FF    ; Store R2 to screen address FF
C000    ; Halt execution
```

---

## 🔧 Bug Fixes & Refactoring

During verification and testing, several architectural improvements were implemented:
1. **MOVE Instruction (`40RS`) Inversion Fixed:** Corrected the decode bitfields so register `R` acts as the source and `S` as the destination.
2. **Robust Input Handling:** Replaced standard formatted `cin >>` extractions with safe `getline` and `stoi` exception-handling routines, preventing terminal hangs on invalid input or file paths containing spaces.
3. **Comment & Formatting Resilience:** Updated file parsing logic to handle lines starting with `;`, trailing carriage returns (`\r`), and variable whitespace.
4. **Full 16×16 Memory Grid:** Modernized the memory display to format all 256 memory locations into a structured 16×16 matrix labeled with row headers (`00:`–`F0:`) and column headers (`0`–`F`).
5. **Floating-Point Addition (`6RST`) Support:** Fully implemented Opcode 6 and added textbook excess-4 8-bit floating-point math inside the ALU (`ALU::add_float`).
