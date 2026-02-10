# ⚡ CP Stress Tester

A blazing-fast, parallel stress-testing toolkit for Competitive Programming.

---

## 📁 Project Structure

```
stress-test/
├── sol.cpp          # Your optimized solution
├── brute.cpp        # Brute-force (correct) solution
├── gen.cpp          # Random test case generator (helpers built-in)
├── stress.sh        # Command 1 → Single correct answer (exact diff)
├── stressm.sh       # Command 2 → Multiple valid answers (custom checker)
├── checker.sh       # Validation logic (auto-called by stressm.sh)
├── prompts.txt      # Copy-paste prompts for Claude to generate files
└── README.md        # You're reading this
```

---

## 🚀 Two Commands — That's It

### ① Single correct answer (most problems):
```bash
bash stress.sh 1e5
```

### ② Multiple valid answers (e.g. "print any valid answer"):
```bash
bash stressm.sh 1e5
```

Optional second argument for custom TLE limit (default 5s):
```bash
bash stress.sh 1e5 3       # 100k tests, 3s timeout
```

---

## ⚙️ What Happens Internally

```
┌─────────┐
│ stress.sh│ ← you run this
└────┬─────┘
     │
     ▼
 ┌──────────────────────────────────────────────┐
 │  1. Compiles sol, brute, gen IN PARALLEL     │
 │  2. Detects CPU cores (auto)                 │
 │  3. Splits 1e5 tests into chunks per core    │
 │  4. Each core processes its chunk:           │
 │     ┌─────────────────────────────────────┐  │
 │     │  gen → input                        │  │
 │     │  sol ◄──input──► brute  (parallel)  │  │
 │     │  compare outputs                    │  │
 │     └─────────────────────────────────────┘  │
 │  5. Stop on first failure → failed.diff      │
 └──────────────────────────────────────────────┘
```

**Key features:**
- **Parallel compilation** — all 3 files compile simultaneously
- **Parallel execution** — sol & brute run at the same time per test
- **Parallel distribution** — tests split across all CPU cores
- **Scientific notation** — `1e5` = 100,000 tests
- **Auto-chunking** — no manual batching needed
- **No extra dependencies** — just `g++` and Bash

---

## 🔧 Setup — 3 Files to Edit

### 1. `gen.cpp` — Test Generator

Edit only the `main()` function. All helper functions are pre-built:

| Category | Functions |
|----------|-----------|
| **Primitives** | `randint(lo, hi)` · `randdouble(lo, hi)` · `randlower()` · `randupper()` · `randdigit()` |
| **Arrays** | `randarray(n, lo, hi)` · `randsorted(n, lo, hi)` · `randdistinct(n, lo, hi)` |
| **Strings** | `randstring(n, charset)` · `randbinary(n)` · `randpalindrome(n)` |
| **Permutations** | `randperm(n)` |
| **Trees** | `randtree(n)` · `randweightedtree(n, lo, hi)` |
| **Graphs** | `randgraph(n, m)` · `randconnected(n, m)` · `randdirected(n, m)` · `randdag(n, m)` · `randweightedgraph(n, m, lo, hi)` |
| **Matrices** | `randmatrix(rows, cols, lo, hi)` |
| **Queries** | `randqueries(q, n)` |
| **Print** | `printarray(a)` · `printedges(e)` · `printweightededges(e)` · `printmatrix(m)` |

### 2. `sol.cpp` — Your Optimized Solution

### 3. `brute.cpp` — Naive Correct Solution

Both must read from `stdin` and write to `stdout`.

---

## 📋 Full Example: Maximum Subarray Sum

**`gen.cpp`** — edit `main()`:
```cpp
int n = randint(1, 10);
cout << n << "\n";
printarray(randarray(n, -100, 100));
```

**`brute.cpp`** — O(n²) naive:
```cpp
void solve() {
    int n; cin >> n;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    long long best = LLONG_MIN;
    for (int i = 0; i < n; i++) {
        long long s = 0;
        for (int j = i; j < n; j++) {
            s += a[j];
            best = max(best, s);
        }
    }
    cout << best << "\n";
}
```

**`sol.cpp`** — O(n) Kadane's:
```cpp
void solve() {
    int n; cin >> n;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    long long best = LLONG_MIN, cur = 0;
    for (int x : a) {
        cur = max(cur + x, (long long)x);
        best = max(best, cur);
    }
    cout << best << "\n";
}
```

**Run it:**
```bash
bash stress.sh 1e4
```

---

## ❌ On Failure: `failed.diff`

When a mismatch, TLE, or runtime error is detected, the script stops and creates `failed.diff`:

```
══════════════════════════════════════════════════
  ❌ MISMATCH — Test #42 (seed: 42)
══════════════════════════════════════════════════

--- INPUT ---
5
1 3 -2 5 -4

--- EXPECTED (brute.cpp) ---
7

--- GOT (sol.cpp) ---
9
```

Other failure types:
- **⏰ TLE** — sol.cpp exceeded the time limit
- **💥 RUNTIME ERROR** — sol.cpp or brute.cpp crashed (stderr included)
- **💥 GENERATOR CRASH** — gen.cpp crashed

---

## ⚙️ Custom Checker (for `stressm.sh` only)

Edit `checker.sh` with your validation logic. It's called automatically — never run it manually.

**Arguments passed by `stressm.sh`:**
| Arg | Contents |
|-----|----------|
| `$1` | Input file |
| `$2` | sol.cpp output |
| `$3` | brute.cpp output |

**Exit `0`** = accepted, **Exit `1`** = wrong answer.

Example — accept if sol's answer ≤ brute's answer:
```bash
SOL_VAL=$(cat "$2")
BRUTE_VAL=$(cat "$3")
[ "$SOL_VAL" -le "$BRUTE_VAL" ] && exit 0 || exit 1
```

---

## 🤖 Auto-Generate Files with Claude

Open `prompts.txt` — it has 4 ready-made prompts. Just:
1. Copy a prompt
2. Replace `[PROBLEM STATEMENT]` with your problem
3. Paste into Claude
4. Drop the generated code into your files
5. Run `bash stress.sh 1e5`

---

## 💡 Tips

| Tip | Why |
|-----|-----|
| Keep `gen.cpp` inputs **small** (n ≤ 10–15) | Brute force must finish instantly |
| Use `1e4` to `1e5` tests | Catches most bugs without being slow |
| **Copy this folder** for each new problem | Everything is self-contained and reusable |
| Run in **Git Bash** or **WSL** on Windows | Scripts use Bash features not available in cmd |

---

## 🖥️ Requirements

- `g++` with C++17 support
- Bash shell (Git Bash or WSL on Windows, native on Linux/macOS)
- No other dependencies needed
