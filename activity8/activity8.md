# Activity 8: Build It, Break It, Trace It

**CS-265: Advanced Programming Tools & Techniques** · In-class activity · 15 minutes · 5 points (effort)

Groups are fine; everyone submits their own answers on Canvas (text entry) by **11:59 PM today**.

`best` is a small program split into modules, the way you split `scores.c` in Activity 7. It reads lines like `blake 25` from a file and reports the count, the mean, and the best score. It comes with a `Makefile`, and it has a bug. You'll use make to build it, gdb to find the bug, and make again to rebuild only what your fix changed.

Whenever a question says **predict**, write your prediction down before you run anything.

## Setup (1 min)

```bash
cd ~/CS265/materials && git pull
mkdir ~/CS265/activity8
cp ~/CS265/materials/activity8/* ~/CS265/activity8/
cd ~/CS265/activity8
```

| File | What it is |
|---|---|
| `record.h`, `record.c` | Module that parses one `name score` line into a `struct record` |
| `tally.h`, `tally.c` | Module that keeps a running count, total, and best record |
| `main.c` | Client: opens the file, reads it line by line, prints the summary |
| `Makefile` | Instructions for make: how to build `best` from those files |
| `scores.txt` | Test input |

**Don't edit `main.c`.** Parts 2 and 3 use its line numbers.

## Part 1: Read the Makefile, then build (4 min)

```bash
cat Makefile
```

Each rule has a **target**, a colon, and its **prerequisites**. The indented line below it is the **recipe**, the command make runs to build the target. make runs a recipe only if the target is missing or **older** than one of its prerequisites. (A recipe line has to start with a Tab character, not spaces.)

1. Look at the rule for `tally.o`. Name its target, its prerequisites, and its recipe. `tally.c` doesn't `#include "record.h"`, so why is `record.h` listed as a prerequisite? (Hint: look at `tally.h`.)
2. **Predict** how many `gcc` commands the first `make` will run. Then run it and paste what it printed:

   ```bash
   make
   ```

3. Run `make` a second time. What did it print, and why didn't it compile anything?
4. `touch` updates a file's modification time without changing its contents, so to make it looks like you just edited the file. **Predict** which commands each `make` below will run, then run them:

   ```bash
   touch tally.c
   make
   touch record.h
   make
   ```

   Which commands ran each time? Why did touching `record.h` rebuild more?

## Part 2: It crashes. Where? (4 min)

```bash
./best scores.txt
```

It prints nothing except `Segmentation fault` (you may also see `(core dumped)`). Run it under gdb instead:

```bash
gdb -q ./best
```

If gdb asks **`Enable debuginfod for this session? (y or [n])`**, type `n` and press Enter. Then type these commands at the `(gdb)` prompt, one at a time:

```
run scores.txt
bt
print sp
print line
frame 1
print lineno
quit
```

`bt` (backtrace) lists the chain of function calls that led to where the program stopped. The function that was running is frame `#0`, and the function that called it is `#1`. `frame 1` switches to that caller, so you can print *its* variables. When you `quit`, gdb asks `Quit anyway? (y or n)`. Type `y`.

1. Which function, file, and line was running when the program crashed?
2. Paste the output of `bt`. What does frame `#1` tell you?
3. What are `sp` and `line`? `sp` came from `strchr(line, ' ')`. Why did `strchr` return that value for this line?
4. What was `lineno`? Find that line in `scores.txt`. What is different about it?

## Part 3: `next` vs. `step` (3 min)

Watch a good line go through the same code:

```bash
gdb -q ./best
```

```
break main.c:27
run scores.txt
next
continue
step
bt
next
print sp
quit
```

The breakpoint is on the line that calls `parse_record`. `next` runs the current line, including any functions it calls, and stops at the next line. `step` also runs the current line, but if the line calls one of your functions, it stops at the first line inside that function. `continue` runs until the program hits a breakpoint again, which here means the next time around the loop.

1. After the first `next`, which line of `main.c` was gdb on? Did it stop anywhere inside `parse_record`?
2. After `step`, which function and file were you in, and what was `line`?
3. Compare `print sp` here with `print sp` in Part 2. Why does line 10 of `record.c` (`*sp = '\0';`) work for this line of input but crash for the line from Part 2?

## Part 4: Fix it and rebuild only what changed (2 min)

Edit `record.c`. Right after the `strchr` line, and **before** `*sp = '\0';`, add a check: if `sp` is `NULL`, return 0. (`main` already prints a "skipped" message whenever `parse_record` returns 0.)

**Predict** which commands make will run. Then:

```bash
make
./best scores.txt
```

1. Paste your fix (the two or three lines you added).
2. Which commands did make run? Why didn't it recompile `main.c` or `tally.c`?
3. Paste the output of `./best scores.txt`. Line 6 has a space in it, so why was it skipped too? (Look at the `sscanf` line in `record.c`.)

If `./best` still crashes, check that the new `if` comes before `*sp = '\0';`, that you wrote `==` rather than `=`, and that you ran `make` after saving.

## Part 5: Project 2 check-in (1 min)

`best` crashed because it used a function's result (`strchr`'s) without checking it first. In Project 2, the same rule applies to what `sscanf` and `fopen` return.

```bash
cd ~/CS265/project2
bash check_p2.bash
```

1. Paste the line of your `logreport.c` that checks the return value of `sscanf`. If you haven't written it yet, write "not yet."
2. Paste the last line of the `check_p2.bash` output (`== N passed, M failed`).
3. Optional: name one thing in Project 2 you're stuck on, so we can go over it in class.

## Submit on Canvas

1. Part 1: your answers to questions 1–4.
2. Part 2: your answers to questions 1–4.
3. Part 3: your answers to questions 1–3.
4. Part 4: your answers to questions 1–3.
5. Part 5: your answers to questions 1–3.
