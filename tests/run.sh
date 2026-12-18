#!/bin/sh
# Corpus runner: tests/ok/*.c must be accepted, tests/err/*.c rejected,
# `chk --dump-ast tests/ast/NAME.c` must print exactly tests/ast/NAME.expected,
# and `chk -E tests/pp/NAME.c` must print exactly tests/pp/NAME.expected.
# chk always runs with -I tests/include, so a test can include a header from there.
#
# Every err test names the error it expects in a comment:
#     /* expect: expected ';', found '}' */
# and chk's output must contain that text.

chk="./chk -I tests/include"
# __DATE__ and __TIME__ give this time, Mar  5 2026 14:07:09 UTC, not the time of the run.
SOURCE_DATE_EPOCH=1772719629
export SOURCE_DATE_EPOCH
pass=0
fail=0

for f in tests/ok/*.c; do
    [ -e "$f" ] || continue
    if $chk "$f" 2>/dev/null; then
        pass=$((pass + 1))
    else
        echo "FAIL (rejected): $f"
        fail=$((fail + 1))
    fi
done

for f in tests/err/*.c; do
    [ -e "$f" ] || continue
    expect=$(sed -n 's|.*/\* expect: \(.*\) \*/.*|\1|p' "$f" | head -n 1)
    if [ -z "$expect" ]; then
        echo "FAIL (no expect comment): $f"
        fail=$((fail + 1))
    elif out=$($chk "$f" 2>&1); then
        echo "FAIL (accepted): $f"
        fail=$((fail + 1))
    elif ! printf '%s\n' "$out" | grep -qF -- "$expect"; then
        echo "FAIL (wrong error): $f"
        printf '    expected: %s\n' "$expect"
        printf '    got:      %s\n' "$out"
        fail=$((fail + 1))
    else
        pass=$((pass + 1))
    fi
done

for f in tests/ast/*.c; do
    [ -e "$f" ] || continue
    expected="${f%.c}.expected"
    if [ ! -e "$expected" ]; then
        echo "FAIL (no .expected file): $f"
        fail=$((fail + 1))
    elif ! out=$($chk --dump-ast "$f" 2>&1); then
        echo "FAIL (rejected): $f"
        printf '    %s\n' "$out"
        fail=$((fail + 1))
    elif ! printf '%s\n' "$out" | diff -u "$expected" - >/dev/null; then
        echo "FAIL (wrong tree): $f"
        printf '%s\n' "$out" | diff -u "$expected" - | sed 's/^/    /'
        fail=$((fail + 1))
    else
        pass=$((pass + 1))
    fi
done

for f in tests/pp/*.c; do
    [ -e "$f" ] || continue
    expected="${f%.c}.expected"
    if [ ! -e "$expected" ]; then
        echo "FAIL (no .expected file): $f"
        fail=$((fail + 1))
    elif ! out=$($chk -E "$f" 2>&1); then
        echo "FAIL (rejected): $f"
        printf '    %s\n' "$out"
        fail=$((fail + 1))
    elif ! printf '%s\n' "$out" | diff -u "$expected" - >/dev/null; then
        echo "FAIL (wrong tokens): $f"
        printf '%s\n' "$out" | diff -u "$expected" - | sed 's/^/    /'
        fail=$((fail + 1))
    else
        pass=$((pass + 1))
    fi
done

echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
