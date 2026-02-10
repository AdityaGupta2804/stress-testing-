#!/bin/bash
# ╔══════════════════════════════════════════════════════════════╗
# ║          CUSTOM CHECKER (checker.sh)                        ║
# ╠══════════════════════════════════════════════════════════════╣
# ║  Used AUTOMATICALLY by stressm.sh — you never run this     ║
# ║  manually. Just edit the validation logic below.            ║
# ║                                                             ║
# ║  Arguments (provided by stressm.sh):                        ║
# ║    $1 = input file                                          ║
# ║    $2 = sol.cpp output                                      ║
# ║    $3 = brute.cpp output                                    ║
# ║                                                             ║
# ║  Exit code:                                                 ║
# ║    0 = ACCEPTED                                             ║
# ║    1 = WRONG ANSWER                                         ║
# ╚══════════════════════════════════════════════════════════════╝

INPUT="$1"
SOL_OUT="$2"
BRUTE_OUT="$3"

# ─── EDIT YOUR VALIDATION LOGIC BELOW ────────────────────────
#
# Example 1: Accept if sol output matches brute output (default)
diff -q "$SOL_OUT" "$BRUTE_OUT" > /dev/null 2>&1
exit $?
#
# Example 2: Accept if sol output is a valid permutation
#   Read input, extract n, check sol output is a valid perm of 1..n
#
# Example 3: Accept if sol output value <= brute output value
#   SOL_VAL=$(cat "$SOL_OUT")
#   BRUTE_VAL=$(cat "$BRUTE_OUT")
#   [ "$SOL_VAL" -le "$BRUTE_VAL" ] && exit 0 || exit 1
