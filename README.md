# Garden Graph Generator | CMPM147 Room Graph Tiny Generator
## Overview

A procedural graph generator that creates garden-themed layouts using BFS-based connection algorithms. This graph generator creates representations of garden spaces where nodes represent garden features (fountains, pathways, benches, etc.) and weighted edges represent connections between them.

---

## Files

1. `graph.h` - Defines the data structures and functions for the garden graph generator.
2. `graph.cpp` - Implementation file which includes BFS node generation, loop additives, naming conventions, and graph printing/metrics. 
3. `main.cpp` - ain program that runs five test cases with different parameters.
4. `makefile` - Executable file generated when running make or compiling manually.
5. `garden` - File the program builds to.
6. `garden_output.txt` - Output file.

---

## Usage

Example files `garden` and `garden_output.txt` are provided. Otherwise run the following:
1. `make clean`
2. `make`
3. `make run`
---
To view the files:
1. `./garden` in the terminal after running `make`.
2. Manually open `garden_output.txt`.