# LFX Mentorship Coding Challenge — RISC-V International

> **Project:** Broadening the RISC-V High Precision Code Base and Reach  
> **Mentor:** Kurt Keville (MIT)  
> **Applicant:** Bhavin Umatiya  

---

## 🎯 Challenge

Implement **Conway's Game of Life** with terminal-based graphics to demonstrate programming proficiency and systems-level thinking.

## 📁 Repository Structure

```
├── game_of_life.c      # Portable C implementation (RISC-V cross-compilable)
├── game_of_life.py      # Python scripted version (immediate demo)
└── README.md
```

## 🔧 How to Run

### Python (Quick Demo)
```bash
python game_of_life.py
```

### C (Native Compile)
```bash
gcc -o game_of_life game_of_life.c -Wall -std=c99
./game_of_life
```

### C (RISC-V Cross-Compile)
```bash
riscv64-unknown-elf-gcc -o game_of_life_rv game_of_life.c -Wall -std=c99
# Run via QEMU user-mode emulation:
qemu-riscv64 ./game_of_life_rv
```

## ✨ Features

| Feature | Description |
|:---|:---|
| **3 Seed Patterns** | Glider, Lightweight Spaceship (LWSS), and Pulsar oscillator |
| **Toroidal Grid** | Edges wrap around (top↔bottom, left↔right) for infinite plane simulation |
| **Real-Time Display** | Terminal-based animation with generation counter and alive cell tracking |
| **Cross-Platform** | Compiles on x86_64, ARM, and **RISC-V** without modification |
| **Portable C99** | No external dependencies; uses only `stdio.h`, `stdlib.h`, `string.h` |

## 🧬 Conway's Rules

1. Any **live** cell with 2 or 3 neighbors **survives**
2. Any **dead** cell with exactly 3 neighbors **becomes alive**
3. All other cells **die** or **stay dead**

## 🏗️ Why Two Implementations?

- **C version** — Demonstrates systems-level programming, portable across architectures including RISC-V. Directly relevant to the mentorship's goal of porting and optimizing code for RISC-V targets.
- **Python version** — Fulfills the challenge requirement of a "scripted language" implementation with immediate visual output.

## 👤 About Me

- **GitHub:** [Bhavin-umatiya](https://github.com/Bhavin-umatiya)
- **Merged PRs:** Zephyr RTOS (#106403), ROS 2 Controllers (#2245, #2259), BlackParrot RISC-V
- **Background:** 3rd Year ECE, Nirma University — RISC-V, FPGA, Embedded Systems
