#!/bin/bash
# Usage: ./test_parsing.sh   (khassek tkoun f nafs folder dyal ./push_swap)

PS=./push_swap
PASS=0; FAIL=0
G="\033[32m"; R="\033[31m"; N="\033[0m"

# ---- INVALID: khass ykon "Error" f stderr, stdout khawi ----
check_error() {
    local desc="$1"; shift
    out=$(timeout 2 $PS "$@" 2>/tmp/ps_err); code=$?
    err=$(cat /tmp/ps_err)
    if [ "$err" = "Error" ] && [ -z "$out" ] && [ $code -ne 124 ] && [ $code -lt 128 ]; then
        echo -e "${G}[OK]${N}   $desc"; PASS=$((PASS+1))
    else
        echo -e "${R}[FAIL]${N} $desc  -> stderr='$err' stdout='${out:0:20}' code=$code"
        FAIL=$((FAIL+1))
    fi
}

# ---- VALID: ma-khassch ykon "Error", ma-khassch ykon crash/timeout ----
check_ok() {
    local desc="$1"; shift
    out=$(timeout 2 $PS "$@" 2>/tmp/ps_err); code=$?
    err=$(cat /tmp/ps_err)
    if [ -z "$err" ] && [ $code -ne 124 ] && [ $code -lt 128 ]; then
        echo -e "${G}[OK]${N}   $desc"; PASS=$((PASS+1))
    else
        echo -e "${R}[FAIL]${N} $desc  -> stderr='$err' code=$code"
        FAIL=$((FAIL+1))
    fi
}

echo "=== VALID INPUTS ==="
check_ok "no arguments (no output, no error)"
check_ok "one number"                 5
check_ok "simple list"                3 2 1
check_ok "negative numbers"           -1 -5 -3
check_ok "plus sign"                  +1 +2 +3
check_ok "zero"                       0
check_ok "mix + - 0"                  -2 0 +2
check_ok "INT_MAX"                    2147483647
check_ok "INT_MIN"                    -2147483648
check_ok "INT_MIN and INT_MAX"        -2147483648 2147483647 0
check_ok "one string with spaces"     "3 2 1"
check_ok "string + separate args"     "3 2" 1 "5 4"
check_ok "extra spaces in string"     "  3    2   1  "
check_ok "leading zeros"              007 08 -009
check_ok "already sorted"             1 2 3 4 5
check_ok "tabs inside string"         "$(printf '3\t2\t1')"

echo
echo "=== INVALID: not a number ==="
check_error "letter"                  a
check_error "letters + numbers"       1 2 abc
check_error "number then letter"      1a
check_error "letter then number"      a1
check_error "float"                   1.5
check_error "comma"                   1,5
check_error "hex"                     0x10
check_error "exponent"                1e3
check_error "symbol"                  '@'
check_error "quote char"              "'1'"

echo
echo "=== INVALID: signs ==="
check_error "only +"                  +
check_error "only -"                  -
check_error "double minus"            --1
check_error "double plus"             ++1
check_error "plus minus"              +-1
check_error "minus plus"              -+1
check_error "sign at the end"         1-
check_error "sign in the middle"      1-2
check_error "sign alone in list"      1 - 2
check_error "sign in string"          "1 + 2"

echo
echo "=== INVALID: duplicates ==="
check_error "same numbers"            1 1
check_error "duplicate far apart"     1 2 3 4 1
check_error "duplicate with +"        1 +1
check_error "duplicate leading zero"  1 01
check_error "0 and -0"                0 -0
check_error "0 and +0"                0 +0
check_error "duplicate in string"     "1 2 3 2"
check_error "duplicate across args"   "1 2" 3 "2"
check_error "dup negative"            -5 3 -5

echo
echo "=== INVALID: overflow ==="
check_error "INT_MAX + 1"             2147483648
check_error "INT_MIN - 1"             -2147483649
check_error "huge number"             99999999999999999999
check_error "huge negative"           -99999999999999999999
check_error "long with zeros"         0000000000000000000000000002147483648
check_error "LONG_MAX"                9223372036854775807
check_error "LONG_MAX + 1"            9223372036854775808
check_error "overflow in list"        1 2 3 2147483648
check_error "overflow in string"      "1 2 4294967297"

echo
echo "=== INVALID: empty / spaces ==="
check_error "empty string"            ""
check_error "only space"              " "
check_error "only spaces"             "     "
check_error "empty arg in list"       1 "" 2
check_error "empty at start"          "" 1 2
check_error "empty at end"            1 2 ""
check_error "only tab"                "$(printf '\t')"

echo
echo "=== INVALID: one error among valid ==="
check_error "error at the end"        1 2 3 4 x
check_error "error at the start"      x 1 2 3 4
check_error "error in string"         "1 2 x 4"

echo
echo "================================="
echo -e "PASS: ${G}$PASS${N}   FAIL: ${R}$FAIL${N}"
