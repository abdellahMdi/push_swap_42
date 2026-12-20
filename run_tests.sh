#!/bin/bash
BIN=${BIN:-./test_read}; pass=0; fail=0
good() { # must be accepted, echoed back unchanged (forward AND via prev), no stderr
  $BIN < "$2" > out.txt 2> err.txt; st=$?
  if [ $st -eq 0 ] && [ ! -s err.txt ] && cmp -s "$2" out.txt \
     && $BIN -r < "$2" 2>/dev/null | tac | cmp -s - "$2"; then ((pass++))
  else ((fail++)); echo "FAIL (should be accepted): $1 (exit $st)"; fi; }
bad() {  # exit 1, stdout empty, stderr exactly "Error"
  $BIN < "$2" > out.txt 2> err.txt; st=$?
  if [ $st -eq 1 ] && [ ! -s out.txt ] && [ "$(cat err.txt)" = "Error" ]; then ((pass++))
  else ((fail++)); echo "FAIL (should be Error): $1 (exit $st)"; fi; }
G() { printf "$2" > in.txt; good "$1" in.txt; }
B() { printf "$2" > in.txt; bad  "$1" in.txt; }

ALL="sa sb ss pa pb ra rb rr rra rrb rrr"; tok=($ALL)

# ---------- valid input (catches op_addback, c3 mapping, prev links) ----------
G "empty input" ""
G "1 op"  "sa\n";  G "2 ops" "sa\nsa\n";  G "3 ops" "sa\nra\nrb\n"
G "pa pb mix" "pa\npb\npa\n"
for op in $ALL; do G "single $op" "$op\n"; G "$op x3" "$op\n$op\n$op\n"; done
printf '%s\n' $ALL > in.txt;        good "all 11 in a row" in.txt
printf '%s\n' $ALL | tac > in.txt;  good "all 11 reversed" in.txt
G "rr rra rrr rrb neighbours" "rr\nrra\nrrr\nrrb\nrr\nrrr\n"
for n in 5 50 500 5000; do
  for i in $(seq $n); do echo ${tok[RANDOM % 11]}; done > in.txt
  good "random valid x$n" in.txt
done
yes ra | head -n 20000 > in.txt; good "20000 x ra" in.txt

# ---------- invalid lines ----------
B "unknown"            "xx\n"
B "blank line"         "\n"
B "blank then valid"   "\nsa\n"
B "valid then blank"   "sa\n\nra\n"
B "uppercase"          "SA\n"
B "trailing space"     "sa \n"
B "leading space"      " sa\n"
B "CRLF"               "sa\r\n"
B "tab"                "sa\t\n"
B "number"             "42\n"
B "rrrr"               "rrrr\n"
B "rrra"               "rrra\n"
B "two ops on a line"  "sa ra\n"
B "NUL inside line"    "sa\0\n"
for op in $ALL; do   # every valid op, slightly broken
  B "$op+x" "${op}x\n";          B "$op doubled" "${op}${op}\n"
  B "$op lead sp" " $op\n";      B "$op trail sp" "$op \n"
  B "$op upper" "$(echo $op | tr a-z A-Z)\n"
done

# ---------- position of the bad line (catches leaks of the GNL stash) ----------
{ echo xx; yes sa | head -n 1000; } > in.txt;                          bad "bad first, 1000 after" in.txt
{ yes sa | head -n 1000; echo xx; } > in.txt;                          bad "bad last" in.txt
{ yes sa | head -n 1000; echo xx; yes sa | head -n 1000; } > in.txt;   bad "bad middle" in.txt
{ yes sa | head -n 20000; echo xx; } > in.txt;                         bad "bad after 20000" in.txt

# ---------- hostile input ----------
head -c 20000 /dev/zero | tr '\0' 'a' > in.txt; echo >> in.txt;  bad "20000-char line" in.txt
head -c 20000 /dev/zero | tr '\0' 'a' > in.txt;                  bad "20000 chars, no newline" in.txt
{ echo sa; head -c 20000 /dev/zero | tr '\0' 'a'; echo; } > in.txt; bad "valid then huge garbage" in.txt
head -c 5000 /dev/urandom > in.txt;                              bad "random binary" in.txt

echo "passed $pass, failed $fail"; [ $fail -eq 0 ]