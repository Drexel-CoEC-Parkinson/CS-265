# Activity 7: Split It Up

**CS-265: Advanced Programming Tools & Techniques** · In-class activity · 15 minutes · 5 points (effort)

Groups are fine; everyone submits their own answers on Canvas (text entry) by **11:59 PM today**.

`scores.c` is a small program written as a single file. You'll split it into a **module** (`stats.c`), the module's **interface** (`stats.h`), and a **client** (`main.c`), build the pieces separately, and then look at two ways a module protects itself: `static` and the include guard.

## Setup (1 min)

```bash
cd ~/CS265/materials && git pull
mkdir ~/CS265/activity7
cp ~/CS265/materials/activity7/* ~/CS265/activity7/
cd ~/CS265/activity7
```

Compile everything with the course compile line, adding `-c` when you only want a `.o` file:

```bash
gcc -Wall -Wextra -g -std=c99 -c file.c
```

## Part 1: Split the file (6 min)

Read `scores.c`. It has four pieces: a `struct summary` type, a helper function `sum`, a function `summarize`, and `main`. A `struct` groups several variables under one name; here, `summarize` returns the lowest score, the highest score, and the mean together.

Make three new files. Don't change `scores.c` itself; you'll use it in Part 2.

| File | Contains |
|---|---|
| `stats.h` | An include guard named **`STATS_H`**, the `struct summary` definition, and a prototype for `summarize`. **Not** `sum`: it's a private helper. |
| `stats.c` | `#include "stats.h"`, then the definitions of `sum` and `summarize`, in that order |
| `main.c` | `#include <stdio.h>`, `#include "stats.h"`, then `main` |

Start each file with a one-line comment saying what it is. A header with an include guard looks like this:

```c
#ifndef STATS_H
#define STATS_H

/* ... the header's contents ... */

#endif
```

**Tip:** you can start from copies and delete what doesn't belong: `cp scores.c stats.c` and `cp scores.c main.c`. In vim, `:set number` shows line numbers, and `:10,33d` deletes lines 10 through 33.

## Part 2: Build the pieces (2 min)

```bash
gcc -Wall -Wextra -g -std=c99 -c stats.c
gcc -Wall -Wextra -g -std=c99 -c main.c
gcc -Wall -Wextra -g -std=c99 main.o stats.o -o scores2
./scores2
gcc -Wall -Wextra -g -std=c99 scores.c -o scores
./scores
nm stats.o
```

Fix any warnings or errors before going on.

1. Do `./scores2` and `./scores` print the same line? Paste it.
2. Paste the output of `nm stats.o`. What letter appears next to `sum`?

## Part 3: Keep a helper private (3 min)

`peek.c` belongs to someone who went around your header: it declares `sum` by hand and calls it. Build it against your module:

```bash
gcc -Wall -Wextra -g -std=c99 -c peek.c
gcc -Wall -Wextra -g -std=c99 peek.o stats.o -o peek
./peek
```

Now put the word `static` at the start of `sum`'s definition in `stats.c`, so it begins `static int sum(`. Rebuild and try again:

```bash
gcc -Wall -Wextra -g -std=c99 -c stats.c
nm stats.o
gcc -Wall -Wextra -g -std=c99 peek.o stats.o -o peek
gcc -Wall -Wextra -g -std=c99 main.o stats.o -o scores2
./scores2
```

If `gcc -c stats.c` says `static declaration of 'sum' follows non-static declaration`, `sum` is declared before its definition: either you put its prototype in `stats.h` (take it out), or `sum` comes after `summarize` in `stats.c` (move it above).

1. What did `./peek` print before you added `static`?
2. After adding `static`, what letter does `nm` show next to `sum`? (Uppercase means other files can see the name; lowercase means they can't.)
3. Building `peek` now fails. Which step failed (compile or link), and how can you tell?
4. Why does `scores2` still work, even though it also uses `sum`?

## Part 4: What the include guard does (3 min)

`twice.c` includes `stats.h` two times. That's common in real programs, where one header includes another. Compile it, then count how many copies of the struct definition the preprocessor produced:

```bash
gcc -Wall -Wextra -g -std=c99 -c twice.c
gcc -E twice.c | grep -c 'struct summary {'
```

Now make a copy of your header with the guard removed, and a copy of `twice.c` that uses it:

```bash
grep -v -e STATS_H -e '#endif' stats.h > noguard.h
sed 's/stats\.h/noguard.h/' twice.c > twice2.c
gcc -E twice2.c | grep -c 'struct summary {'
gcc -Wall -Wextra -g -std=c99 -c twice2.c
```

1. What did the two `grep -c` commands print? In your own words, what did the guard do the second time `stats.h` was included?
2. Paste the **first** error from compiling `twice2.c`.
3. **Predict, no need to test:** a classmate moves the whole body of `summarize` into `stats.h`, and both `main.c` and `stats.c` include it. Each file compiles with `-c`. Which step fails next, and why?

## Submit on Canvas

1. Part 1: paste your `stats.h`.
2. Part 2: your answers to questions 1 and 2.
3. Part 3: your answers to questions 1–4.
4. Part 4: your answers to questions 1–3.
