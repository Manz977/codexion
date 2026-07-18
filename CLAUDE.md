# Codexion — Project Instructions
See @PROGRESS.md for current status

You are implementing **Codexion**, a 42 school project in C: a Dining Philosophers variant using POSIX threads. The repo structure and empty files already exist. **Work inside the existing files — do not restructure, rename, or add files without asking me first.**

This code will be defended in a peer evaluation where I must explain every line and may be asked to modify it live. Optimize for clarity and explainability over cleverness. After each module, give me a 3–5 sentence plain-English summary of what it does, why it's designed that way, and what an evaluator is likely to ask about it.

## Deliverables

- Executable `codexion`, built from `Makefile`, `*.c`, `*.h` inside `coders/`
- `README.md` at the repo root (spec at the bottom)

## Hard constraints (violating any of these = automatic project failure)

- Language: C. Compiles with `cc -Wall -Wextra -Werror -pthread` with zero warnings.
- Makefile rules: `$(NAME)`, `all`, `clean`, `fclean`, `re`. Must not relink unnecessarily (object files + correct dependencies).
- **No global variables.** All state lives in structs passed by pointer.
- **42 Norm compliance** (run `norminette` after every stage if installed; otherwise follow strictly):
  - Max 25 lines per function body; max 5 functions per file; max 80 columns; max 4 parameters per function
  - No `for`, `do...while`, `switch`, `case`, `goto` — use `while`
  - Variables declared at the top of the function, one per line, no initialization at declaration (assign on a separate line)
  - One instruction per line; tabs for indentation; header guards in `.h` files
- **Only** these external functions are allowed (anything else = failure):
  `pthread_create, pthread_join, pthread_mutex_init, pthread_mutex_lock, pthread_mutex_unlock, pthread_mutex_destroy, pthread_cond_init, pthread_cond_wait, pthread_cond_timedwait, pthread_cond_broadcast, pthread_cond_destroy, gettimeofday, usleep, write, malloc, free, printf, fprintf, strcmp, strlen, atoi, memset`
  No libft. No `exit()` from threads, no `clock_gettime`, no `nanosleep`, no `snprintf`.
- Zero memory leaks. Every mutex/cond destroyed, every allocation freed, including on error paths.
- No segfault, bus error, or double free on any input, valid or invalid.

## Program specification

Usage:
`./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler`

**Argument validation** (all 8 mandatory):

- The 7 numeric args must be strictly positive integers made of digits only. Reject: wrong arg count, empty strings, negatives, non-numeric characters, values that overflow int.
- `scheduler` must be exactly `"fifo"` or `"edf"` (use `strcmp`).
- On invalid input: print a clear error to stderr, return a non-zero exit code, launch no threads, leak nothing.

**Simulation model:**

- `number_of_coders` coder threads sit in a circle; there are exactly as many dongles as coders — one dongle *between* each pair of neighbors. Coder N's dongles are shared with coders N-1 and N+1 (coder 1 neighbors coder `number_of_coders`). Coders are numbered starting at 1.
- Coder loop: acquire left AND right dongle → compile for `time_to_compile` ms → release both dongles → debug for `time_to_debug` ms → refactor for `time_to_refactor` ms → immediately try to compile again.
- **Burnout:** a coder burns out if they do not *start* compiling within `time_to_burnout` ms of their last compile *start* (or of simulation start, if they've never compiled). One burnout stops the whole simulation.
- **Edge case — 1 coder:** there is only 1 dongle on the table, so compiling (which needs 2) is impossible. The coder takes one dongle, waits, and must burn out at ~`time_to_burnout` ms with a clean exit. This must not hang.
- **Dongle cooldown:** after a dongle is released, it cannot be taken by anyone until `dongle_cooldown` ms have elapsed since its release.
- **Scheduler arbitration:** when multiple coders are waiting on the same dongle, the dongle grants access according to the policy:
  - `fifo`: the coder whose request arrived first
  - `edf`: the coder with the earliest deadline, where deadline = `last_compile_start + time_to_burnout`
  - **You must implement a min-heap priority queue yourself** (mandatory per the subject — no library structures). Use ONE heap implementation for both policies; only the key differs (monotonic arrival sequence number for fifo, deadline for edf).
- **Monitor:** a separate dedicated monitor thread detects burnout and prints the burnout log **within 10 ms** of the actual burnout instant. It also detects the success condition.
- **Stop conditions:** (a) any coder burns out, or (b) every coder has compiled at least `number_of_compiles_required` times. Either way: all threads join cleanly, everything is freed, program exits.

**Logging** (timestamps = ms since simulation start, X = coder number):

```
timestamp_in_ms X has taken a dongle
timestamp_in_ms X is compiling
timestamp_in_ms X is debugging
timestamp_in_ms X is refactoring
timestamp_in_ms X burned out
```

- All output goes through one logging function that holds a dedicated print mutex — messages must never interleave.
- Every "is compiling" must be preceded by two "has taken a dongle" lines from that coder.
- Once the simulation-over flag is set, no state message may be printed. Nothing prints after "burned out".
- Timestamps in the output must be non-decreasing.

## Concurrency requirements — get these right and be able to justify them

- **Deadlock prevention:** the scheduler decides who among *competitors* gets a dongle; it does not by itself prevent circular wait. Implement an explicit strategy (e.g., ordered acquisition — always lock the lower-indexed dongle first — or all-or-nothing acquisition) and state in comments-free code + README which Coffman condition it breaks.
- **No data races:** `last_compile_start` and `compile_count` are written by the coder and read by the monitor/scheduler — protect each coder's mutable state with a per-coder mutex (or one clearly justified shared mutex). The sim-over flag gets its own mutex. Dongle state (holder, last-release timestamp, wait queue) is protected by that dongle's mutex.
- **Precise timing:** implement `get_time_ms` on top of `gettimeofday` (return a long of milliseconds). Implement a precise sleep that sleeps in small increments (e.g., 100–500 µs) and rechecks the sim-over flag — never one long `usleep` for a full phase. Use `pthread_cond_timedwait` for dongle waits so cooldown expiry and grant events wake waiters without busy-looping.
- **Liveness:** under `edf` with feasible parameters, no coder starves. Be ready to explain why the deadline ordering achieves this.
- **Desync at start:** stagger initial acquisition (standard philosophers technique, e.g., even/odd offset) so all coders don't slam the same pattern at t=0.

## Workflow — follow this exactly

1. Read every existing file in the repo first. Map planned modules onto the existing files and show me the plan **before writing any code**. Wait for my approval.
2. Implement in stages, compiling and testing after each: (1) arg parsing + validation, (2) time + logging utilities, (3) init/cleanup of structs and mutexes, (4) naive coder loop with plain two-mutex acquisition — no scheduler, no cooldown yet, (5) monitor thread + burnout + stop conditions, (6) dongle cooldown, (7) heap + fifo arbitration, (8) edf, (9) full cleanup/leak pass.
3. After each stage: build, run, show me the output, and give me the plain-English summary described above. Do not proceed to the next stage on a red build.
4. Final test matrix (run all, show results):
   - `./codexion 1 800 200 200 200 3 50 fifo` → burns out at ~800 ms, log within 10 ms, clean exit
   - `./codexion 5 800 200 200 200 7 50 fifo` and same with `edf` → completes, zero burnouts
   - A tight-parameter run of your choosing where burnout is unavoidable → burnout logged within 10 ms of the theoretical instant
   - A stress run with 100+ coders → no crash, no interleaved lines, no starvation under edf
   - Invalid input battery: 7 args, 9 args, `0`, `-5`, `2147483648`, `abc`, `2.5`, scheduler `lifo` → error + non-zero exit each time
   - `valgrind --leak-check=full --show-leak-kinds=all` on a completing run and on an invalid-input run → zero leaks, zero errors
   - A race check with `-fsanitize=thread` (test build only — the submitted Makefile keeps the mandated flags) → clean
5. Verify the log format character-for-character against the spec (no brackets, no colons, no extra words).

## README.md (repo root, in English)

- First line, italicized: `*This project has been created as part of the 42 curriculum by MYLOGIN.*` (leave MYLOGIN for me to replace)
- **Description**: goal + brief overview of the simulation
- **Instructions**: build, run, argument meanings, 2–3 example invocations with expected behavior
- **Resources**: real, verifiable references (Dining Philosophers, pthreads docs, EDF scheduling). Include an empty **"AI usage"** subsection with a TODO for me — I will write that part myself.
- **Blocking cases handled**: deadlock prevention mapped to Coffman's conditions, starvation prevention, cooldown handling, precise burnout detection, log serialization
- **Thread synchronization mechanisms**: which primitives are used where (`pthread_mutex_t`, `pthread_cond_t`), concrete examples of prevented race conditions, and how coder↔monitor communication stays thread-safe
