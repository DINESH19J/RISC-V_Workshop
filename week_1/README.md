# Week 1: RISC-V Toolchain, Data Types and Simulation

Labs from the VSD-IAT RISC-V MYTH workshop (Day 1 and Day 2), run in a GitHub Codespace
(`vsdip/vsd-riscv2`) using `gcc`, `riscv64-unknown-elf-gcc`, `objdump` and `spike`.

## Folder layout
```
week_1/
├── day1/
│   ├── sum1ton.c
│   ├── unsignedhighest.c
│   └── signedrange.c
├── day2/                 # workshop collaterals are used as-is (see Day 2)
└── images/
```

---

## Day 1

### Lab 1: Sum of 1 to N with native gcc
```bash
vi sum1ton.c
gcc -o lab_1 sum1ton.c
./lab_1
```
With `n=100` the output is `Sum from 1 to 100 is 5050`; with `n=10` it is `55`
(checked by hand: 45 + 10 = 55).

![gcc, n=100](images/day1_gcc_sum_1to100.png)
![gcc, n=10](images/day1_gcc_sum_1to10.png)
![source, n=10](images/day1_sum1ton_source.png)

### Lab 2: Compile for RISC-V and run on Spike
```bash
riscv64-unknown-elf-gcc -o lab1_risc.o sum1ton.c
spike pk lab1_risc.o
```
Output: `Sum from 1 to 10 is 55`, the same result as the native build.

![RISC-V compile and Spike run](images/day1_riscv_compile_spike.png)

### Lab 3: Disassemble the object file
```bash
riscv64-unknown-elf-objdump -d lab1_risc.o
riscv64-unknown-elf-objdump -d lab1_risc.o | less      # then search /main
```
![objdump command](images/day1_objdump_cmd.png)
![objdump piped to less](images/day1_objdump_less_cmd.png)

`main` starts at `0x10158`. Built without optimisation, so every variable lives on the stack:
`sw zero,-24(s0)` stores `sum=0`, `li a5,10` / `sw a5,-28(s0)` stores `n=10`, and the loop body
reloads and stores `sum` and `i` on every iteration (`lw` / `addw` / `sw`).

![objdump of main](images/day1_objdump_main.png)

### Lab 4: Step through with Spike's debugger
```bash
spike -d pk lab1_risc.o
: until pc 0 10158
: reg 0 a2
: reg 0 a5
```
Stepping from the start of `main`: `sw zero,-24(s0)` (sum=0), `li a5,10` makes `a5 = 0xa`,
then `li a5,1` makes `a5 = 0x1` (i=1). This matches the disassembly above.

![Spike debug](images/day1_spike_debug.png)

### Lab 5: Data types and number ranges
![Data types](images/day1_data_types.png)

**Unsigned long long int (64 bit).** Maximum is 2^64 - 1 = 18446744073709551615.

![source](images/day1_ull_source_pow64.png)
![run](images/day1_ull_max_run.png)

Experiments with other exponents:

| Expression | Printed | Note |
|---|---|---|
| `pow(2,100) - 1` | 18446744073709551615 | Out of range for 64 bits, so the conversion saturates on RISC-V |
| `pow(2,10) - 1` | 1023 | Correct |
| `pow(2,10) * -1` | 0 | Negative value converted to unsigned saturates to 0 |

![pow(2,100)](images/day1_ull_max_pow100.png)
![pow(2,10)*-1 (unsigned)](images/day1_ull_pow10_typo.png)
![pow(2,10)*-1 (signed)](images/day1_ll_pow10_typo.png)

**Signed long long int (64 bit).** Range is -2^63 to 2^63 - 1.

![signed range](images/day1_signed_min_max.png)

Result: lowest `-9223372036854775808`, highest `9223372036854775807`.

---

## Day 2: Running the workshop labs on PicoRV32

Cloned the workshop collaterals and ran the RV32IM simulation flow:
```bash
cd riscv_workshop_collaterals/labs
chmod 777 rv32im.sh
./rv32im.sh
```
The script compiles `1to9_custom.c` and `load.S` with the RISC-V toolchain and simulates the
result on the PicoRV32 core (`picorv32.v`, `testbench.v`) using Icarus Verilog. `TRAP` is printed
when the program finishes.

![PicoRV32 simulation](images/day2_picorv32_sim.png)

---

## Key takeaways
- The same C source gives the same result natively and on RISC-V (via Spike).
- Without optimisation, `main` keeps variables in memory, so even a small loop is dozens of instructions.
- Converting an out-of-range or negative floating-point value to an unsigned integer is undefined in C; on RISC-V it saturates. Use `ULLONG_MAX` from `<limits.h>` for portable code.
