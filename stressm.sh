#!/bin/bash
# ╔══════════════════════════════════════════════════════════════════╗
# ║   STRESS TESTER — Multiple Answers Mode                        ║
# ║   Usage:  bash stressm.sh <max_tests>                         ║
# ║   Example: bash stressm.sh 1e5                                ║
# ║                                                                ║
# ║   Validates sol.cpp using checker.sh (for problems where       ║
# ║   multiple correct outputs are possible).                      ║
# ║   Parallel execution across all CPU cores.                     ║
# ║   On failure → writes to failed.diff                           ║
# ╚══════════════════════════════════════════════════════════════════╝

# ─── Parse arguments ──────────────────────────────────────────────
MAX_RAW=${1:-1000}
MAX=$(echo "$MAX_RAW" | awk '{printf "%d", $1+0}')
TLE=${2:-5}

if [ "$MAX" -le 0 ] 2>/dev/null; then
    echo "Usage: bash stressm.sh <max_tests> [tle_seconds]"
    echo "  e.g: bash stressm.sh 1e5"
    exit 1
fi

# ─── Colors ───────────────────────────────────────────────────────
RED='\033[0;31m'; GREEN='\033[0;32m'; YELLOW='\033[1;33m'
CYAN='\033[0;36m'; BOLD='\033[1m'; DIM='\033[2m'; RESET='\033[0m'

# ─── Banner ──────────────────────────────────────────────────────
echo ""
echo -e "${CYAN}${BOLD}╔═══════════════════════════════════════════════╗${RESET}"
echo -e "${CYAN}${BOLD}║    ⚡ STRESS TESTER — Custom Checker Mode    ║${RESET}"
echo -e "${CYAN}${BOLD}╚═══════════════════════════════════════════════╝${RESET}"
echo -e "${DIM}  Tests: ${MAX}  |  TLE: ${TLE}s${RESET}"
echo ""

# ─── File checks ─────────────────────────────────────────────────
for f in sol.cpp brute.cpp gen.cpp checker.sh; do
    if [ ! -f "$f" ]; then
        echo -e "${RED}✗ Missing: ${f}${RESET}"
        [ "$f" = "checker.sh" ] && echo -e "${DIM}  checker.sh is required for multi-answer mode.${RESET}"
        exit 1
    fi
done
chmod +x checker.sh

# ─── Compile all three in parallel ───────────────────────────────
echo -e "${YELLOW}▸ Compiling...${RESET}"
g++ -O2 -std=c++17 -o sol_bin sol.cpp 2>_cerr_sol.txt &
PID_CS=$!
g++ -O2 -std=c++17 -o brute_bin brute.cpp 2>_cerr_brute.txt &
PID_CB=$!
g++ -O2 -std=c++17 -o gen_bin gen.cpp 2>_cerr_gen.txt &
PID_CG=$!

CFAIL=false
wait $PID_CS || { echo -e "${RED}✗ sol.cpp compilation failed:${RESET}"; cat _cerr_sol.txt; CFAIL=true; }
wait $PID_CB || { echo -e "${RED}✗ brute.cpp compilation failed:${RESET}"; cat _cerr_brute.txt; CFAIL=true; }
wait $PID_CG || { echo -e "${RED}✗ gen.cpp compilation failed:${RESET}"; cat _cerr_gen.txt; CFAIL=true; }
rm -f _cerr_sol.txt _cerr_brute.txt _cerr_gen.txt
if $CFAIL; then rm -f sol_bin brute_bin gen_bin; exit 1; fi
echo -e "${GREEN}✓ All compiled${RESET}"

# ─── Setup ────────────────────────────────────────────────────────
TMPDIR=$(mktemp -d 2>/dev/null || mktemp -d -t 'stress')
STOP_FLAG="$TMPDIR/STOP"
DIFF_FILE="failed.diff"
CHECKER_PATH="$(pwd)/checker.sh"
rm -f "$DIFF_FILE"

# Detect cores
NCORES=$(nproc 2>/dev/null || echo "${NUMBER_OF_PROCESSORS:-4}")
[ "$NCORES" -gt "$MAX" ] && NCORES=$MAX
CHUNK=$(( (MAX + NCORES - 1) / NCORES ))

echo -e "${DIM}  Cores: ${NCORES}  |  Chunk: ~${CHUNK} tests/core${RESET}"
echo ""

# Check for timeout command
HAS_TIMEOUT=false
command -v timeout &>/dev/null && HAS_TIMEOUT=true

run_timed() {
    if $HAS_TIMEOUT; then
        timeout "$TLE" "$@"
    else
        "$@"
    fi
}

# ─── Mutex for writing to diff file ──────────────────────────────
lock()   { while ! mkdir "$TMPDIR/lock" 2>/dev/null; do sleep 0.01; done; }
unlock() { rmdir "$TMPDIR/lock" 2>/dev/null; }

# ─── Worker function ─────────────────────────────────────────────
worker() {
    local id=$1 start=$2 end=$3
    local wdir="$TMPDIR/w$id"
    mkdir -p "$wdir"
    local done_count=0

    for ((i = start; i <= end; i++)); do
        [ -f "$STOP_FLAG" ] && break

        # Generate input
        ./gen_bin "$i" > "$wdir/in.txt" 2>"$wdir/gen_err.txt"
        if [ $? -ne 0 ]; then
            touch "$STOP_FLAG"
            lock
            {
                echo "══════════════════════════════════════════════════"
                echo "  💥 GENERATOR CRASH — Test #${i} (seed: ${i})"
                echo "══════════════════════════════════════════════════"
                echo ""
                echo "--- STDERR ---"
                cat "$wdir/gen_err.txt"
                echo ""
            } >> "$DIFF_FILE"
            unlock
            break
        fi

        # Run sol and brute IN PARALLEL
        run_timed ./sol_bin < "$wdir/in.txt" > "$wdir/sol.txt" 2>"$wdir/sol_err.txt" &
        local pid_s=$!
        run_timed ./brute_bin < "$wdir/in.txt" > "$wdir/brute.txt" 2>"$wdir/brute_err.txt" &
        local pid_b=$!

        wait $pid_s; local s_exit=$?
        wait $pid_b; local b_exit=$?

        # ── Check sol.cpp errors ──
        if [ $s_exit -eq 124 ]; then
            touch "$STOP_FLAG"
            lock
            {
                echo "══════════════════════════════════════════════════"
                echo "  ⏰ TLE in sol.cpp — Test #${i} (seed: ${i})"
                echo "══════════════════════════════════════════════════"
                echo ""
                echo "--- INPUT ---"
                cat "$wdir/in.txt"
                echo ""
                echo "--- EXPECTED (brute.cpp) ---"
                cat "$wdir/brute.txt"
                echo ""
            } >> "$DIFF_FILE"
            unlock
            break
        fi

        if [ $s_exit -ne 0 ]; then
            touch "$STOP_FLAG"
            lock
            {
                echo "══════════════════════════════════════════════════"
                echo "  💥 RUNTIME ERROR in sol.cpp — Test #${i} (seed: ${i})"
                echo "══════════════════════════════════════════════════"
                echo ""
                echo "--- INPUT ---"
                cat "$wdir/in.txt"
                echo ""
                echo "--- STDERR ---"
                cat "$wdir/sol_err.txt"
                echo ""
                echo "--- EXPECTED (brute.cpp) ---"
                cat "$wdir/brute.txt"
                echo ""
            } >> "$DIFF_FILE"
            unlock
            break
        fi

        # ── Check brute.cpp errors ──
        if [ $b_exit -ne 0 ]; then
            touch "$STOP_FLAG"
            lock
            {
                echo "══════════════════════════════════════════════════"
                echo "  💥 RUNTIME ERROR in brute.cpp — Test #${i} (seed: ${i})"
                echo "══════════════════════════════════════════════════"
                echo ""
                echo "--- INPUT ---"
                cat "$wdir/in.txt"
                echo ""
                echo "--- STDERR ---"
                cat "$wdir/brute_err.txt"
                echo ""
            } >> "$DIFF_FILE"
            unlock
            break
        fi

        # ── Validate using CUSTOM CHECKER ──
        if ! bash "$CHECKER_PATH" "$wdir/in.txt" "$wdir/sol.txt" "$wdir/brute.txt" > /dev/null 2>&1; then
            touch "$STOP_FLAG"
            lock
            {
                echo "══════════════════════════════════════════════════"
                echo "  ❌ CHECKER REJECTED — Test #${i} (seed: ${i})"
                echo "══════════════════════════════════════════════════"
                echo ""
                echo "--- INPUT ---"
                cat "$wdir/in.txt"
                echo ""
                echo "--- REFERENCE (brute.cpp) ---"
                cat "$wdir/brute.txt"
                echo ""
                echo "--- GOT (sol.cpp) ---"
                cat "$wdir/sol.txt"
                echo ""
            } >> "$DIFF_FILE"
            unlock
            break
        fi

        done_count=$((done_count + 1))
        echo "$done_count" > "$TMPDIR/prog_$id"
    done
}

# ─── Launch parallel workers ─────────────────────────────────────
echo -e "${CYAN}▸ Running ${MAX} tests across ${NCORES} cores...${RESET}"
PIDS=()
for ((c = 0; c < NCORES; c++)); do
    START=$((c * CHUNK + 1))
    END=$(( (c + 1) * CHUNK ))
    [ "$END" -gt "$MAX" ] && END=$MAX
    [ "$START" -gt "$MAX" ] && continue
    worker "$c" "$START" "$END" &
    PIDS+=($!)
done

# ─── Progress monitor ────────────────────────────────────────────
while true; do
    ALL_DONE=true
    for pid in "${PIDS[@]}"; do
        if kill -0 "$pid" 2>/dev/null; then ALL_DONE=false; break; fi
    done

    TOTAL=0
    for f in "$TMPDIR"/prog_*; do
        [ -f "$f" ] && TOTAL=$((TOTAL + $(cat "$f" 2>/dev/null || echo 0)))
    done
    printf "\r${GREEN}  ✓ Progress: %d / %d ${RESET}" "$TOTAL" "$MAX"

    $ALL_DONE && break
    sleep 0.2
done

wait "${PIDS[@]}" 2>/dev/null

# ─── Results ──────────────────────────────────────────────────────
echo ""
echo ""
if [ -f "$DIFF_FILE" ]; then
    echo -e "${RED}${BOLD}══════════════════════════════════════════════════${RESET}"
    echo -e "${RED}${BOLD}  ❌ FAILED — Details saved to: failed.diff${RESET}"
    echo -e "${RED}${BOLD}══════════════════════════════════════════════════${RESET}"
    echo ""
    echo -e "${DIM}  View with: cat failed.diff${RESET}"
else
    echo -e "${GREEN}${BOLD}══════════════════════════════════════════════════${RESET}"
    echo -e "${GREEN}${BOLD}  ✅ ALL ${MAX} TESTS PASSED${RESET}"
    echo -e "${GREEN}${BOLD}══════════════════════════════════════════════════${RESET}"
fi
echo ""

# ─── Cleanup ──────────────────────────────────────────────────────
rm -rf "$TMPDIR" sol_bin brute_bin gen_bin
