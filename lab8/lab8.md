# Lab 8: Build It, Debug It, Speed It Up

**CS-265: Advanced Programming Tools & Techniques** · 10 questions · 100 points · Due **Sunday 11:59 PM**

`ladder` ranks the players in a game league. Each line of its input holds a player's name and their points from three rounds, and `ladder` prints the five players with the highest averages and how many players qualify for the finals. Like `best` in Activity 8, it is split into modules. This time there's no Makefile: you'll write one. Then you'll use gdb to find out why `ladder` ranks the wrong player first, and finally you'll measure how much faster the program gets from compiler optimization and from a better algorithm.

## Setup

```bash
cd ~/CS265/materials && git pull
mkdir ~/CS265/lab8
cp ~/CS265/materials/lab8/* ~/CS265/lab8/
cd ~/CS265/lab8
mv lab8_template.txt lab8.txt
```

| File | What it is |
|---|---|
| `player.h`, `player.c` | Module for one player: `struct player`, parsing a line, the average, and comparing two players |
| `board.h`, `board.c` | Module for the whole ladder: an array of players from `malloc`, sorting it, printing it |
| `main.c` | Client: reads the file, fills the board, sorts it, prints it |
| `gendata.c` | A separate one-file program that makes large test files |
| `players.txt` | Test input: 12 players |

Answer in `lab8.txt`. For each question, paste the **exact command** you ran and its **output**, plus any explanation asked for.

**Predict first.** Where a question says PREDICT, write your prediction in `lab8.txt` *before* you run anything. A wrong prediction loses no points. A blank one does.

**Line numbers matter.** Part 2 uses line numbers in `main.c`, `player.c`, and `board.c`. Don't edit any `.c` file until a question tells you to.

**`noclobber` is on.** The course `.bashrc` stops `>` from overwriting a file that already exists. If you need to redo a step that writes a file with `>`, use `>|` instead (for example, `./ladder big.txt >| O0.out`).

---

## Part 1: make

## Q1. Build it by hand first (10 pts)

1. Build `ladder` the way you did in Activity 7, one file at a time, then run it:

   ```bash
   gcc -Wall -Wextra -g -std=c99 -c main.c
   gcc -Wall -Wextra -g -std=c99 -c player.c
   gcc -Wall -Wextra -g -std=c99 -c board.c
   gcc -Wall -Wextra -g -std=c99 main.o player.o board.o -o ladder
   ./ladder players.txt
   ```

   Paste the output of `./ladder`. (The ranking is wrong. You'll fix that in Q7.)

2. A `.o` file has to be rebuilt whenever its `.c` file **or any header that `.c` file includes** changes, even a header it includes only indirectly. Find the includes two ways, and paste both outputs:

   ```bash
   grep '#include "' *.c *.h
   gcc -MM main.c player.c board.c
   ```

   `gcc -MM` reads each `.c` file, follows its `#include "..."` lines (including the ones inside headers), and prints the list of files that `.o` depends on, in Makefile form.

3. `board.c` doesn't include `player.h`, yet `gcc -MM` lists `player.h` for `board.o`. Why?
4. Suppose you edit only `player.c`. Which of the four `gcc` commands above do you have to run again? Which ones do you have to run again if you edit `player.h`?

Remove what you built, so make can start fresh in Q2:

```bash
rm -f ladder *.o
```

## Q2. Write a Makefile (10 pts)

Create a file named `Makefile` (capital M, no extension) in `~/CS265/lab8` that builds `ladder`. It must have:

- Two variables at the top: `CC = gcc` and `CFLAGS = -Wall -Wextra -g -std=c99`
- A rule for `ladder` that links `main.o`, `player.o`, and `board.o`. Make it the **first** rule in the file.
- One rule for each `.o` file. Its prerequisites are the `.c` file and every header from that `.o` file's line of `gcc -MM` output. Its recipe compiles with `-c`.
- A `clean` rule whose recipe is `rm -f ladder *.o`
- Every recipe uses `$(CC) $(CFLAGS)`, not `gcc` and the flags typed out.

Each recipe line must start with a **Tab**, not spaces. In vim, press the Tab key. (`:set list` shows each Tab as `^I`; `:set nolist` turns that off.)

When it's written, run:

```bash
make
./ladder players.txt
```

1. Paste the output of `make`. It should be the same four `gcc` commands as in Q1, with the same flags.
2. Paste the rule for `board.o` from your Makefile.

You'll submit your Makefile. (Q5 adds to it.)

## Q3. Put make to work (10 pts)

1. Run `make` again. Paste what it printed, and explain why it didn't compile anything.
2. `touch` updates a file's modification time without changing its contents. **PREDICT** which `gcc` commands each `make` below will run. Then run them and paste the output.

   ```bash
   touch player.c
   make
   touch board.h
   make
   touch player.h
   make
   ```

3. Explain why touching `player.h` rebuilt more `.o` files than touching `board.h` did.
4. `make -n` prints the commands make *would* run, without running them. Run:

   ```bash
   touch main.c
   make -n
   make
   ```

   Paste all of the output. How can you tell from it that `make -n` didn't compile anything?
5. make's most famous error: a recipe line that starts with spaces. This `sed` command writes a copy of your Makefile with each recipe line's Tab replaced by four spaces. `make -f` tells make to read a file other than `Makefile`:

   ```bash
   sed 's/^\t/    /' Makefile > Makefile.spaces
   make -f Makefile.spaces
   rm -f Makefile.spaces
   ```

   Paste the error. What does the number after `Makefile.spaces:` tell you?

## Q4. A missing prerequisite (10 pts)

What happens if a Makefile leaves out a header?

1. Make a copy of your Makefile with one prerequisite missing:

   ```bash
   cp Makefile Makefile.bad
   ```

   In `Makefile.bad`, delete `player.h` from the prerequisites of `board.o` and nothing else. Paste the new `board.o:` line.

2. In `player.h`, change the qualifying average from `70.0` to `60.0`:

   ```c
   #define QUALIFY  60.0    /* average needed to qualify for the finals */
   ```

   **PREDICT** which `gcc` commands `make -f Makefile.bad` will run. Then run it, and run the program:

   ```bash
   make -f Makefile.bad
   ./ladder players.txt
   ```

   Paste both outputs.

3. Count the players whose average is 60 or more, using AWK (from Lab 3):

   ```bash
   awk '($2 + $3 + $4) / 3 >= 60' players.txt | wc -l
   ```

   Paste the count. Does it match the last line of `ladder`'s output? The first line says `Qualifying average: 60.0`. Explain how the program can print `60.0` and still count with `70.0`. Which `.o` file is out of date, and why didn't `make -f Makefile.bad` rebuild it?

4. Now use your real Makefile:

   ```bash
   make
   ./ladder players.txt
   ```

   Paste both outputs. Which command did make run that `Makefile.bad` didn't?

5. **Put it back.** Change `QUALIFY` back to `70.0` in `player.h`, run `make`, and delete the bad copy with `rm -f Makefile.bad`. The rest of the lab assumes `70.0`.

## Q5. Two programs, `all`, and `.PHONY` (10 pts)

`gendata.c` is a second, separate program: it prints made-up players. Add it to your Makefile.

1. Add a rule for `gendata`. Its only prerequisite is `gendata.c`, and its recipe compiles and links in one step:

   ```make
   gendata: gendata.c
   	$(CC) $(CFLAGS) gendata.c -o gendata
   ```

   (Type a real Tab at the start of the recipe line.)

2. Plain `make` builds only the **first** target in the file. Add this rule **above** the `ladder` rule, so it becomes the first one:

   ```make
   all: ladder gendata
   ```

   `all` has no recipe. It's a name for "everything," and building it means building its prerequisites.

3. Change the `clean` recipe to `rm -f ladder gendata *.o`.

Then run:

```bash
make clean
make
make
./gendata 3
```

4. Paste the output. What did the second `make` print?

5. A target like `clean` isn't a file; it's just a name for a command. Watch what happens when a file with that name exists:

   ```bash
   touch clean
   make clean
   ls
   ```

   Paste the output. Did `clean` remove anything? Why did make decide there was nothing to do?

6. Tell make that `all` and `clean` are not files, by adding this line anywhere in your Makefile:

   ```make
   .PHONY: all clean
   ```

   Run `make clean` again (with the `clean` file still there) and paste the output. Then remove the empty file with `rm clean` (answer `y` if it asks) and run `make` to rebuild everything.

Your submitted Makefile is the one you have at the end of this question.

---

## Part 2: gdb

In Activity 8 you used `run`, `bt`, `print`, `frame`, `break`, `next`, `step`, and `continue`. This part adds three more: `finish`, `delete`, and a breakpoint with a condition.

Start gdb with `gdb -q ./ladder`. When gdb asks **`Enable debuginfod for this session? (y or [n])`**, type `n`. When you `quit` while the program is still running, gdb asks `Quit anyway? (y or n)`. Type `y`.

## Q6. A tour of a running program (10 pts)

```bash
gdb -q ./ladder
```

Type these at the `(gdb)` prompt, one at a time, and keep the output for the questions:

```
break player_average
run players.txt
bt
print *p
print p->points[1]
finish
continue
finish
delete 1
break board_print
continue
print b->count
print b->players[1]
print *b
quit
```

- `break` with a function name stops at the first line of that function.
- `finish` runs until the current function returns, then prints the value it returned (`Value returned is ...`).
- `delete 1` removes breakpoint 1, so the program won't stop in `player_average` 12 times.
- `print *p` prints the whole struct that `p` points to.

1. Paste the output of `bt`. Which function called `player_average`, and on which line of `main.c` did that chain of calls start?
2. Paste the output of `print *p`. The `name` and `points` are already filled in, but `avg` is `0`. Look at line 14 of `player.c`. Why hasn't `avg` been set yet?
3. Paste the two `Value returned` lines. Which player does each belong to? (Look at the `line=` value gdb shows with `player_parse`.) `ladder` prints these averages as `54.67` and `86.33`. What in `board.c` makes it print only two decimal places?
4. Paste the output of `print b->players[1]`. Which player is in `players[1]`, and what rank does `ladder` print for that player?
5. Paste the output of `print *b`. `players` prints as a long hexadecimal number, not as a list of players. What is that number? Compare `count` and `cap`: how many players did `board_init` make room for, and how many of those places are in use?

## Q7. Find the ranking bug (10 pts)

From Q1, `ladder` prints `rio` in first place with `54.67`, above players with averages near 90. `rio` is also the first line of `players.txt`.

`board_sort` in `board.c` is an **insertion sort**. It takes each player in turn (`key`) and slides it left past every player that should rank below it. Line 36, `b->players[j + 1] = key;`, is where `key` lands. If `key` ranks above everyone to its left, it should land in `players[0]`.

A breakpoint can have a **condition**: gdb stops there only when the condition is true. Stop at line 36 only when `key` has a higher average than the player currently in `players[0]`:

```bash
gdb -q ./ladder
```

```
break board.c:36 if key.avg > b->players[0].avg
run players.txt
print i
print j
print key.name
print key.avg
print b->players[0].name
print b->players[0].avg
quit
```

1. Paste the output from `run` through the last `print`.
2. `key` outranks `players[0]`, so it belongs in `players[0]`. Which element will line 36 store it in instead? (Use the value of `j`.)
3. Read the `while` condition on line 32. Why did the loop stop with `j` at that value, without ever comparing `key` with `players[0]`?
4. Fix line 32 by changing **one** thing in it. Paste the fixed line.
5. **PREDICT** which commands `make` will run now. Then run `make` and `./ladder players.txt`, and paste both outputs.
6. Run the same gdb commands again on the fixed program. What is `j` now, and which element does line 36 store `key` in?

---

## Part 3: How fast is it?

`ladder` is fast enough for 12 players. To see the difference, you need more. `./gendata N` prints `N` made-up players in the same format as `players.txt`.

The `time` command runs another command and reports three times when it finishes:

- `real`: time on the clock, from start to finish
- `user`: time the CPU spent running your program's own code
- `sys`: time the CPU spent in the operating system on your program's behalf (opening and reading files, for example)

tux is shared, so `real` goes up when other people are busy. Compare **`user`** times. Your numbers will differ from your classmates' numbers and from run to run; that's expected.

## Q8. `-O0` vs. `-O2` (10 pts)

gcc's `-O` options choose how hard it tries to **optimize**, that is, to make the program run faster without changing what it does. `-O0` means no optimization (it's also what you get when you don't give an `-O` option). `-O2` turns on most of gcc's optimizations.

A variable set on make's command line, like `make CFLAGS=-O2`, **replaces** the value from the Makefile for that run.

```bash
./gendata 40000 > big.txt
wc -l big.txt
make clean
make CFLAGS=-O0
time ./ladder big.txt > O0.out
make CFLAGS=-O2
make clean
make CFLAGS=-O2
time ./ladder big.txt > O2.out
diff O0.out O2.out
cat O2.out
```

The program's output goes to `O0.out` and `O2.out`; `time` prints its report on the screen.

1. Paste all of the output.
2. Divide the `-O0` `user` time by the `-O2` `user` time. How many times faster was the `-O2` build?
3. The first `make CFLAGS=-O2` (the one before `make clean`) didn't compile anything. Why not? What does make look at when it decides whether to rebuild a file, and what doesn't it look at?
4. `diff` printed nothing. What does that tell you about the two builds?

## Q9. What else did `CFLAGS=-O2` change? (10 pts)

1. Compare the `gcc` commands from `make CFLAGS=-O2` with the ones from plain `make` in Q5. Which four options are missing, and why are they missing?
2. Try to debug the `-O2` build:

   ```bash
   gdb -q ./ladder
   ```

   This time gdb asks the debuginfod question **before** the first `(gdb)` prompt. Type `n`. Then:

   ```
   break board.c:36
   quit
   ```

   gdb asks `Make breakpoint pending on future shared library load? (y or [n])`. Type `n`. Paste the line that starts with `(No debugging symbols` and the line gdb printed after `break board.c:36`. Which missing option causes this?

3. Build with `-O2` **and** the course flags, and time it again:

   ```bash
   make clean
   make CFLAGS="-Wall -Wextra -g -std=c99 -O2"
   time ./ladder big.txt > O2g.out
   diff O2.out O2g.out
   ```

   Paste the output. Is the `user` time close to the `-O2` time from Q8? What does that tell you about whether `-g` slows a program down?

4. Go back to the Makefile's own flags before you go on:

   ```bash
   make clean
   make
   ```

   Paste the `gcc` command make ran for `board.c`.

## Q10. A better algorithm beats a better compiler (10 pts)

Insertion sort compares a lot. On `big.txt` it calls `player_cmp` about **400 million** times. The C library's `qsort` sorts the same 40,000 players with about **560 thousand** calls.

`qsort` can sort an array of anything. You give it the array, the number of elements, the size of one element, and a compare function. It hands that function two `const void *` pointers (`void *` means "a pointer to anything"), so a small wrapper passes them on to `player_cmp`.

1. In `board.c`, replace the insertion sort, from the comment `/* Insertion sort: ... */` through the closing `}` of `board_sort`, with exactly this:

   ```c
   /* qsort hands its compare function two pointers to void. */
   static int cmp_for_qsort(const void *a, const void *b)
   {
       return player_cmp(a, b);
   }

   void board_sort(struct board *b)
   {
       qsort(b->players, b->count, sizeof b->players[0], cmp_for_qsort);
   }
   ```

   (`board.c` already includes `<stdlib.h>`, where `qsort` is declared.)

2. **PREDICT** which commands `make` will run. Then:

   ```bash
   make
   ./ladder players.txt
   time ./ladder big.txt > q.out
   diff O0.out q.out
   ```

   Paste all of the output. `make` must print no warnings.

3. The Makefile's flags have no `-O` option, so this build is unoptimized, like the `-O0` build in Q8. How many times faster is its `user` time than the `-O0` insertion sort? Than the `-O2` insertion sort? (If `user` shows `0m0.000s`, run it two or three more times and use the largest value.)
4. In two or three sentences: why did changing the algorithm help so much more than `-O2` did? Use the numbers of `player_cmp` calls.
5. Run `valgrind --leak-check=full ./ladder players.txt` and paste the two summary lines (`All heap blocks were freed` or `definitely lost:`, and `ERROR SUMMARY`).

---

## Submitting

1. Copy your files back to your own computer:

   ```bash
   scp <you>@tux.cs.drexel.edu:CS265/lab8/{lab8.txt,Makefile,board.c} .
   ```

2. Upload `lab8.txt`, your `Makefile`, and your final `board.c` (the `qsort` version) to the **Lab 8** assignment on Canvas.

Late policy: −10 / −20 / −30 per day; not accepted after 4 days.
