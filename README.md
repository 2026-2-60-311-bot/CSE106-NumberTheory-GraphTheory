# Custom C Header Files for Number Theory and Graph Theory

**Course:** CSE106, East West University
**Author:** Akaid Ibn Akter (2026-2-60-311)

Two small C libraries written with the C standard library only, plus a test program.

| Library | Functions |
|---|---|
| `numberTheory` | `GCD`, `isPrime`, `nPr`, `nCr` |
| `graphTheory` | `createGraph`, `createAdjacencyMatrix`, `printDegree` |

## Repository layout

```
.
├── numberTheory.h / numberTheory.c
├── graphTheory.h  / graphTheory.c
├── main.c              test program
├── test_output.txt     output of one test run
├── docs/               project report and user manual (PDF)
└── screenshots/        source and output images used in the report
```

## Compile and run

```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c numberTheory.c graphTheory.c -o cse106_project
./cse106_project          # Linux / macOS
.\cse106_project.exe      # Windows PowerShell
```

## Using the libraries

Copy the four library files next to your program and include the headers:

```c
#include "numberTheory.h"
#include "graphTheory.h"
```

- Seed the generator once in your program: `srand((unsigned int)time(NULL));`
- Free returned arrays row by row (`E` rows for an edge list, `N` rows for a matrix), then the outer pointer.
- Invalid input: `GCD`, `nPr` and `nCr` return `-1`; `isPrime` returns `false`; the graph creators return `NULL`; `printDegree` prints an error.
- `nPr` and `nCr` return `0` when `r > n`.

See the user manual in `docs/` for the full function reference.

## Testing

`main.c` prints the expected value beside each number-theory result, and checks degree sums for the random graphs. Random graphs differ between runs.
