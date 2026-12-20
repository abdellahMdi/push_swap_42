#!/usr/bin/env bash

# ============================================================================
# 42 push_swap CHECKER Comprehensive Tester
# Usage: ./test_checker.sh [./checker] [--valgrind]
# ============================================================================

CHECKER="./checker"
PUSH_SWAP="./push_swap"
USE_VALGRIND=0

for arg in "$@"; do
    if [[ "$arg" == "--valgrind" || "$arg" == "-v" ]]; then
        USE_VALGRIND=1
    else
        CHECKER="$arg"
    fi
done

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
CYAN='\033[0;36m'
NC='\033[0m'

PASS=0
FAIL=0
VALGRIND_FAIL=0

if [[ ! -x "$CHECKER" ]]; then
    echo -e "${RED}Error: '$CHECKER' not found or not executable.${NC}"
    echo "Usage: $0 [path_to_checker] [--valgrind]"
    exit 1
fi

HAS_TIMEOUT=0
command -v timeout >/dev/null 2>&1 && HAS_TIMEOUT=1

if [[ $USE_VALGRIND -eq 1 ]] && ! command -v valgrind >/dev/null 2>&1; then
    echo -e "${YELLOW}Warning: valgrind not installed. Running without --valgrind.${NC}"
    USE_VALGRIND=0
fi

# Temp files cleaned up on exit
TMP_OUT=$(mktemp)
TMP_ERR=$(mktemp)
TMP_VAL=$(mktemp)
trap 'rm -f "$TMP_OUT" "$TMP_ERR" "$TMP_VAL"' EXIT

run_cmd() {
    if [[ $HAS_TIMEOUT -eq 1 ]]; then
        timeout 2s "$@"
    else
        "$@"
    fi
}

# run_test "Test Name" "EXPECTED" "STDIN_OPS" [checker args...]
# EXPECTED: "OK" | "KO" | "Error" | "EMPTY"
run_test() {
    local name="$1"
    local expected="$2"
    local ops="$3"
    shift 3

    printf "%b" "$ops" | run_cmd "$CHECKER" "$@" >"$TMP_OUT" 2>"$TMP_ERR"
    local rc=$?

    local out err
    out=$(cat "$TMP_OUT")
    err=$(cat "$TMP_ERR")

    local status="PASS"
    local reason=""

    if [[ $rc -eq 124 ]]; then
        status="FAIL"
        reason="TIMEOUT (hung waiting for input or infinite loop)"
    elif [[ $rc -ge 128 ]]; then
        status="FAIL"
        reason="CRASHED (signal $((rc - 128)))"
    else
        case "$expected" in
            "OK"|"KO")
                if [[ "$out" != "$expected" || -n "$err" ]]; then
                    status="FAIL"
                    reason="expected stdout='$expected' stderr='', got stdout='$out' stderr='$err'"
                fi
                ;;
            "Error")
                if [[ "$err" != "Error" || -n "$out" ]]; then
                    status="FAIL"
                    reason="expected stdout='' stderr='Error', got stdout='$out' stderr='$err'"
                fi
                ;;
            "EMPTY")
                if [[ -n "$out" || -n "$err" ]]; then
                    status="FAIL"
                    reason="expected no output, got stdout='$out' stderr='$err'"
                fi
                ;;
        esac
    fi

    if [[ "$status" == "PASS" ]]; then
        ((PASS++))
        printf "  ${GREEN}[OK]${NC}   %s\n" "$name"
    else
        ((FAIL++))
        printf "  ${RED}[FAIL]${NC} %s\n         ${YELLOW}-> %s${NC}\n" "$name" "$reason"
    fi
}

run_valgrind_test() {
    local name="$1"
    local ops="$2"
    shift 2

    printf "%b" "$ops" | valgrind \
        --leak-check=full \
        --show-leak-kinds=all \
        --track-fds=yes \
        --error-exitcode=42 \
        --log-file="$TMP_VAL" \
        "$CHECKER" "$@" >/dev/null 2>&1
    local rc=$?

    if [[ $rc -eq 42 ]]; then
        ((VALGRIND_FAIL++))
        printf "  ${RED}[LEAK]${NC} %s\n" "$name"
        grep -E "definitely lost|indirectly lost|possibly lost|still reachable|Invalid read|Invalid write|Open file descriptor" "$TMP_VAL" | sed 's/^/         /'
    else
        printf "  ${GREEN}[MEM]${NC}  %s\n" "$name"
    fi
}

section() {
    echo -e "\n${CYAN}=== $1 ===${NC}"
}

# ============================================================================
section "1. NO ARGUMENTS"
# ============================================================================
run_test "No args (empty stdin)"            "EMPTY" ""
run_test "No args (non-empty stdin)"        "EMPTY" "sa\n"

# ============================================================================
section "2. ARGUMENT PARSING ERRORS (stderr = Error)"
# ============================================================================
run_test "Empty string arg"                 "Error" "" ""
run_test "Whitespace-only string"           "Error" "" "   "
run_test "Tab-only string"                  "Error" "" $'\t\t'
run_test "Non-numeric single arg"           "Error" "" "abc"
run_test "Non-numeric mixed in list"        "Error" "" 1 2 a 3
run_test "Non-numeric in quoted string"     "Error" "" "1 2 a 3"
run_test "Trailing letter on number"        "Error" "" 1 2a 3
run_test "Leading letter on number"         "Error" "" 1 a2 3
run_test "Just a minus sign"                "Error" "" "-"
run_test "Just a plus sign"                 "Error" "" "+"
run_test "Double minus"                     "Error" "" "--1"
run_test "Double plus"                      "Error" "" "++1"
run_test "Plus-minus"                       "Error" "" "+-1"
run_test "Minus-plus"                       "Error" "" "-+1"
run_test "Floating point"                   "Error" "" "1.5"
run_test "Empty string between valid args"  "Error" "" "1 2" "" "3"
run_test "Duplicate simple"                 "Error" "" 1 2 1
run_test "Duplicate adjacent"               "Error" "" 0 0
run_test "Duplicate across quoted/unquoted" "Error" "" "1 2" "2 3"
run_test "Duplicate +0 and -0"              "Error" "" "+0" "-0"
run_test "Duplicate +1 and 1"               "Error" "" "+1" "1"
run_test "Duplicate leading zeros (01 & 1)" "Error" "" "01" "1"
run_test "Overflow INT_MAX + 1"             "Error" "" 2147483648
run_test "Underflow INT_MIN - 1"            "Error" "" -2147483649
run_test "Huge positive overflow"           "Error" "" 99999999999999999999999
run_test "Huge negative underflow"          "Error" "" -99999999999999999999999
run_test "Overflow in quoted string"        "Error" "" "1 2147483648 3"
run_test "Invalid arg + valid ops on stdin" "Error" "sa\n" 1 2 a

# ============================================================================
section "3. INSTRUCTION PARSING ERRORS (stderr = Error)"
# ============================================================================
run_test "Unknown instruction"              "Error" "foo\n" 2 1
run_test "Uppercase instruction (SA)"       "Error" "SA\n" 2 1
run_test "Trailing space (sa )"             "Error" "sa \n" 2 1
run_test "Leading space ( sa)"              "Error" " sa\n" 2 1
run_test "Trailing tab (ra\\t)"             "Error" "ra\t\n" 2 1
run_test "Empty line in instructions"       "Error" "\n" 1 2
run_test "Blank line between valid ops"     "Error" "sa\n\nra\n" 3 2 1
run_test "Extra char (saa)"                 "Error" "saa\n" 2 1
run_test "Extra char (rrrra)"               "Error" "rrrra\n" 2 1
run_test "Two ops on one line (sa sb)"      "Error" "sa sb\n" 2 1
run_test "CRLF line ending (sa\\r\\n)"      "Error" "sa\r\n" 2 1
run_test "Missing trailing newline (sa)"    "Error" "sa" 2 1
run_test "Valid ops then invalid op"        "Error" "sa\npb\nxyz\n" 3 2 1
run_test "Already sorted + invalid op"      "Error" "bad\n" 1 2 3

# ============================================================================
section "4. VALID EDGE-CASE ARGUMENTS"
# ============================================================================
run_test "Single element (0)"               "OK" "" 0
run_test "Single element (INT_MIN)"         "OK" "" -2147483648
run_test "Single element (INT_MAX)"         "OK" "" 2147483647
run_test "INT_MIN and INT_MAX sorted"       "OK" "" -2147483648 0 2147483647
run_test "INT_MAX and INT_MIN swapped"      "OK" "sa\n" 2147483647 -2147483648
run_test "Explicit plus signs"              "OK" "" "+1" "+2" "+3"
run_test "Negative zero (-0)"               "OK" "" -1 "-0" 1
run_test "Leading zeros"                    "OK" "" "0001" "0002" "0003"
run_test "Single quoted string"             "OK" "sa\n" "2 1 3"
run_test "Extra spaces in quoted string"    "OK" "sa\n" "   2    1   3   "
run_test "Mixed quoted and unquoted args"   "OK" "sa\n" "2 1" 3 "4 5"

# ============================================================================
section "5. EVERY OPERATION & STACK EDGE CASES"
# ============================================================================
run_test "Already sorted, empty stdin"      "OK" "" 1 2 3 4 5
run_test "Unsorted, empty stdin"            "KO" "" 1 3 2 4 5
run_test "sa basic"                         "OK" "sa\n" 2 1 3
run_test "ra basic"                         "OK" "ra\n" 3 1 2
run_test "rra basic"                        "OK" "rra\n" 2 3 1
run_test "ra on 2 elements"                 "OK" "ra\n" 2 1
run_test "rra on 2 elements"                "OK" "rra\n" 2 1
run_test "pb + sb + pa"                     "OK" "pb\npb\nsb\npa\npa\n" 2 1 3
run_test "ss (simultaneous swap)"           "OK" "pb\npb\nss\npa\npa\n" 2 1 4 3
run_test "rb (rotate B)"                    "OK" "pb\npb\npb\nrb\npa\npa\npa\n" 2 3 1 4
run_test "rrb (reverse rotate B)"           "OK" "pb\npb\npb\nrrb\npa\npa\npa\n" 3 1 2 4
run_test "rr (simultaneous rotate)"         "OK" "pb\npb\npb\nrr\npa\npa\npa\n" 2 3 1 6 4 5
run_test "rrr (simultaneous rev-rotate)"    "OK" "pb\npb\npb\nrrr\npa\npa\npa\n" 3 1 2 5 6 4
run_test "No-ops on empty/1-elem stack B"   "OK" "pa\nsb\nrb\nrrb\npb\nsb\nrb\nrrb\npa\n" 1 2 3
run_test "No-ops on empty/1-elem stack A"   "OK" "sa\nsb\nss\nra\nrb\nrr\nrra\nrrb\nrrr\npb\npb\nsa\nra\nrra\npa\npa\n" 1
run_test "Stack A sorted, Stack B NOT empty" "KO" "pb\n" 2 1 3
run_test "Stack A empty, Stack B has 1 elem" "KO" "pb\n" 1
run_test "Full push to B, never pushed back" "KO" "pb\npb\npb\n" 1 2 3
run_test "Sorted then broken by sa"         "KO" "sa\n" 1 2 3

# ============================================================================
section "6. INTEGRATION WITH ./push_swap (IF PRESENT)"
# ============================================================================
if [[ -x "$PUSH_SWAP" ]]; then
    for size in 2 3 5 100 500; do
        ARG=$(shuf -i 1-10000 -n "$size" | tr '\n' ' ')
        OPS=$("$PUSH_SWAP" $ARG)
        # Ensure trailing newline if OPS is non-empty
        [[ -n "$OPS" ]] && OPS="${OPS}"$'\n'
        run_test "push_swap -> checker (N=$size)" "OK" "$OPS" $ARG
    done
else
    echo -e "  ${YELLOW}[SKIP]${NC} '$PUSH_SWAP' not found/executable."
fi

# ============================================================================
section "7. VALGRIND MEMORY & FD CHECKS"
# ============================================================================
if [[ $USE_VALGRIND -eq 1 ]]; then
    run_valgrind_test "No args"                      ""
    run_valgrind_test "Valid OK"                     "pb\npb\nss\npa\npa\n" 2 1 4 3
    run_valgrind_test "Valid KO (non-empty B)"       "pb\n" 2 1 3
    run_valgrind_test "Arg error (duplicate)"        "" 1 2 1
    run_valgrind_test "Arg error (overflow)"         "" 1 2147483648 3
    run_valgrind_test "Arg error (quoted bad)"       "" "1 2 bad 3"
    run_valgrind_test "Stdin error (invalid op)"     "sa\ninvalid\nra\n" 3 2 1
    run_valgrind_test "No-ops on empty stacks"       "pb\npb\npa\npa\n" 1
else
    echo -e "  ${YELLOW}[SKIP]${NC} Run with --valgrind to check memory/FD leaks."
fi

# ============================================================================
echo -e "\n${BLUE}============================================${NC}"
printf "Results: ${GREEN}%d passed${NC}, ${RED}%d failed${NC}" "$PASS" "$FAIL"
if [[ $USE_VALGRIND -eq 1 ]]; then
    printf ", ${RED}%d valgrind issues${NC}" "$VALGRIND_FAIL"
fi
echo -e "\n${BLUE}============================================${NC}"

[[ $FAIL -eq 0 && $VALGRIND_FAIL -eq 0 ]]