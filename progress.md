# Codexion — Progress

Tracks status against the 9-stage workflow in `CLAUDE.md`. Not part of the
graded deliverables (those are `coders/{Makefile,*.c,*.h}` and `README.md`).

## Decisions locked in
- All module files consolidated into `coders/` (was scattered across
  `cleanup/`, `conds/`, `loop/`, `scheduler/`); those dirs removed.
- Header renamed `codeion.h` -> `codexion.h`.
- 42 header comment blocks use placeholder login `MYLOGIN` /
  `MYLOGIN@student.42.fr` — find-and-replace with your real login before
  submission.
- Deadlock prevention: ordered dongle acquisition (lower id first), breaks
  Coffman's circular-wait condition.
- One min-heap implementation (`heap.c`) reused per-dongle for both `fifo`
  (key = arrival sequence) and `edf` (key = deadline).

## Stage checklist
- [x] 1. Arg parsing + validation (`parse.c`) — done. `is_valid_number`
  hand-parses digits into a `long`, bailing out the moment the running
  value exceeds `INT_MAX` (never calls `atoi`, whose overflow behavior is
  UB). `parse_scheduler` uses `strcmp`. `Makefile` and a minimal `main.c`
  test harness were written to unblock compiling. Build is clean
  (`-Wall -Wextra -Werror -pthread`), `norminette` passes on every file,
  valgrind shows 0 leaks on both a valid and an invalid-input run. Full
  invalid-input battery (wrong argc, 0, negative, overflow, non-numeric,
  decimal, bad scheduler, empty string) all correctly rejected with
  exit code 1 and no threads launched (none exist yet at this stage).
- [ ] 2. Time + logging utilities (`time.c`, `log.c`)
- [ ] 3. Init/cleanup of structs + mutexes (`init.c`, `cleanup.c`)
- [ ] 4. Naive coder loop, plain two-mutex acquisition (`coder.c`)
- [ ] 5. Monitor thread + burnout + stop conditions (`monitor.c`)
- [ ] 6. Dongle cooldown
- [ ] 7. Heap + fifo arbitration (`heap.c`, `scheduler.c`, `dongle.c`)
- [ ] 8. EDF arbitration
- [ ] 9. Full cleanup / leak pass (valgrind, tsan)

## Final test matrix (run once implementation is complete)
- [ ] `./codexion 1 800 200 200 200 3 50 fifo` — burnout ~800ms, log within 10ms
- [ ] `./codexion 5 800 200 200 200 7 50 fifo` / `edf` — completes, 0 burnouts
- [ ] Tight-parameter run — burnout logged within 10ms of theoretical instant
- [ ] Stress run, 100+ coders — no crash, no interleaved lines, no starvation
- [ ] Invalid input battery (7 args, 9 args, 0, -5, 2147483648, abc, 2.5, lifo)
- [ ] `valgrind --leak-check=full --show-leak-kinds=all` — clean on both a
      completing run and an invalid-input run
- [ ] `-fsanitize=thread` build — clean
- [ ] Log format verified character-for-character against spec
