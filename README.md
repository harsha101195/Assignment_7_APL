# Basic Statistics in C, OCaml, and Python (CLI)

This project computes **mean**, **median**, and **mode** for a list of integers, implemented in three languages and paradigms:

- **C**: Procedural
- **OCaml**: Functional
- **Python**: Object-Oriented

Each implementation accepts the integers as **command-line arguments**.

---

## Quick Start

### 1) C (Procedural)

**Build** (requires a C compiler such as `gcc`):

```bash
cd c
gcc -O2 -std=c11 -o stats_c stats.c
```

**Run**:

```bash
./stats_c 1 2 2 3 4
```

**Output example**:
```
Count: 5
Input: 1 2 2 3 4
Mean: 2.40
Median: 2.00
Mode(s): 2
```

---

### 2) OCaml (Functional)

**Build/Run** (requires OCaml toolchain):

```bash
cd ocaml
ocamlc -o stats_ocaml stats.ml
./stats_ocaml 1 2 2 3 4
```

(Alternatively with `ocaml` interpreter: `ocaml stats.ml 1 2 2 3 4`.)

---

### 3) Python (Object-Oriented)

**Run** (Python 3.8+):

```bash
cd python
python stats.py 1 2 2 3 4
```

---
