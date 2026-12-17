#!/bin/bash
# Usage: ./test_expect.sh          (kolchi)
#        ./test_expect.sh -f       (ghir l-tests li FAILED)

PS=./push_swap
ONLY_FAIL=0; [ "$1" = "-f" ] && ONLY_FAIL=1
PASS=0; FAIL=0
G="\033[32m"; R="\033[31m"; Y="\033[33m"; B="\033[1m"; N="\033[0m"

show_args() { for a in "$@"; do printf '[%q] ' "$a"; done; }

run() {
    local kind="$1" desc="$2"; shift 2
    out=$(timeout 2 $PS "$@" 2>/tmp/ps_err); code=$?
    err=$(cat /tmp/ps_err)
    local nlines=0; [ -n "$out" ] && nlines=$(printf '%s\n' "$out" | wc -l)
    local ok=1 expected=""

    if [ "$kind" = "error" ]; then
        expected="stdout: (empty)  |  stderr: Error  |  exit code: non-zero, no crash"
        [ "$err" = "Error" ] && [ -z "$out" ] && [ $code -ne 0 ] \
            && [ $code -ne 124 ] && [ $code -lt 128 ] || ok=0
    else
        expected="stdout: instructions or (empty)  |  stderr: (empty)  |  exit code: 0"
        [ -z "$err" ] && [ $code -eq 0 ] && [[ "$out" != *Error* ]] || ok=0
    fi

    if [ $ok -eq 1 ]; then PASS=$((PASS+1)); else FAIL=$((FAIL+1)); fi
    if [ $ok -eq 1 ] && [ $ONLY_FAIL -eq 1 ]; then return; fi

    if [ $ok -eq 1 ]; then echo -e "${G}[OK]${N}   ${B}$desc${N}"
    else echo -e "${R}[FAIL]${N} ${B}$desc${N}"; fi
    echo "   Input    : $(show_args "$@")"
    echo "   Expected : $expected"
    echo -n "   Got      : stdout: "
    if [ -z "$out" ]; then echo -n "(empty)"; else echo -n "$nlines line(s), first: $(printf '%s' "$out" | head -n 3 | tr '\n' ' ')"; fi
    echo -n "  |  stderr: "; [ -z "$err" ] && echo -n "(empty)" || echo -n "$err"
    echo -n "  |  exit code: $code"
    [ $code -eq 124 ] && echo -n "  ${Y}(TIMEOUT / infinite loop)${N}"
    [ $code -ge 128 ] && [ $code -ne 124 ] && echo -n "  (CRASH / signal)"
    echo; echo
}

ok()  { run ok "$@"; }
err() { run error "$@"; }

echo -e "${B}=== VALID ===${N}"
ok "no arguments"
ok "one number"              5
ok "simple list"             3 2 1
ok "negatives"               -1 -5 -3
ok "plus sign"               +1 +2 +3
ok "zero"                    0
ok "mix + - 0"               -2 0 +2
ok "INT_MAX"                 2147483647
ok "INT_MIN"                 -2147483648
ok "INT_MIN 0 INT_MAX"       -2147483648 2147483647 0
ok "one string"              "3 2 1"
ok "string + args"           "3 2" 1 "5 4"
ok "extra spaces"            "  3    2   1  "
ok "leading zeros"           007 08 -009
ok "already sorted"          1 2 3 4 5

echo -e "${B}=== VALID: WHITESPACE ===${N}"
ok "tab"                     $'3\t2\t1'
ok "newline"                 $'3\n2\n1'
ok "vtab"                    $'3\v2\v1'
ok "formfeed"                $'3\f2\f1'
ok "carriage return"         $'3\r2\r1'
ok "all mixed"               $'3 \t\n\v\f\r2 \t\n\v\f\r1'
ok "leading + trailing ws"   $'\t\n 3\f2\r1 \v\n'
ok "ws in several args"      $'3\t2' 1 $'5\n4'

echo -e "${B}=== ERROR: not a number ===${N}"
err "letter"                 a
err "1 2 abc"                1 2 abc
err "1a"                     1a
err "a1"                     a1
err "float"                  1.5
err "comma"                  1,5
err "hex"                    0x10
err "exponent"               1e3
err "symbol"                 '@'
err "quotes"                 "'1'"

echo -e "${B}=== ERROR: signs ===${N}"
err "only +"                 +
err "only -"                 -
err "--1"                    --1
err "++1"                    ++1
err "+-1"                    +-1
err "-+1"                    -+1
err "1-"                     1-
err "1-2"                    1-2
err "1 - 2"                  1 - 2
err "\"1 + 2\""              "1 + 2"
err "sign tab digit"         $'-\t1'
err "digit tab sign"         $'1\t-'

echo -e "${B}=== ERROR: duplicates ===${N}"
err "1 1"                    1 1
err "far apart"              1 2 3 4 1
err "1 +1"                   1 +1
err "1 01"                   1 01
err "0 -0"                   0 -0
err "0 +0"                   0 +0
err "dup in string"          "1 2 3 2"
err "dup across args"        "1 2" 3 "2"
err "dup negative"           -5 3 -5
err "dup via tab"            $'1\t1'
err "dup via newline"        $'1\n2\n1'

echo -e "${B}=== ERROR: overflow ===${N}"
err "INT_MAX + 1"            2147483648
err "INT_MIN - 1"            -2147483649
err "huge"                   99999999999999999999
err "huge negative"          -99999999999999999999
err "zeros then overflow"    0000000000000000000000000002147483648
err "LONG_MAX"               9223372036854775807
err "LONG_MAX + 1"           9223372036854775808
err "overflow in list"       1 2 3 2147483648
err "overflow in string"     "1 2 4294967297"
err "overflow after \\n"     $'1\n2147483648'

echo -e "${B}=== ERROR: empty / only whitespace ===${N}"
err "empty string"           ""
err "one space"              " "
err "many spaces"            "     "
err "empty in middle"        1 "" 2
err "empty at start"         "" 1 2
err "empty at end"           1 2 ""
err "only tab"               $'\t'
err "only newline"           $'\n'
err "only vtab"              $'\v'
err "only formfeed"          $'\f'
err "only cr"                $'\r'
err "all ws mixed"           $' \t\n\v\f\r'
err "valid then only-ws"     1 2 $'\n'

TOTAL=$((PASS+FAIL))
echo "================================="
echo -e "TOTAL: ${B}$TOTAL${N}   PASS: ${G}$PASS${N}   FAIL: ${R}$FAIL${N}"
if [ $FAIL -eq 0 ]; then
    echo -e "${G}${B}ALL TESTS PASSED${N}"
else
    echo -e "${R}${B}$FAIL test(s) failed${N}  (relance b ./test_expect.sh -f bach tchouf ghir homa)"
fi
