# Comp Sci 799 Lab 1: Fuzzing Leaderboard

In this lab you build your own fuzzer and use it to find bugs in a **mystery target**:
a stripped binary that parses a structured text input. We injected a number of bugs into
it. Your score is the number of **distinct injected bugs** your fuzzer finds, shown on a
class leaderboard.

**This competition is mandatory, and it is how the whole project is graded.** If you do not
submit, you receive no credit for the project. Start early.

Part of the challenge is figuring out *what the target expects*. We do not tell you the
input format. A good fuzzer, good seeds, and attention to the feedback the target gives you
will get you there.

> **Due: December 1, 2026, 11:59 PM.** Submit on Gradescope with entry code **3Z6E53**.

---

## 1. What you get

```
lab1-leaderboard/
├── README.md              # this handout
├── bin_x86/
│   ├── target             # the target, instrumented for coverage (loads ./libsancov.so)
│   ├── target_fast        # the same target without instrumentation (faster)
│   └── libsancov.so       # no-op coverage runtime; replace it with your own
├── bin_arm64/             # the same three files, built for ARM64 Linux
├── sancov_weak.c          # weak no-op versions of every coverage hook
├── seeds/                 # a starter input or two; add your own
├── fuzzer.py              # skeleton from the earlier parts of Lab 1 (optional starting point)
└── sancov.c               # coverage runtime skeleton from the earlier parts of Lab 1
```

**Platform.** We recommend Linux (e.g. Ubuntu 22.04 or later; glibc 2.34 or newer).
`bin_x86/` is for x86-64; `bin_arm64/` is the same target built for ARM64 Linux (e.g. a VM on an
Apple Silicon Mac). The binaries do not run natively on macOS or Windows. The commands below
use `bin_x86/`; on ARM64, use `bin_arm64/` instead.

## 2. The target

Each binary reads **one input from standard input** (at most 1 MiB) and processes it, then
exits.

```sh
$ printf 'hello\n' | ./bin_x86/target_fast ; echo "exit=$?"
exit=0
```

What you can rely on:

- Input is read from stdin until EOF (max 1 MiB). There are no command-line arguments.
- The target is **deterministic**: the same input always behaves the same way. It performs
  no file, network, or clock-dependent I/O, so a crash you find will reproduce.
- Resource limits keep every run short; an input that loops is interrupted and the target
  then exits normally.

### Reading the feedback

The target writes short **status codes** to stderr, one per line, of the form `E` followed
by 8 hex digits, for example `Ea4e77f89`. Each distinct code corresponds to a distinct
internal error. Two inputs that produce **different** codes were handled differently; an
input that produces **no** code and exits 0 was accepted cleanly. The codes are opaque on
purpose — they are a signal you can use to tell inputs apart, not a message to read.

### What a bug looks like

When an injected bug is triggered, the process is **killed by SIGSEGV** (exit status 139,
or `returncode == -11` in Python). It prints nothing about the bug, and **every** injected
bug fails the same way; the target does not tell you which bug you hit. Deduplicating your
crashes is part of the work (see Section 5).

A normal run exits with status 0. Any crash is worth saving.

### Figuring out the format

You are expected to work out the input structure yourself. Useful, allowed techniques:

- Feed the target many inputs and watch the status codes and the coverage you receive.
- Use your seeds and mutations to probe which bytes and tokens change behavior.
- Harvest comparison operands with CMPLOG (Section 3) — the target compares the input
  against many internal constants.

You **may** reverse-engineer the binary if you wish; it is stripped and will take real
effort. You may **not** share what you learn about the format, or any crashing inputs, with
other teams.

## 3. Coverage feedback

`bin_x86/target` is compiled with coverage instrumentation (`trace-pc-guard` and `trace-cmp`),
about 40,000 edges, which fit in the 65,536-byte coverage map used in the earlier parts of
Lab 1. The instrumentation hooks are **not** inside the binary; they are loaded at run time
from **`libsancov.so` in the same directory as the binary** (it is linked with
`rpath=$ORIGIN`). Build your own runtime and drop it next to the binary:

```sh
clang -O2 -shared -fPIC sancov.c sancov_weak.c -o bin_x86/libsancov.so
COV_SHM=/tmp/my_cov_map ./bin_x86/target < seeds/1
```

`sancov_weak.c` gives weak no-op versions of every hook the binary calls, so your runtime
only needs to implement the ones you use:

- `__sanitizer_cov_trace_pc_guard_init`, `__sanitizer_cov_trace_pc_guard`
- `__sanitizer_cov_trace_cmp{1,2,4,8}`
- `__sanitizer_cov_trace_const_cmp{1,2,4,8}`
- `__sanitizer_cov_trace_switch`

> If you link your `sancov.c` **without** `sancov_weak.c` and miss a hook the binary needs,
> you will get `symbol lookup error: ... undefined symbol: __sanitizer_cov_...` at startup.
> Linking `sancov_weak.c` as well fixes that; your own definitions override the weak ones.

Comparison operands (CMPLOG) matter a lot here: many bugs sit behind comparisons against
specific values, and recovering those values is often the key to reaching them.

`bin_x86/target_fast` has no instrumentation. Use it for fast black-box runs and to replay
crashes.

## 4. What you build

Start from the fuzzer you built in Tasks 1–5 (`fuzzer.py`, `sancov.c`, `grammar.py`), or
use any other approach, language, and tools you like. The design is up to you. Techniques
that tend to pay off:

- **Coverage-guided** corpus scheduling: keep inputs that reach new edges.
- **Structure inference**: grow a grammar or dictionary as you learn what the target accepts.
- **Dictionaries and CMPLOG**: harvest constants from comparisons and feed them back in.
- **Stateful inputs**: some bugs need earlier parts of the input to set up state.
- **Throughput**: process start-up dominates small inputs; measure executions per second.

**Rules for the fuzzer:**

1. Submit, under `fuzzer/`, the source of whatever found your crashes, so staff can see how
   you did it.
2. Do the work within your own team — don't share crashing inputs, seeds, or notes about the
   target with other teams.
3. Staff may re-run your submission to check it reproduces your results; a result we cannot
   reproduce may be removed from the leaderboard.

## 5. Submitting and the leaderboard

Submit to the **Lab 1 Leaderboard** assignment on Gradescope (entry code **3Z6E53**) with
this layout:

```
submission/
├── crashes/        # crashing inputs, one per file
└── fuzzer/         # all source of the fuzzer that produced them (fuzzer.py, sancov.c, grammar, seeds, ...)
```

- Upload it as a single `.zip` with `crashes/` and `fuzzer/` at the top level (uploading loose
  files drops the folders).
- Put one crashing input per file in `crashes/`.
- Each submission is scored on its own; include all of your best crashes every time. Your
  standing reflects your best submission.
- The grader replays every input against a private build of the same target and counts the
  distinct bugs your inputs trigger. You see your **own count**, not which input hit which
  bug.
- A crash that is not one of the planted bugs is a candidate **real bug in the underlying
  program**. Report it to staff with the input so we can verify it.

Aim for a **diverse** set of crashes: inputs that reach different code and trigger different
behavior, rather than many near-identical copies of one crash.

## 6. Grading

Your grade for the **whole project** comes from this competition. It is mandatory: no
submission means no credit. We will decide the exact grading **after we have seen the
submissions**. The structure is:

- **Finding bugs earns a base score** — everyone who gets their fuzzer working and finds bugs
  gets credit.
- **Ranking** — your standing relative to other teams also counts.
- **Verified real bugs might count for bonus.** A genuine bug in the real underlying program
  (not one we planted), once reported and verified, is weighted above a planted bug.
- Your submitted fuzzer must run and reproduce your results; results we cannot reproduce may
  be removed.

## 7. Tips

- Start with `target_fast` and random/mutated inputs to get your pipeline working, then add
  coverage with `target`.
- Detect crashes with `returncode < 0`. Treat hangs (your own timeout) separately; they do
  not count as bugs.
- Always replay a crash once more before saving it. The target is deterministic, so a crash
  that does not reproduce points to a bug in your fuzzer.
- Watch coverage over time. If it flattens early, your inputs are probably missing whole
  parts of the input language — lean on CMPLOG and on growing your grammar.
