# Inference & Performance

**From Python contributor to kernel engineer — without copying anyone's portfolio.**

An 18-week, part-time (12 hours/week) study-and-build plan: learn the machine —
memory hierarchy, floating point, and the discipline of measurement — then convert
it into five artifacts that each carry a number.

> The kernel does not get faster because the code gets cleverer. It gets faster
> because it stops waiting on memory.

## Why this repo exists

The gap between a good Python contributor and someone who builds inference
engines is not languages or frameworks. It is the machine. This repo is that
gap being closed in public, one measured rung at a time — starting from the
prerequisites, in C, built by hand.

Every prerequisite is learned by building the thing that needs it. If a week
produced no file and no number, it was not a study week.

## Phase 1 — The six prerequisites

*Do not advance until the gate passes.*

| # | Subject | What specifically | Gate |
|---|---------|-------------------|------|
| 01 | **C** | Pointers, struct layout & padding, malloc/free, alignment, build flags | Hash map + tensor struct, ASan clean |
| 02 | Memory hierarchy | Cache lines, levels & latency, bandwidth vs. latency, prefetching, TLB | Predict a 1024² matvec floor within 20% |
| 03 | Floating point | fp32/fp16/bf16 ranges, ulp, cancellation, accumulation dtype, int8 scales | Explain `32768f16 − 6`; int32 accumulate |
| 04 | Transformers *(parallel)* | QKV shapes, multi-head, causal mask, MLP, RMSNorm, KV cache, decode vs. prefill | Draw one decode step with every shape |
| 05 | Benchmarking | Warmup, median vs. mean, p95, checksums, baseline discipline | Time *and* checksum matching scalar |
| 06 | SIMD (NEON) | Load, mask, accumulate, horizontal reduce; then `sdot` | NEON checksum identical to scalar |

**Current status (Phase 1, subject 01 — in progress):**

- [x] Beej's Guide to C: Ch. 1–5 (incl. Pointers I)
- [x] Beej Ch. 6 — Arrays
- [x] Beej Ch. 7 — Strings
- [~] Beej Ch. 8 — Structs (started)
- [~] Beej §12.1–12.3 — malloc/free, error checking, allocating arrays
- [ ] `01-dynamic-array` — Vec: init / push / free, ASan clean
- [ ] `02-tensor` — tensor struct with shape + bounds-checked indexing
- [ ] `03-hashmap` — string → tensor hash map
- [ ] **C gate:** hash map + tensor struct, ASan/UBSan clean, zero leaks

**Deliberately skipped** (year-2 concerns, or a different lane entirely —
adding them now is how the plan dies): C++, Rust, CUDA, compilers/MLIR,
distributed systems, evals frameworks, papers before implementations.

## Phase 2 — The ladder

Five rungs, each reusing the last. By month four this is not five projects —
it is one engine with five measurements attached.

| Rung | Project | Weeks | The number |
|------|---------|-------|------------|
| 1 | **Tokenizer** — BPE in C, table-driven, zero allocation after init | 2 | ≥ 50 MB/s against HuggingFace `tokenizers` |
| 2 | **int8 matvec + roofline** — scalar, then NEON; per-channel scales, int32 accumulation, 256 → 2048 square | 3 | ≥ 50% of computed memory-bandwidth ceiling, up from ~9% |
| 3 | **Transformer in C** — own binary format, loader, embedding, attention, KV cache, greedy decode; 2M–15M params | 4 | tok/s vs. llama.cpp on the same model, plus token-for-token parity |
| 4 | **Quantization curve** — int8, then 4-bit; per-channel vs. per-tensor, same model throughout | 2 | 4–6 points: perplexity on one axis, tok/s on the other |
| 5 | **The thesis project** — LUT matmul on ARM, a CPU continuous-batching server, or the Rung 3 engine shrunk to 512 KB on an ESP32 | 6–8 | One falsifiable claim, with the data that could have refuted it |

Timeline: prerequisites W1–8 · Rung 1 W9–10 · Rung 2 W11–13 ·
Rung 3 W14–17 · Rung 4 W18–19 · Rung 5 months 5–6.
Transformer reading runs in parallel from week 1.

### Definition of done — all four, or it is not finished

1. A number, against a named baseline
2. A correctness proof that could fail
3. A write-up including what didn't work
4. A README command that reproduces it

## Phase 3 — The routine

Twelve hours a week, fixed shape: 2 h/day Mon–Thu writing code (no videos,
no tab-hopping), the hardest block Saturday, and a Sunday hour of benchmark
log + write-up + planning.

**Five rules**

1. One rung at a time — no next rung until the current one has a number and a write-up.
2. Write code daily — reading without typing does not count as study.
3. Never optimize without a baseline — the "before" number lives next to the "after".
4. 20% reading, 80% building — papers are rewards for a slow implementation.
5. Publish at every rung — a short post with one number beats a perfect post never written.

Honest risks to watch: chasing kernel perfection on Rung 2 (ship at 50% and
move on), reading more than building out of fear of the blank file, waiting
until month three to write anything up, and switching lanes mid-plan.

## Checkpoints

| Checkpoint | When | The test, precisely |
|------------|------|---------------------|
| C gate | W4 | Hash map + tensor struct, ASan/UBSan clean, zero leaks |
| Machine gate | W6 | Predicted vs. measured bandwidth within 20% on your own machine |
| Transformer gate | W8 | All tensor shapes reproduced on paper, from memory |
| Rung 1 done | W10 | ≥ 50 MB/s, parity with HuggingFace on 1,000 strings |
| Rung 2 done | W13 | ≥ 50% of bandwidth ceiling; SIMD checksum equals scalar |
| Rung 3 done | W17 | 20 coherent tokens; identical greedy ids to PyTorch; tok/s reported |
| Rung 4 done | W19 | Curve with ≥ 4 points; perplexity delta stated per point |
| Portfolio gate | M6 | 3 repos, 3 write-ups, every README reproduced by a stranger |

## Repository layout

```
01-dynamic-array/   Vec (init / push / free) — first mini-project, in progress
02-tensor/          Tensor struct: flat data + shape, bounds-checked indexing
03-hashmap/         String → Tensor* hash map
```

Commit discipline: **a commit = a gate passed.** No binaries, no build
artifacts — only source that compiled clean and ran clean.

## Building

Everything is built with warnings and sanitizers from day one:

```bash
cc -std=c11 -g -O1 -fsanitize=address,undefined -Wall -Wextra <file>.c -o <prog>
```

ASan/UBSan clean — no leaks, no double-frees, no out-of-bounds reads — is the
entry ticket for every commit in this repo.

---

*"A project is not finished when it works. It is finished when a stranger can
clone it, run one command, get your number, and see the test that would fail
if you were wrong."*
